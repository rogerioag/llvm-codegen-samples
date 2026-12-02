; ModuleID = "atribuicao-multiplos-alvos.bc"
target triple = "x86_64-pc-linux-gnu"
target datalayout = "e-m:e-p270:32:32-p271:32:32-p272:64:64-i64:64-i128:128-f80:128-n8:16:32:64-S128"

@".str.1" = private unnamed_addr constant [33 x i8] c"Atribuicao multipla: a=%d, b=%d\0a\00", align 1
@".str.2" = private unnamed_addr constant [34 x i8] c"Troca (a, b := b, a): a=%d, b=%d\0a\00", align 1
@".str.3" = private unnamed_addr constant [42 x i8] c"Tupla ((a, b) := (b, a + b)): a=%d, b=%d\0a\00", align 1
@".str.4" = private unnamed_addr constant [52 x i8] c"Encadeamento (x := y := z := 42): x=%d, y=%d, z=%d\0a\00", align 1
@".str.5" = private unnamed_addr constant [54 x i8] c"Desempacotamento (q, r := divmod(17, 5)): q=%d, r=%d\0a\00", align 1
declare i32 @"printf"(i8* %".1", ...)

define {i32, i32} @"divmod_fn"(i32 %"dividendo", i32 %"divisor")
{
entry:
  %"quociente" = sdiv i32 %"dividendo", %"divisor"
  %"resto" = srem i32 %"dividendo", %"divisor"
  %"agg0" = insertvalue {i32, i32} undef, i32 %"quociente", 0
  %"agg1" = insertvalue {i32, i32} %"agg0", i32 %"resto", 1
  br label %"exit"
exit:
  ret {i32, i32} %"agg1"
}

define i32 @"main"()
{
entry:
  %"retorno" = alloca i32, align 4
  %"a" = alloca i32, align 4
  %"b" = alloca i32, align 4
  %"x" = alloca i32, align 4
  %"y" = alloca i32, align 4
  %"z" = alloca i32, align 4
  %"q" = alloca i32, align 4
  %"r" = alloca i32, align 4
  store i32 0, i32* %"retorno"
  store i32 0, i32* %"a"
  store i32 0, i32* %"b"
  store i32 0, i32* %"x"
  store i32 0, i32* %"y"
  store i32 0, i32* %"z"
  store i32 0, i32* %"q"
  store i32 0, i32* %"r"
  store i32 10, i32* %"a"
  store i32 20, i32* %"b"
  %"a_p1" = load i32, i32* %"a"
  %"b_p1" = load i32, i32* %"b"
  %".12" = getelementptr inbounds [33 x i8], [33 x i8]* @".str.1", i32 0, i32 0
  %".13" = call i32 (i8*, ...) @"printf"(i8* %".12", i32 %"a_p1", i32 %"b_p1")
  %"swap_b" = load i32, i32* %"b"
  %"swap_a" = load i32, i32* %"a"
  store i32 %"swap_b", i32* %"a"
  store i32 %"swap_a", i32* %"b"
  %"a_p2" = load i32, i32* %"a"
  %"b_p2" = load i32, i32* %"b"
  %".16" = getelementptr inbounds [34 x i8], [34 x i8]* @".str.2", i32 0, i32 0
  %".17" = call i32 (i8*, ...) @"printf"(i8* %".16", i32 %"a_p2", i32 %"b_p2")
  %"tup_a" = load i32, i32* %"a"
  %"tup_b" = load i32, i32* %"b"
  %"tup_sum" = add i32 %"tup_a", %"tup_b"
  store i32 %"tup_b", i32* %"a"
  store i32 %"tup_sum", i32* %"b"
  %"a_p3" = load i32, i32* %"a"
  %"b_p3" = load i32, i32* %"b"
  %".20" = getelementptr inbounds [42 x i8], [42 x i8]* @".str.3", i32 0, i32 0
  %".21" = call i32 (i8*, ...) @"printf"(i8* %".20", i32 %"a_p3", i32 %"b_p3")
  store i32 42, i32* %"z"
  store i32 42, i32* %"y"
  store i32 42, i32* %"x"
  %"x_p4" = load i32, i32* %"x"
  %"y_p4" = load i32, i32* %"y"
  %"z_p4" = load i32, i32* %"z"
  %".25" = getelementptr inbounds [52 x i8], [52 x i8]* @".str.4", i32 0, i32 0
  %".26" = call i32 (i8*, ...) @"printf"(i8* %".25", i32 %"x_p4", i32 %"y_p4", i32 %"z_p4")
  %"dm_res" = call {i32, i32} @"divmod_fn"(i32 17, i32 5)
  %"dm_q" = extractvalue {i32, i32} %"dm_res", 0
  %"dm_r" = extractvalue {i32, i32} %"dm_res", 1
  store i32 %"dm_q", i32* %"q"
  store i32 %"dm_r", i32* %"r"
  %"q_p5" = load i32, i32* %"q"
  %"r_p5" = load i32, i32* %"r"
  %".29" = getelementptr inbounds [54 x i8], [54 x i8]* @".str.5", i32 0, i32 0
  %".30" = call i32 (i8*, ...) @"printf"(i8* %".29", i32 %"q_p5", i32 %"r_p5")
  br label %"exit"
exit:
  %"ret_val" = load i32, i32* %"retorno"
  ret i32 %"ret_val"
}
