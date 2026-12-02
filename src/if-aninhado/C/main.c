#include <llvm-c/Core.h>
#include <llvm-c/BitReader.h>
#include <llvm-c/BitWriter.h>
#include <stdio.h>
#include <stdbool.h>

/*
int main(){

  int a = 1;
  int b = 2;
  int c = 0;

  if(a < b) {
    c = 5;
  }
  else {
    c = 6;
  }

  if(a < 1024){
    c = 10;
  }
  else {
    c = 20;
  }

  return 0;
}
*/

int main(int argc, char *argv[]) {
    // 1. Uso estrito de Contexto Local
    LLVMContextRef context = LLVMContextCreate();
    LLVMModuleRef module = LLVMModuleCreateWithNameInContext("meu_modulo", context);
    LLVMBuilderRef builder = LLVMCreateBuilderInContext(context);

    // Tipos reutilizáveis atrelados ao contexto
    LLVMTypeRef int32Type = LLVMInt32TypeInContext(context);

    // Cria um valor zero para colocar no retorno.
    LLVMValueRef Zero = LLVMConstInt(int32Type, 0, false);

    // Declara a função main.
    LLVMValueRef mainFn = LLVMAddFunction(module, "main", LLVMFunctionType(int32Type, NULL, 0, 0));

    // Declara o bloco de entrada.
    LLVMBasicBlockRef entryBlock = LLVMAppendBasicBlockInContext(context, mainFn, "entry");
    // Declara o bloco de saída.
    LLVMBasicBlockRef exitBasicBlock = LLVMAppendBasicBlockInContext(context, mainFn, "exit");

    // Adiciona o bloco de entrada.
    LLVMPositionBuilderAtEnd(builder, entryBlock);

    // Cria o valor de retorno e inicializa com zero.
    LLVMValueRef returnVal = LLVMBuildAlloca(builder, int32Type, "retorno");
    LLVMBuildStore(builder, Zero, returnVal);

    // Declara as variáveis a, b, e c.
    LLVMValueRef a = LLVMBuildAlloca(builder, int32Type, "a");
    LLVMValueRef b = LLVMBuildAlloca(builder, int32Type, "b");
    LLVMValueRef c = LLVMBuildAlloca(builder, int32Type, "c");

    // Inicializa as variáveis.
    LLVMBuildStore(builder, LLVMConstInt(int32Type, 1, false), a);
    LLVMBuildStore(builder, LLVMConstInt(int32Type, 2, false), b);
    LLVMBuildStore(builder, LLVMConstInt(int32Type, 0, false), c);


    // ==========================================
    // PRIMEIRO IF
    // ==========================================
    LLVMBasicBlockRef ifbegin_1 = LLVMAppendBasicBlockInContext(context, mainFn, "ifbegin_1");


    LLVMBuildBr(builder, ifbegin_1);

    LLVMPositionBuilderAtEnd(builder, ifbegin_1);


    // Modernizado: LLVMBuildLoad2 exige o tipo apontado devido aos Opaque Pointers
    LLVMValueRef a_cmp = LLVMBuildLoad2(builder, int32Type, a, "a_cmp");
    LLVMValueRef b_cmp = LLVMBuildLoad2(builder, int32Type, b, "b_cmp");

    LLVMValueRef If_1 = LLVMBuildICmp(builder, LLVMIntSLT, a_cmp, b_cmp, "if_test_1");


    LLVMBasicBlockRef iftrue_1 = LLVMAppendBasicBlockInContext(context, mainFn, "iftrue_1");
    LLVMBasicBlockRef iffalse_1 = LLVMAppendBasicBlockInContext(context, mainFn, "iffalse_1");
    LLVMBasicBlockRef ifend_1 = LLVMAppendBasicBlockInContext(context, mainFn, "ifend_1");

    LLVMBuildCondBr(builder, If_1, iftrue_1, iffalse_1);

    LLVMPositionBuilderAtEnd(builder, iftrue_1);
    LLVMBuildStore(builder, LLVMConstInt(int32Type, 5, false), c);
    LLVMBuildBr(builder, ifend_1);

    LLVMPositionBuilderAtEnd(builder, iffalse_1);
    LLVMBuildStore(builder, LLVMConstInt(int32Type, 6, false), c);
    LLVMBuildBr(builder, ifend_1);

    LLVMPositionBuilderAtEnd(builder, ifend_1);


    // ==========================================
    // SEGUNDO IF
    // ==========================================

    LLVMBasicBlockRef ifbegin_2 = LLVMAppendBasicBlockInContext(context, mainFn, "ifbegin_2");


    LLVMBuildBr(builder, ifbegin_2);

    LLVMPositionBuilderAtEnd(builder, ifbegin_2);

    // Modernizado: LLVMBuildLoad2
    LLVMValueRef a_cmp_2 = LLVMBuildLoad2(builder, int32Type, a, "a_ldr_2");

    LLVMValueRef If_2 = LLVMBuildICmp(builder, LLVMIntSLT, a_cmp_2, LLVMConstInt(int32Type, 1024, false), "if_test_2");


    LLVMBasicBlockRef iftrue_2 = LLVMAppendBasicBlockInContext(context, mainFn, "iftrue_2");
    LLVMBasicBlockRef iffalse_2 = LLVMAppendBasicBlockInContext(context, mainFn, "iffalse_2");
    LLVMBasicBlockRef ifend_2 = LLVMAppendBasicBlockInContext(context, mainFn, "ifend_2");


    LLVMBuildCondBr(builder, If_2, iftrue_2, iffalse_2);

    LLVMPositionBuilderAtEnd(builder, iftrue_2);
    LLVMBuildStore(builder, LLVMConstInt(int32Type, 10, false), c);
    LLVMBuildBr(builder, ifend_2);

    LLVMPositionBuilderAtEnd(builder, iffalse_2);
    LLVMBuildStore(builder, LLVMConstInt(int32Type, 20, false), c);
    LLVMBuildBr(builder, ifend_2);

    LLVMPositionBuilderAtEnd(builder, ifend_2);

    // Cria um salto para o bloco de saída.
    LLVMBuildBr(builder, exitBasicBlock);

    // Adiciona o bloco de saída.
    LLVMPositionBuilderAtEnd(builder, exitBasicBlock);

    // Modernizado: LLVMBuildLoad2 para gerar o retorno
    LLVMValueRef finalReturnVal = LLVMBuildLoad2(builder, int32Type, returnVal, "final_ret");
    LLVMBuildRet(builder, finalReturnVal);

    // Modernizado: LLVMDumpModule foi descontinuado. Usamos Print para a saída padrão (stdout)
    char *moduleStr = LLVMPrintModuleToString(module);
    printf("%s\n", moduleStr);
    LLVMDisposeMessage(moduleStr);

    // Escreve para um arquivo no formato bitcode.
    if (LLVMWriteBitcodeToFile(module, "meu_modulo.bc") != 0) {
        fprintf(stderr, "error writing bitcode to file, skipping\n");
    }

    // 2. Gerenciamento de memória: Liberar recursos explicitamente na ordem correta
    LLVMDisposeBuilder(builder);
    LLVMDisposeModule(module);
    LLVMContextDispose(context);

    return 0;
}
