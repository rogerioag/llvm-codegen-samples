#include <llvm-c/BitWriter.h>
#include <llvm-c/Core.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

/*
int a;
float b;

int main(){
  int c = 1;
  float d = 1.0;

  a = 10;
  b = 10.0;

  return 0;
}
*/

int main(int argc, char *argv[]) {
  LLVMContextRef context = LLVMContextCreate();
  LLVMModuleRef module =
      LLVMModuleCreateWithNameInContext("vars.bc", context);
  LLVMBuilderRef builder = LLVMCreateBuilderInContext(context);

  // int a;
  // Declaração da variável global a.
  LLVMValueRef a = LLVMAddGlobal(module, LLVMInt32TypeInContext(context), "a");

  // void LLVMSetInitializer(LLVMValueRef GlobalVar, LLVMValueRef ConstantVal);
  LLVMSetInitializer(a,
                     LLVMConstInt(LLVMInt32TypeInContext(context), 0, false));

  // common.
  LLVMSetLinkage(a, LLVMCommonLinkage);
  // Alignment.
  LLVMSetAlignment(a, 4);

  // float b;
  // Declaração da variável global b.
  LLVMValueRef b = LLVMAddGlobal(module, LLVMFloatTypeInContext(context), "b");

  // void LLVMSetInitializer(LLVMValueRef GlobalVar, LLVMValueRef ConstantVal);
  LLVMSetInitializer(b, LLVMConstReal(LLVMFloatTypeInContext(context), 0.0));

  // common.
  LLVMSetLinkage(b, LLVMCommonLinkage);
  // Alignment.
  LLVMSetAlignment(b, 4);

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

  // int c = 1;
  // float d = 1.0;

  // Declaracao da variavel local c.
  LLVMValueRef c =
      LLVMBuildAlloca(builder, LLVMInt32TypeInContext(context), "c");
  LLVMSetAlignment(c, 4);

  LLVMValueRef d =
      LLVMBuildAlloca(builder, LLVMFloatTypeInContext(context), "d");
  LLVMSetAlignment(d, 4);

  // Inicializa as variáveis.
  LLVMBuildStore(builder, Zero32, returnVal);
  LLVMBuildStore(builder,
                 LLVMConstInt(LLVMInt32TypeInContext(context), 1, false), c);
  LLVMBuildStore(builder, LLVMConstReal(LLVMFloatTypeInContext(context), 1.0),
                 d);

  // a = 10;
  // b = 10.0;
  LLVMBuildStore(builder,
                 LLVMConstInt(LLVMInt32TypeInContext(context), 10, false), a);
  LLVMBuildStore(builder, LLVMConstReal(LLVMFloatTypeInContext(context), 10.0),
                 b);

  // Cria um salto para o bloco de saída.
  LLVMBuildBr(builder, exitBasicBlock);

  // Adiciona o bloco de saída.
  LLVMPositionBuilderAtEnd(builder, exitBasicBlock);

  // return 0;
  // Cria o return.
  LLVMBuildRet(builder, LLVMBuildLoad2(builder, LLVMInt32TypeInContext(context),
                                       returnVal, ""));

  // Imprime o código do módulo.
  LLVMDumpModule(module);

  // Escreve para um arquivo no formato bitcode.
  if (LLVMWriteBitcodeToFile(module, "vars.bc") != 0) {
    fprintf(stderr, "error writing bitcode to file, skipping\n");
  }

  LLVMDisposeBuilder(builder);
  LLVMDisposeModule(module);
  LLVMContextDispose(context);

  return 0;
}
