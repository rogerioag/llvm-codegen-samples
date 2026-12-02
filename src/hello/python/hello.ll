; ModuleID = "hello.bc"
target triple = "x86_64-pc-linux-gnu"
target datalayout = "e-m:e-p270:32:32-p271:32:32-p272:64:64-i64:64-i128:128-f80:128-n8:16:32:64-S128"

declare i32 @"printf"(i8* %".1", ...)

@"str" = internal constant [15 x i8] c"Hello World!!\0a\00"
define i32 @"main"()
{
entry:
  %".2" = bitcast [15 x i8]* @"str" to i8*
  %".3" = call i32 (i8*, ...) @"printf"(i8* %".2")
  br label %"exit"
exit:
  ret i32 0
}
