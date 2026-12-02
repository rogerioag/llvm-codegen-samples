; ModuleID = "do-while.bc"
target triple = "x86_64-pc-linux-gnu"
target datalayout = "e-m:e-p270:32:32-p271:32:32-p272:64:64-i64:64-i128:128-f80:128-n8:16:32:64-S128"

define i32 @"main"()
{
entry:
  %"retorno" = alloca i32, align 4
  %"i" = alloca i32, align 4
  %"a" = alloca i32, align 4
  store i32 0, i32* %"retorno"
  store i32 0, i32* %"i"
  store i32 0, i32* %"a"
  br label %"loop.body"
exit:
  ret i32 0
loop.body:
  store i32 5, i32* %"a"
  br label %"loop.inc"
loop.cond:
  %"i.1" = load i32, i32* %"i", align 4
  %"comp" = icmp slt i32 %"i.1", 1024
  br i1 %"comp", label %"loop.body", label %"loop.end"
loop.inc:
  %".8" = load i32, i32* %"i"
  %".9" = add i32 %".8", 1
  store i32 %".9", i32* %"i"
  br label %"loop.cond"
loop.end:
  br label %"exit"
}
