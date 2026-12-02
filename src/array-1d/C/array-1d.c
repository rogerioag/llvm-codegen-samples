#include <llvm-c/Analysis.h>
#include <llvm-c/BitWriter.h>
#include <llvm-c/Core.h>
#include <llvm-c/TargetMachine.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

/*int A[1024];
 *
 * int main(){
 *
 *  int B[1024];
 *
 *  A[50] = A[49] + 5;
 *
 *  B[0] = B[1] + 10;
 *
 *  return 0;
 * }
 */

int main(int argc, char *argv[]) {

  // Inicializa todos os alvos disponíveis no seu build do LLVM
  LLVMInitializeAllTargetInfos();
  LLVMInitializeAllTargets();
  LLVMInitializeAllTargetMCs();
  LLVMInitializeAllAsmPrinters();

  // 1. Inicialização segura com Contexto Local e Isolado
  LLVMContextRef context = LLVMContextCreate();
  LLVMModuleRef module =
      LLVMModuleCreateWithNameInContext("array-1d.c", context);

  char *triple = LLVMGetDefaultTargetTriple(); // Ex: "x86_64-pc-linux-gnu"
  LLVMSetTarget(module, triple);

  // 2. Busca a estrutura interna do Target associado a esse triple
  LLVMTargetRef target;
  char *error = NULL;
  if (LLVMGetTargetFromTriple(triple, &target, &error)) {
    fprintf(stderr, "Erro ao obter target: %s\n", error);
    LLVMDisposeMessage(error);
    return 1;
  }

  // 3. Cria uma TargetMachine (necessária para extrair o Data Layout oficial)
  LLVMTargetMachineRef target_machine = LLVMCreateTargetMachine(
      target, triple, "generic", "", LLVMCodeGenLevelDefault, LLVMRelocDefault,
      LLVMCodeModelDefault);

  // 4. Cria e define o Data Layout gerado a partir da TargetMachine
  LLVMTargetDataRef target_data = LLVMCreateTargetDataLayout(target_machine);
  char *data_layout_str = LLVMCopyStringRepOfTargetData(target_data);

  LLVMSetDataLayout(module, data_layout_str);

  LLVMBuilderRef builder = LLVMCreateBuilderInContext(context);

  // 2. Definição do Tipo Array Global [1024 x i64]
  LLVMTypeRef i64_type = LLVMInt64TypeInContext(context);
  LLVMTypeRef i32_type = LLVMInt32TypeInContext(context);
  LLVMTypeRef typeA = LLVMArrayType(i64_type, 1024);
  LLVMValueRef arrayA = LLVMAddGlobal(module, typeA, "A");

  // CORREÇÃO: Inicializa o array global inteiro com nulos (zeros), não com
  // escalar
  LLVMSetInitializer(arrayA, LLVMConstNull(typeA));
  LLVMSetLinkage(arrayA, LLVMCommonLinkage);
  LLVMSetAlignment(arrayA, 16);

  // Constantes numéricas reutilizáveis
  LLVMValueRef Zero64 = LLVMConstInt(i64_type, 0, false);
  LLVMValueRef Const5 = LLVMConstInt(i64_type, 5, false);
  LLVMValueRef Const10 = LLVMConstInt(i64_type, 10, false);

  // 3. Criação da Função 'main'
  LLVMTypeRef mainFnReturnType = i64_type;
  LLVMValueRef mainFn = LLVMAddFunction(
      module, "main", LLVMFunctionType(mainFnReturnType, NULL, 0, 0));

  // Blocos Básicos vinculados ao contexto correto
  LLVMBasicBlockRef entryBlock =
      LLVMAppendBasicBlockInContext(context, mainFn, "entry");
  LLVMBasicBlockRef endBasicBlock =
      LLVMAppendBasicBlockInContext(context, mainFn, "end");

  LLVMPositionBuilderAtEnd(builder, entryBlock);

  // Alocação da variável de retorno na pilha
  LLVMValueRef returnVal = LLVMBuildAlloca(builder, i64_type, "retorno");
  LLVMBuildStore(builder, Zero64, returnVal);

  // CORREÇÃO: Alocação correta de Array Local [1024 x i64] na pilha usando
  // LLVMBuildAlloca
  LLVMTypeRef typeB = LLVMArrayType(i64_type, 1024);
  LLVMValueRef arrayB = LLVMBuildAlloca(builder, typeB, "B");
  LLVMSetAlignment(arrayB, 16);

  // Reutilização do array de índices para o GEP
  LLVMValueRef indices[2];
  indices[0] = LLVMConstInt(i32_type, 0, false); // Indexa o ponteiro base

  // ==========================================
  // LINHA DE C: A[50] = A[49] + 5;
  // ==========================================
  indices[1] = LLVMConstInt(i32_type, 49, false);
  // MODERNIZAÇÃO: Uso de GEP2 informando explicitamente o tipo do array alvo
  LLVMValueRef ptr_A_49 =
      LLVMBuildInBoundsGEP2(builder, typeA, arrayA, indices, 2, "ptr_A_49");
  // MODERNIZAÇÃO: Uso de Load2 explicitando que o dado lido é um i64
  LLVMValueRef elem_A_49 =
      LLVMBuildLoad2(builder, i64_type, ptr_A_49, "elem_of_A");

  LLVMValueRef temp = LLVMBuildAdd(builder, elem_A_49, Const5, "temp");

  indices[1] = LLVMConstInt(i32_type, 50, false);
  LLVMValueRef ptr_A_50 =
      LLVMBuildInBoundsGEP2(builder, typeA, arrayA, indices, 2, "ptr_A_50");
  LLVMBuildStore(builder, temp, ptr_A_50);

  // ==========================================
  // LINHA DE C: B[0] = B[1] + 10;
  // ==========================================
  indices[1] = LLVMConstInt(i32_type, 1, false);
  // MODERNIZAÇÃO: GEP2 e Load2 aplicados ao array local B
  LLVMValueRef ptr_B_1 =
      LLVMBuildInBoundsGEP2(builder, typeB, arrayB, indices, 2, "ptr_B_1");
  LLVMValueRef elem_B_1 =
      LLVMBuildLoad2(builder, i64_type, ptr_B_1, "elem_of_B");

  LLVMValueRef temp2 = LLVMBuildAdd(builder, elem_B_1, Const10, "temp2");

  indices[1] = LLVMConstInt(i32_type, 0, false);
  LLVMValueRef ptr_B_0 =
      LLVMBuildInBoundsGEP2(builder, typeB, arrayB, indices, 2, "ptr_B_0");
  LLVMBuildStore(builder, temp2, ptr_B_0);

  // Terminação e transição de blocos
  LLVMBuildBr(builder, endBasicBlock);
  LLVMPositionBuilderAtEnd(builder, endBasicBlock);

  // Retorno da função utilizando Load2
  LLVMValueRef finalReturn = LLVMBuildLoad2(builder, i64_type, returnVal, "");
  LLVMBuildRet(builder, finalReturn);

  // 4. Verificação estrutural do módulo para capturar erros de geração
  char *error_msg = NULL;
  if (LLVMVerifyModule(module, LLVMReturnStatusAction, &error_msg)) {
    fprintf(stderr, "Erro na validação do módulo LLVM: %s\n", error_msg);
    LLVMDisposeMessage(error_msg);
    return 1;
  }

  // 5. Saída e escrita de arquivos
  LLVMDumpModule(module);

  if (LLVMWriteBitcodeToFile(module, "array-1d.bc") != 0) {
    fprintf(stderr, "Erro ao gravar arquivo.ll.\n");
  }

  // 6. Desalocação limpa de recursos para evitar vazamentos de memória
  LLVMDisposeBuilder(builder);
  LLVMDisposeModule(module);
  LLVMContextDispose(context);

  return 0;
}
