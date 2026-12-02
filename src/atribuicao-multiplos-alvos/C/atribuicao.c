#include <llvm-c/BitWriter.h>
#include <llvm-c/Core.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

/*
int a,b,c;

int main(){
  a = 1;
  b = 2;
  c = a + b;

  return 0;
}
*/

int main(int argc, char *argv[]) {
  LLVMContextRef context = LLVMContextCreate();
  LLVMModuleRef module =
      LLVMModuleCreateWithNameInContext("meu_modulo.bc", context);
  LLVMBuilderRef builder = LLVMCreateBuilderInContext(context);

  // int a;
  // Declaração da variável global a.
  LLVMValueRef a = LLVMAddGlobal(module, LLVMInt32TypeInContext(context), "a");

  // void LLVMSetInitializer(LLVMValueRef GlobalVar, LLVMValueRef ConstantVal);
  LLVMSetInitializer(a, LLVMConstInt(LLVMInt32TypeInContext(context), 0, false));

  // common.
  LLVMSetLinkage(a, LLVMCommonLinkage);
  // Alignment.
  LLVMSetAlignment(a, 4);

  // Declaração da variável global b.
  LLVMValueRef b = LLVMAddGlobal(module, LLVMInt32TypeInContext(context), "b");

  // void LLVMSetInitializer(LLVMValueRef GlobalVar, LLVMValueRef ConstantVal);
  LLVMSetInitializer(b, LLVMConstInt(LLVMInt32TypeInContext(context), 0, false));

  // common.
  LLVMSetLinkage(b, LLVMCommonLinkage);
  // Alignment.
  LLVMSetAlignment(b, 4);

  // Declaração da variável global c.
  LLVMValueRef c = LLVMAddGlobal(module, LLVMInt32TypeInContext(context), "c");

  // void LLVMSetInitializer(LLVMValueRef GlobalVar, LLVMValueRef ConstantVal);
  LLVMSetInitializer(c, LLVMConstInt(LLVMInt32TypeInContext(context), 0, false));

  // common.
  LLVMSetLinkage(c, LLVMCommonLinkage);
  // Alignment.
  LLVMSetAlignment(c, 4);

  // Declara o tipo do retorno da função main.
  LLVMTypeRef mainFnReturnType = LLVMInt32TypeInContext(context);
  // Cria a função main.
  LLVMValueRef mainFn = LLVMAddFunction(
      module, "main", LLVMFunctionType(mainFnReturnType, NULL, 0, 0));

  // Cria um valor zero para colocar no retorno.
  LLVMValueRef Zero32 = LLVMConstInt(LLVMInt32TypeInContext(context), 0, false);

  // Declara o bloco de entrada.
  LLVMBasicBlockRef entryBlock =
      LLVMAppendBasicBlockInContext(context, mainFn, "entry");
  // Declara o bloco de saída.
  LLVMBasicBlockRef exitBasicBlock =
      LLVMAppendBasicBlockInContext(context, mainFn, "exit");

  // Adiciona o bloco de entrada.
  LLVMPositionBuilderAtEnd(builder, entryBlock);

  // Cria o valor de retorno e inicializa com zero.
  LLVMValueRef returnVal =
      LLVMBuildAlloca(builder, LLVMInt32TypeInContext(context), "retorno");

  // a = 1;
  // b = 2;
  // Inicializa as variáveis.
  LLVMBuildStore(builder, Zero32, returnVal);
  LLVMBuildStore(builder, LLVMConstInt(LLVMInt32TypeInContext(context), 1, false), a);
  LLVMBuildStore(builder, LLVMConstInt(LLVMInt32TypeInContext(context), 2, false), b);

  // c = a + b;

  LLVMValueRef temp_a =
      LLVMBuildLoad2(builder, LLVMInt32TypeInContext(context), a, "");
  LLVMValueRef temp_b =
      LLVMBuildLoad2(builder, LLVMInt32TypeInContext(context), b, "");

  LLVMValueRef add_temp = LLVMBuildAdd(builder, temp_a, temp_b, "temp");
  LLVMBuildStore(builder, add_temp, c);

  // Cria um salto para o bloco de saída.
  LLVMBuildBr(builder, exitBasicBlock);

  // Adiciona o bloco de saída.
  LLVMPositionBuilderAtEnd(builder, exitBasicBlock);

  // return 0;
  // Cria o return.
  LLVMBuildRet(
      builder,
      LLVMBuildLoad2(builder, LLVMInt32TypeInContext(context), returnVal, ""));

  // Imprime o código do módulo.
  LLVMDumpModule(module);

  // Escreve para um arquivo no formato bitcode.
  if (LLVMWriteBitcodeToFile(module, "atribuicao.bc") != 0) {
    fprintf(stderr, "Erro ao gravar arquivo.bc\n");
  }

  LLVMDisposeBuilder(builder);
  LLVMDisposeModule(module);
  LLVMContextDispose(context);
}
