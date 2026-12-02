; ModuleID = "function-with-multiple-return-values.bc"
target triple = "x86_64-pc-linux-gnu"
target datalayout = "e-m:e-p270:32:32-p271:32:32-p272:64:64-i64:64-i128:128-f80:128-n8:16:32:64-S128"

@".str" = private unnamed_addr constant [35 x i8] c"Mult: %d\0aDiv: %f\0aSoma: %d\0aSub: %d\0a\00", align 1
declare i32 @"printf"(i8* %".1", ...)

define {i32, float, i32, i32} @"func_aritmetica_multipla"(i32 %"a", i32 %"b")
{
entry:
  %"mult" = mul i32 %"a", %"b"
  %"a_flt" = sitofp i32 %"a" to float
  %"b_flt" = sitofp i32 %"b" to float
  %"div" = fdiv float %"a_flt", %"b_flt"
  %"soma" = add i32 %"a", %"b"
  %"sub" = sub i32 %"a", %"b"
  %"agg0" = insertvalue {i32, float, i32, i32} undef, i32 %"mult", 0
  %"agg1" = insertvalue {i32, float, i32, i32} %"agg0", float %"div", 1
  %"agg2" = insertvalue {i32, float, i32, i32} %"agg1", i32 %"soma", 2
  %"agg3" = insertvalue {i32, float, i32, i32} %"agg2", i32 %"sub", 3
  br label %"exit"
exit:
  ret {i32, float, i32, i32} %"agg3"
}

define i32 @"main"()
{
entry:
  %"retorno" = alloca i32, align 4
  store i32 0, i32* %"retorno"
  %"resultado" = call {i32, float, i32, i32} @"func_aritmetica_multipla"(i32 50, i32 20)
  %"mult" = extractvalue {i32, float, i32, i32} %"resultado", 0
  %"div" = extractvalue {i32, float, i32, i32} %"resultado", 1
  %"soma" = extractvalue {i32, float, i32, i32} %"resultado", 2
  %"sub" = extractvalue {i32, float, i32, i32} %"resultado", 3
  %"div_double" = fpext float %"div" to double
  %"fmt_ptr" = getelementptr inbounds [35 x i8], [35 x i8]* @".str", i32 0, i32 0
  %".3" = call i32 (i8*, ...) @"printf"(i8* %"fmt_ptr", i32 %"mult", double %"div_double", i32 %"soma", i32 %"sub")
  br label %"exit"
exit:
  %"ret_val" = load i32, i32* %"retorno"
  ret i32 %"ret_val"
}
