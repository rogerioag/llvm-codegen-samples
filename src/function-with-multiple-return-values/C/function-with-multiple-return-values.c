#include <llvm-c/BitWriter.h>
#include <llvm-c/Core.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

/*
Exemplo de função com múltiplos valores de retorno em LLVM-IR
utilizando retorno de struct por valor ({ i32, float, i32, i32 })
com as instruções insertvalue e extractvalue.

Corresponde ao LLVM-IR escrito à mão em function-with-multiple-return-values-llvm.ll:
- func_aritmetica_multipla(a, b) retorna (a * b, (float)a / (float)b, a + b, a - b)
- main() chama func_aritmetica_multipla(50, 20), extrai os 4 valores e imprime com printf.
*/

int main(int argc, char *argv[]) {
  LLVMContextRef context = LLVMContextCreate();
  LLVMModuleRef module =
      LLVMModuleCreateWithNameInContext("function-with-multiple-return-values.bc", context);
  LLVMBuilderRef builder = LLVMCreateBuilderInContext(context);

  LLVMTypeRef i32Type = LLVMInt32TypeInContext(context);
  LLVMTypeRef floatType = LLVMFloatTypeInContext(context);
  LLVMTypeRef doubleType = LLVMDoubleTypeInContext(context);
  LLVMTypeRef ptrType = LLVMPointerTypeInContext(context, 0);

  // Tipo de retorno agregado: { i32, float, i32, i32 }
  LLVMTypeRef retFields[] = {i32Type, floatType, i32Type, i32Type};
  LLVMTypeRef retStructType =
      LLVMStructTypeInContext(context, retFields, 4, false);

  // Declaração externa da função printf da libc: i32 @printf(ptr, ...)
  LLVMTypeRef printfParams[] = {ptrType};
  LLVMTypeRef printfType = LLVMFunctionType(i32Type, printfParams, 1, true);
  LLVMValueRef printfFn = LLVMAddFunction(module, "printf", printfType);

  // Criação da função func_aritmetica_multipla(i32 %a, i32 %b)
  LLVMTypeRef funcParams[] = {i32Type, i32Type};
  LLVMTypeRef funcType = LLVMFunctionType(retStructType, funcParams, 2, false);
  LLVMValueRef func =
      LLVMAddFunction(module, "func_aritmetica_multipla", funcType);

  LLVMValueRef paramA = LLVMGetParam(func, 0);
  LLVMSetValueName2(paramA, "a", 1);
  LLVMValueRef paramB = LLVMGetParam(func, 1);
  LLVMSetValueName2(paramB, "b", 1);

  // Declara os blocos de entrada e saída da função func_aritmetica_multipla
  LLVMBasicBlockRef entryFn =
      LLVMAppendBasicBlockInContext(context, func, "entry");
  LLVMBasicBlockRef exitFn =
      LLVMAppendBasicBlockInContext(context, func, "exit");
  LLVMPositionBuilderAtEnd(builder, entryFn);

  // 1. Multiplicação
  LLVMValueRef mult = LLVMBuildMul(builder, paramA, paramB, "mult");

  // 2. Divisão (usando float para preservar casas decimais)
  LLVMValueRef aFlt = LLVMBuildSIToFP(builder, paramA, floatType, "a_flt");
  LLVMValueRef bFlt = LLVMBuildSIToFP(builder, paramB, floatType, "b_flt");
  LLVMValueRef div = LLVMBuildFDiv(builder, aFlt, bFlt, "div");

  // 3. Soma
  LLVMValueRef soma = LLVMBuildAdd(builder, paramA, paramB, "soma");

  // 4. Subtração
  LLVMValueRef sub = LLVMBuildSub(builder, paramA, paramB, "sub");

  // Empacota os quatro valores na struct { i32, float, i32, i32 }
  LLVMValueRef agg0 =
      LLVMBuildInsertValue(builder, LLVMGetPoison(retStructType), mult, 0, "agg0");
  LLVMValueRef agg1 = LLVMBuildInsertValue(builder, agg0, div, 1, "agg1");
  LLVMValueRef agg2 = LLVMBuildInsertValue(builder, agg1, soma, 2, "agg2");
  LLVMValueRef agg3 = LLVMBuildInsertValue(builder, agg2, sub, 3, "agg3");

  // Cria um salto para o bloco de saída.
  LLVMBuildBr(builder, exitFn);

  // Adiciona o bloco de saída e retorna a struct inteira por valor
  LLVMPositionBuilderAtEnd(builder, exitFn);
  LLVMBuildRet(builder, agg3);

  // Criação da função main()
  LLVMTypeRef mainFuncType = LLVMFunctionType(i32Type, NULL, 0, false);
  LLVMValueRef mainFn = LLVMAddFunction(module, "main", mainFuncType);

  // Declara os blocos de entrada e saída da função main
  LLVMBasicBlockRef entryMain =
      LLVMAppendBasicBlockInContext(context, mainFn, "entry");
  LLVMBasicBlockRef exitMain =
      LLVMAppendBasicBlockInContext(context, mainFn, "exit");
  LLVMPositionBuilderAtEnd(builder, entryMain);

  // Aloca e inicializa retorno com 0
  LLVMValueRef retAlloca = LLVMBuildAlloca(builder, i32Type, "retorno");
  LLVMBuildStore(builder, LLVMConstInt(i32Type, 0, false), retAlloca);

  // String de formato para o printf
  LLVMValueRef fmtStr = LLVMBuildGlobalStringPtr(
      builder, "Mult: %d\nDiv: %f\nSoma: %d\nSub: %d\n", ".str");

  // Chama func_aritmetica_multipla(50, 20)
  LLVMValueRef callArgs[] = {LLVMConstInt(i32Type, 50, false),
                             LLVMConstInt(i32Type, 20, false)};
  LLVMValueRef resultado =
      LLVMBuildCall2(builder, funcType, func, callArgs, 2, "resultado");

  // Extrai cada um dos retornos da struct
  LLVMValueRef resMult =
      LLVMBuildExtractValue(builder, resultado, 0, "mult");
  LLVMValueRef resDiv =
      LLVMBuildExtractValue(builder, resultado, 1, "div");
  LLVMValueRef resSoma =
      LLVMBuildExtractValue(builder, resultado, 2, "soma");
  LLVMValueRef resSub =
      LLVMBuildExtractValue(builder, resultado, 3, "sub");

  // Converte float para double (necessário para varargs/printf na ABI C)
  LLVMValueRef divDouble =
      LLVMBuildFPExt(builder, resDiv, doubleType, "div_double");

  // Imprime os quatro valores retornados
  LLVMValueRef printfArgs[] = {fmtStr, resMult, divDouble, resSoma, resSub};
  LLVMBuildCall2(builder, printfType, printfFn, printfArgs, 5, "");

  // Cria um salto para o bloco de saída.
  LLVMBuildBr(builder, exitMain);

  // Adiciona o bloco de saída e retorna 0
  LLVMPositionBuilderAtEnd(builder, exitMain);
  LLVMValueRef retVal = LLVMBuildLoad2(builder, i32Type, retAlloca, "ret_val");
  LLVMBuildRet(builder, retVal);

  // Imprime o código do módulo em stderr
  LLVMDumpModule(module);

  // Escreve para arquivo bitcode
  if (LLVMWriteBitcodeToFile(module, "function-with-multiple-return-values.bc") != 0) {
    fprintf(stderr, "error writing bitcode to file, skipping\n");
  }

  LLVMDisposeBuilder(builder);
  LLVMDisposeModule(module);
  LLVMContextDispose(context);

  return 0;
}
