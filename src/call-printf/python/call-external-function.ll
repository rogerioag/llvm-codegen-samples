; ModuleID = "call-external-function.bc"
target triple = "x86_64-pc-linux-gnu"
target datalayout = "e-m:e-p270:32:32-p271:32:32-p272:64:64-i64:64-i128:128-f80:128-n8:16:32:64-S128"

declare void @"escrevaInteiro"(i32 %".1")

declare void @"escrevaChar"(i8* %".1", ...)

define i32 @"main"()
{
entry:
  %"string" = alloca [15 x i8]
  store [15 x i8] c"Hello world!!\0a\00", [15 x i8]* %"string"
  %".3" = bitcast [15 x i8]* %"string" to i8*
  call void (i8*, ...) @"escrevaChar"(i8* %".3", [15 x i8]* %"string")
  call void @"escrevaInteiro"(i32 23)
  br label %"exit"
exit:
  %"variavel_retorno" = alloca i32, align 4
  store i32 0, i32* %"variavel_retorno"
  %"retorno" = load i32, i32* %"variavel_retorno", align 4
  ret i32 %"retorno"
}
