#include <llvm-c/BitWriter.h>
#include <llvm-c/Core.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

/*
int main() {

  int a = 10;
  int b = 30;

  if (a >= 10) {
    a = b;
  }

  return b;
}
*/

int main(int argc, char *argv[]) {
  LLVMContextRef context = LLVMContextCreate();
  LLVMModuleRef module =
      LLVMModuleCreateWithNameInContext("if_simples_module", context);
  LLVMBuilderRef builder = LLVMCreateBuilderInContext(context);

  // Cria a função main.
  LLVMTypeRef mainFnReturnType = LLVMInt32TypeInContext(context);
  LLVMValueRef mainFn = LLVMAddFunction(
      module, "main", LLVMFunctionType(mainFnReturnType, NULL, 0, 0));

  // Declara os blocos
  LLVMBasicBlockRef entryBlock =
      LLVMAppendBasicBlockInContext(context, mainFn, "entry");
  LLVMBasicBlockRef exitBasicBlock =
      LLVMAppendBasicBlockInContext(context, mainFn, "exit");

  LLVMBasicBlockRef iftrue =
      LLVMAppendBasicBlockInContext(context, mainFn, "iftrue");
  LLVMBasicBlockRef ifend =
      LLVMAppendBasicBlockInContext(context, mainFn, "ifend");

  // Entra no bloco entry
  LLVMPositionBuilderAtEnd(builder, entryBlock);

  // Aloca a e b
  LLVMValueRef a =
      LLVMBuildAlloca(builder, LLVMInt32TypeInContext(context), "a");
  LLVMValueRef b =
      LLVMBuildAlloca(builder, LLVMInt32TypeInContext(context), "b");

  // Inicializa a = 10, b = 30
  LLVMBuildStore(builder, LLVMConstInt(LLVMInt32TypeInContext(context), 10, 0),
                 a);
  LLVMBuildStore(builder, LLVMConstInt(LLVMInt32TypeInContext(context), 30, 0),
                 b);

  // if (a >= 10)
  LLVMValueRef a_cmp =
      LLVMBuildLoad2(builder, LLVMInt32TypeInContext(context), a, "a_cmp");
  LLVMValueRef cond = LLVMBuildICmp(
      builder, LLVMIntSGE, a_cmp,
      LLVMConstInt(LLVMInt32TypeInContext(context), 10, 0), "if_test");
  LLVMBuildCondBr(builder, cond, iftrue, ifend);

  // Bloco iftrue: a = b;
  LLVMPositionBuilderAtEnd(builder, iftrue);
  LLVMValueRef b_val =
      LLVMBuildLoad2(builder, LLVMInt32TypeInContext(context), b, "b_val");
  LLVMBuildStore(builder, b_val, a);
  LLVMBuildBr(builder, ifend);

  // Bloco ifend: return b;
  LLVMPositionBuilderAtEnd(builder, ifend);

  // Cria um salto para o bloco de saída.
  LLVMBuildBr(builder, exitBasicBlock);

  // Adiciona o bloco de saída.
  LLVMPositionBuilderAtEnd(builder, exitBasicBlock);
  LLVMValueRef ret_val =
      LLVMBuildLoad2(builder, LLVMInt32TypeInContext(context), b, "ret_val");
  LLVMBuildRet(builder, ret_val);

  // Imprime o código do módulo
  LLVMDumpModule(module);

  // Escreve para arquivo bitcode
  if (LLVMWriteBitcodeToFile(module, "if-simples.bc") != 0) {
    fprintf(stderr, "error writing bitcode to file, skipping\n");
  }

  LLVMDisposeBuilder(builder);
  LLVMDisposeModule(module);
  LLVMContextDispose(context);

  return 0;
}
