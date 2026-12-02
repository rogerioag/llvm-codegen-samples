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

  LLVMTypeRef i32Type = LLVMInt32TypeInContext(context);

  // criação da função para adicionar ao módulo.
  LLVMTypeRef addParams[] = {i32Type, i32Type};
  LLVMTypeRef addFuncType = LLVMFunctionType(i32Type, addParams, 2, 0);
  LLVMValueRef soma = LLVMAddFunction(module, "soma", addFuncType);

  // criação de um bloco básico para adicionar o código principal da função
  // "soma"
  LLVMBasicBlockRef entryFnSoma =
      LLVMAppendBasicBlockInContext(context, soma, "entry");

  // Declara o bloco de saída.
  LLVMBasicBlockRef exitFnSoma =
      LLVMAppendBasicBlockInContext(context, soma, "exit");

  LLVMPositionBuilderAtEnd(builder, entryFnSoma);

  LLVMValueRef a =
      LLVMBuildAlloca(builder, LLVMInt32TypeInContext(context), "a_addr");

  LLVMValueRef b =
      LLVMBuildAlloca(builder, LLVMInt32TypeInContext(context), "b_addr");

  LLVMBuildStore(builder, LLVMGetParam(soma, 0), a);
  LLVMBuildStore(builder, LLVMGetParam(soma, 1), b);

  LLVMValueRef ref_a =
      LLVMBuildLoad2(builder, LLVMInt32TypeInContext(context), a, "a_load");

  LLVMValueRef ref_b =
      LLVMBuildLoad2(builder, LLVMInt32TypeInContext(context), b, "b_load");

  LLVMValueRef add_temp = LLVMBuildAdd(builder, ref_a, ref_b, "add_temp");

  // Cria um salto para o bloco de saída.
  LLVMBuildBr(builder, exitFnSoma);

  // Adiciona o bloco de saída.
  LLVMPositionBuilderAtEnd(builder, exitFnSoma);

  LLVMBuildRet(builder, add_temp);

  // Cria um valor zero para colocar no retorno para o main.
  LLVMValueRef Zero64 = LLVMConstInt(i32Type, 0, false);

  // Declara o tipo do retorno da função main.
  LLVMTypeRef mainFnReturnType = i32Type;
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
  LLVMValueRef returnVal = LLVMBuildAlloca(builder, i32Type, "retorno");
  LLVMBuildStore(builder, Zero64, returnVal);

  // Declara as variáveis a e b.
  LLVMValueRef main_a = LLVMBuildAlloca(builder, i32Type, "a");
  LLVMValueRef main_b = LLVMBuildAlloca(builder, i32Type, "b");

  // Inicializa as variáveis.
  LLVMBuildStore(builder, LLVMConstInt(i32Type, 1, false), main_a);
  LLVMBuildStore(builder, LLVMConstInt(i32Type, 2, false), main_b);

  LLVMValueRef res =
      LLVMBuildAlloca(builder, LLVMInt32TypeInContext(context), "res");

  LLVMValueRef args[2] = {LLVMBuildLoad2(builder, i32Type, main_a, ""),
                          LLVMBuildLoad2(builder, i32Type, main_b, "")};

  LLVMValueRef res_call =
      LLVMBuildCall2(builder, addFuncType, soma, args, 2, "res_call");

  LLVMBuildStore(builder, res_call, res);

  // Cria um salto para o bloco de saída.
  LLVMBuildBr(builder, exitBasicBlock);

  // Adiciona o bloco de saída.
  LLVMPositionBuilderAtEnd(builder, exitBasicBlock);

  // Cria o return: res é uma variável (alloca, ou seja, um ponteiro), então
  // é preciso carregar o valor i32 antes de retorná-lo.
  LLVMValueRef ret_temp = LLVMBuildLoad2(builder, i32Type, res, "ret_temp");
  LLVMBuildRet(builder, ret_temp);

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
