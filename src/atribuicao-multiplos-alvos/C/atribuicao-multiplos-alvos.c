#include <llvm-c/BitWriter.h>
#include <llvm-c/Core.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

/*
Exemplo de atribuição a múltiplos alvos em LLVM-IR (TPP v1.1):
1. Atribuição múltipla:           a, b := 10, 20
2. Troca simultânea:              a, b := b, a
3. Tupla com dependência cruzada: (a, b) := (b, a + b)
4. Encadeamento:                  x := y := z := 42
5. Desempacotamento de função:    q, r := divmod_fn(17, 5)

Estratégia:
- Avaliar todas as expressões do lado direito primeiro em registradores SSA
  temporários e só depois emitir os `store` para os alvos.
- Para encadeamento, avaliar o valor uma única vez e emitir `store` em cada alvo.
- Para retorno múltiplo, retornar `{ i32, i32 }` via `insertvalue` e desempacotar
  com `extractvalue` antes dos `store`.
*/

int main(int argc, char *argv[]) {
  LLVMContextRef context = LLVMContextCreate();
  LLVMModuleRef module = LLVMModuleCreateWithNameInContext(
      "atribuicao-multiplos-alvos.bc", context);
  LLVMBuilderRef builder = LLVMCreateBuilderInContext(context);

  LLVMTypeRef i32Type = LLVMInt32TypeInContext(context);
  LLVMTypeRef ptrType = LLVMPointerTypeInContext(context, 0);

  // Tipo de retorno agregado { i32, i32 } para divmod_fn
  LLVMTypeRef divmodFields[] = {i32Type, i32Type};
  LLVMTypeRef divmodStructType =
      LLVMStructTypeInContext(context, divmodFields, 2, false);

  // Declaração externa de printf: i32 @printf(ptr, ...)
  LLVMTypeRef printfParams[] = {ptrType};
  LLVMTypeRef printfType = LLVMFunctionType(i32Type, printfParams, 1, true);
  LLVMValueRef printfFn = LLVMAddFunction(module, "printf", printfType);

  // =========================================================================
  // Função auxiliar: { i32, i32 } @divmod_fn(i32 %dividendo, i32 %divisor)
  // =========================================================================
  LLVMTypeRef divmodParams[] = {i32Type, i32Type};
  LLVMTypeRef divmodFuncType =
      LLVMFunctionType(divmodStructType, divmodParams, 2, false);
  LLVMValueRef divmodFn =
      LLVMAddFunction(module, "divmod_fn", divmodFuncType);

  LLVMValueRef pDividendo = LLVMGetParam(divmodFn, 0);
  LLVMSetValueName2(pDividendo, "dividendo", 9);
  LLVMValueRef pDivisor = LLVMGetParam(divmodFn, 1);
  LLVMSetValueName2(pDivisor, "divisor", 7);

  LLVMBasicBlockRef entryDivmod =
      LLVMAppendBasicBlockInContext(context, divmodFn, "entry");
  LLVMBasicBlockRef exitDivmod =
      LLVMAppendBasicBlockInContext(context, divmodFn, "exit");

  LLVMPositionBuilderAtEnd(builder, entryDivmod);
  LLVMValueRef quo = LLVMBuildSDiv(builder, pDividendo, pDivisor, "quociente");
  LLVMValueRef rem = LLVMBuildSRem(builder, pDividendo, pDivisor, "resto");

  LLVMValueRef dmAgg0 = LLVMBuildInsertValue(
      builder, LLVMGetPoison(divmodStructType), quo, 0, "agg0");
  LLVMValueRef dmAgg1 =
      LLVMBuildInsertValue(builder, dmAgg0, rem, 1, "agg1");

  LLVMBuildBr(builder, exitDivmod);
  LLVMPositionBuilderAtEnd(builder, exitDivmod);
  LLVMBuildRet(builder, dmAgg1);

  // =========================================================================
  // Função principal: i32 @main()
  // =========================================================================
  LLVMTypeRef mainFuncType = LLVMFunctionType(i32Type, NULL, 0, false);
  LLVMValueRef mainFn = LLVMAddFunction(module, "main", mainFuncType);

  LLVMBasicBlockRef entryMain =
      LLVMAppendBasicBlockInContext(context, mainFn, "entry");
  LLVMBasicBlockRef exitMain =
      LLVMAppendBasicBlockInContext(context, mainFn, "exit");

  LLVMPositionBuilderAtEnd(builder, entryMain);

  LLVMValueRef zero = LLVMConstInt(i32Type, 0, false);

  // Alocação das variáveis locais
  LLVMValueRef retAlloca = LLVMBuildAlloca(builder, i32Type, "retorno");
  LLVMValueRef a = LLVMBuildAlloca(builder, i32Type, "a");
  LLVMValueRef b = LLVMBuildAlloca(builder, i32Type, "b");
  LLVMValueRef x = LLVMBuildAlloca(builder, i32Type, "x");
  LLVMValueRef y = LLVMBuildAlloca(builder, i32Type, "y");
  LLVMValueRef z = LLVMBuildAlloca(builder, i32Type, "z");
  LLVMValueRef q = LLVMBuildAlloca(builder, i32Type, "q");
  LLVMValueRef r = LLVMBuildAlloca(builder, i32Type, "r");

  LLVMBuildStore(builder, zero, retAlloca);
  LLVMBuildStore(builder, zero, a);
  LLVMBuildStore(builder, zero, b);
  LLVMBuildStore(builder, zero, x);
  LLVMBuildStore(builder, zero, y);
  LLVMBuildStore(builder, zero, z);
  LLVMBuildStore(builder, zero, q);
  LLVMBuildStore(builder, zero, r);

  // Strings de formato para printf
  LLVMValueRef fmt1 = LLVMBuildGlobalStringPtr(
      builder, "Atribuicao multipla: a=%d, b=%d\n", ".str.1");
  LLVMValueRef fmt2 = LLVMBuildGlobalStringPtr(
      builder, "Troca (a, b := b, a): a=%d, b=%d\n", ".str.2");
  LLVMValueRef fmt3 = LLVMBuildGlobalStringPtr(
      builder, "Tupla ((a, b) := (b, a + b)): a=%d, b=%d\n", ".str.3");
  LLVMValueRef fmt4 = LLVMBuildGlobalStringPtr(
      builder, "Encadeamento (x := y := z := 42): x=%d, y=%d, z=%d\n", ".str.4");
  LLVMValueRef fmt5 = LLVMBuildGlobalStringPtr(
      builder, "Desempacotamento (q, r := divmod(17, 5)): q=%d, r=%d\n", ".str.5");

  // -------------------------------------------------------------------------
  // 1. Atribuição múltipla: a, b := 10, 20
  //    Avalia todo o lado direito antes de emitir os stores.
  // -------------------------------------------------------------------------
  LLVMValueRef rhs1_0 = LLVMConstInt(i32Type, 10, false);
  LLVMValueRef rhs1_1 = LLVMConstInt(i32Type, 20, false);
  LLVMBuildStore(builder, rhs1_0, a);
  LLVMBuildStore(builder, rhs1_1, b);

  LLVMValueRef p1Args[] = {
      fmt1, LLVMBuildLoad2(builder, i32Type, a, "a_p1"),
      LLVMBuildLoad2(builder, i32Type, b, "b_p1")};
  LLVMBuildCall2(builder, printfType, printfFn, p1Args, 3, "");

  // -------------------------------------------------------------------------
  // 2. Troca simultânea: a, b := b, a
  //    Carrega ambos os valores em registradores SSA antes dos stores.
  // -------------------------------------------------------------------------
  LLVMValueRef swap_tmp0 = LLVMBuildLoad2(builder, i32Type, b, "swap_b");
  LLVMValueRef swap_tmp1 = LLVMBuildLoad2(builder, i32Type, a, "swap_a");
  LLVMBuildStore(builder, swap_tmp0, a);
  LLVMBuildStore(builder, swap_tmp1, b);

  LLVMValueRef p2Args[] = {
      fmt2, LLVMBuildLoad2(builder, i32Type, a, "a_p2"),
      LLVMBuildLoad2(builder, i32Type, b, "b_p2")};
  LLVMBuildCall2(builder, printfType, printfFn, p2Args, 3, "");

  // -------------------------------------------------------------------------
  // 3. Tupla com dependência cruzada: (a, b) := (b, a + b)
  //    Avalia b e (a + b) antes de modificar a ou b.
  // -------------------------------------------------------------------------
  LLVMValueRef tup_a = LLVMBuildLoad2(builder, i32Type, a, "tup_a");
  LLVMValueRef tup_b = LLVMBuildLoad2(builder, i32Type, b, "tup_b");
  LLVMValueRef tup_tmp0 = tup_b;
  LLVMValueRef tup_tmp1 = LLVMBuildAdd(builder, tup_a, tup_b, "tup_sum");
  LLVMBuildStore(builder, tup_tmp0, a);
  LLVMBuildStore(builder, tup_tmp1, b);

  LLVMValueRef p3Args[] = {
      fmt3, LLVMBuildLoad2(builder, i32Type, a, "a_p3"),
      LLVMBuildLoad2(builder, i32Type, b, "b_p3")};
  LLVMBuildCall2(builder, printfType, printfFn, p3Args, 3, "");

  // -------------------------------------------------------------------------
  // 4. Encadeamento: x := y := z := 42
  //    Avalia o valor uma única vez e armazena da direita para a esquerda.
  // -------------------------------------------------------------------------
  LLVMValueRef chainVal = LLVMConstInt(i32Type, 42, false);
  LLVMBuildStore(builder, chainVal, z);
  LLVMBuildStore(builder, chainVal, y);
  LLVMBuildStore(builder, chainVal, x);

  LLVMValueRef p4Args[] = {
      fmt4, LLVMBuildLoad2(builder, i32Type, x, "x_p4"),
      LLVMBuildLoad2(builder, i32Type, y, "y_p4"),
      LLVMBuildLoad2(builder, i32Type, z, "z_p4")};
  LLVMBuildCall2(builder, printfType, printfFn, p4Args, 4, "");

  // -------------------------------------------------------------------------
  // 5. Desempacotamento de retorno múltiplo: q, r := divmod_fn(17, 5)
  // -------------------------------------------------------------------------
  LLVMValueRef dmArgs[] = {LLVMConstInt(i32Type, 17, false),
                           LLVMConstInt(i32Type, 5, false)};
  LLVMValueRef dmRes =
      LLVMBuildCall2(builder, divmodFuncType, divmodFn, dmArgs, 2, "dm_res");
  LLVMValueRef dmQ = LLVMBuildExtractValue(builder, dmRes, 0, "dm_q");
  LLVMValueRef dmR = LLVMBuildExtractValue(builder, dmRes, 1, "dm_r");
  LLVMBuildStore(builder, dmQ, q);
  LLVMBuildStore(builder, dmR, r);

  LLVMValueRef p5Args[] = {
      fmt5, LLVMBuildLoad2(builder, i32Type, q, "q_p5"),
      LLVMBuildLoad2(builder, i32Type, r, "r_p5")};
  LLVMBuildCall2(builder, printfType, printfFn, p5Args, 3, "");

  // Salto para o bloco de saída
  LLVMBuildBr(builder, exitMain);

  // Bloco de saída
  LLVMPositionBuilderAtEnd(builder, exitMain);
  LLVMValueRef retVal = LLVMBuildLoad2(builder, i32Type, retAlloca, "ret_val");
  LLVMBuildRet(builder, retVal);

  // Imprime o módulo em stderr
  LLVMDumpModule(module);

  // Escreve o bitcode em arquivo
  if (LLVMWriteBitcodeToFile(module, "atribuicao-multiplos-alvos.bc") != 0) {
    fprintf(stderr, "error writing bitcode to file, skipping\n");
  }

  LLVMDisposeBuilder(builder);
  LLVMDisposeModule(module);
  LLVMContextDispose(context);

  return 0;
}
