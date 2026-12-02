/*
clang-3.5 -g `llvm-config-3.5 --cflags` soma_llvm.cpp -c -o soma_llvm.o
clang++-3.5 soma_llvm.o `llvm-config-3.5 --cxxflags --ldflags --libs core
executionengine jit interpreter analysis native bitwriter --system-libs` -o
soma.exe

*/

#include <llvm-c/BitWriter.h>
#include <llvm-c/Core.h>
#include <stdio.h>

int main(int argc, char *argv[]) {
  LLVMContextRef context = LLVMContextCreate();
  LLVMModuleRef module = LLVMModuleCreateWithNameInContext("modulo", context);

  LLVMBuilderRef builder = LLVMCreateBuilderInContext(context);


  // Imprime o código do módulo.
  LLVMDumpModule(module);

  // Escreve para um arquivo no formato bitcode.
  if (LLVMWriteBitcodeToFile(module, "modulo.bc") != 0) {
    fprintf(stderr, "error writing bitcode to file, skipping\n");
  }

  LLVMDisposeBuilder(builder);
  LLVMDisposeModule(module);
  LLVMContextDispose(context);

  return (0);
}
