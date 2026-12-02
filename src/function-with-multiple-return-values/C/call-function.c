#include <llvm-c/BitWriter.h>
#include <llvm-c/Core.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

int main(int argc, char *argv[]) {
  LLVMContextRef context = LLVMContextCreate();
  LLVMModuleRef module =
      LLVMModuleCreateWithNameInContext("call-function.bc", context);
  LLVMBuilderRef builder = LLVMCreateBuilderInContext(context);

  LLVMTypeRef i64Type = LLVMInt64TypeInContext(context);

  // criação da função para adicionar ao módulo.
  LLVMTypeRef addParams[] = {i64Type, i64Type};
  LLVMTypeRef addFuncType = LLVMFunctionType(i64Type, addParams, 2, 0);
  LLVMValueRef soma = LLVMAddFunction(module, "soma", addFuncType);

  // criação de um bloco básico para adicionar o código principal da função
  // "soma"
  LLVMBasicBlockRef entryFnSoma =
      LLVMAppendBasicBlockInContext(context, soma, "entry");

  // Declara o bloco de saída.
  LLVMBasicBlockRef exitFnSoma =
      LLVMAppendBasicBlockInContext(context, soma, "exit");

  LLVMPositionBuilderAtEnd(builder, entryFnSoma);

  LLVMValueRef tmp = LLVMBuildAdd(builder, LLVMGetParam(soma, 0),
                                  LLVMGetParam(soma, 1), "tmp");

  // Cria um salto para o bloco de saída.
  LLVMBuildBr(builder, exitFnSoma);

  // Adiciona o bloco de saída.
  LLVMPositionBuilderAtEnd(builder, exitFnSoma);

  LLVMBuildRet(builder, tmp);

  // Cria um valor zero para colocar no retorno para o main.
  LLVMValueRef Zero64 = LLVMConstInt(i64Type, 0, false);

  // Declara o tipo do retorno da função main.
  LLVMTypeRef mainFnReturnType = i64Type;
  // Cria a função main.
  LLVMTypeRef mainFuncType = LLVMFunctionType(mainFnReturnType, NULL, 0, 0);
  LLVMValueRef mainFn = LLVMAddFunction(module, "main", mainFuncType);

  // Declara o bloco de entrada.
  LLVMBasicBlockRef entryBlock =
      LLVMAppendBasicBlockInContext(context, mainFn, "entry");
  // Declara o bloco de saída.
  LLVMBasicBlockRef exitBasicBlock =
      LLVMAppendBasicBlockInContext(context, mainFn, "exit");

  // Adiciona o bloco de entrada.
  LLVMPositionBuilderAtEnd(builder, entryBlock);

  // Cria o valor de retorno e inicializa com zero.
  LLVMValueRef returnVal = LLVMBuildAlloca(builder, i64Type, "retorno");
  LLVMBuildStore(builder, Zero64, returnVal);

  // Declara as variáveis a e b.
  LLVMValueRef a = LLVMBuildAlloca(builder, i64Type, "a");
  LLVMValueRef b = LLVMBuildAlloca(builder, i64Type, "b");

  // Inicializa as variáveis.
  LLVMBuildStore(builder, LLVMConstInt(i64Type, 1, false), a);
  LLVMBuildStore(builder, LLVMConstInt(i64Type, 2, false), b);

  LLVMValueRef args[2] = {LLVMBuildLoad2(builder, i64Type, a, ""),
                          LLVMBuildLoad2(builder, i64Type, b, "")};

  LLVMValueRef res = LLVMBuildCall2(builder, addFuncType, soma, args, 2, "res");

  LLVMBuildStore(builder, res, returnVal);

  // Cria um salto para o bloco de saída.
  LLVMBuildBr(builder, exitBasicBlock);

  // Adiciona o bloco de saída.
  LLVMPositionBuilderAtEnd(builder, exitBasicBlock);

  // Cria o return.
  LLVMBuildRet(builder, LLVMBuildLoad2(builder, i64Type, returnVal, ""));

  // Imprime o código do módulo.
  LLVMDumpModule(module);

  // Escreve para um arquivo no formato bitcode.
  if (LLVMWriteBitcodeToFile(module, "call-function.bc") != 0) {
    fprintf(stderr, "error writing bitcode to file, skipping\n");
  }

  LLVMDisposeBuilder(builder);
  LLVMDisposeModule(module);
  LLVMContextDispose(context);

  return 0;
}
