; ModuleID = "for.bc"
target triple = "x86_64-pc-linux-gnu"
target datalayout = "e-m:e-p270:32:32-p271:32:32-p272:64:64-i64:64-i128:128-f80:128-n8:16:32:64-S128"

define i32 @"main"()
{
entry:
  %"retorno" = alloca i32, align 4
  %"i" = alloca i32, align 4
  store i32 0, i32* %"i"
  %"a" = alloca i32, align 4
  store i32 0, i32* %"a"
  br label %"loop.cond"
exit:
  ret i32 0
loop.cond:
  %".5" = load i32, i32* %"i"
  %".6" = icmp slt i32 %".5", 1024
  br i1 %".6", label %"loop.body", label %"loop.end"
loop.body:
  %".8" = load i32, i32* %"i"
  store i32 %".8", i32* %"a"
  br label %"loop.inc"
loop.inc:
  %".11" = load i32, i32* %"i"
  %".12" = add i32 %".11", 1
  store i32 %".12", i32* %"i"
  br label %"loop.cond"
loop.end:
  br label %"exit"
}
