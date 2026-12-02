; ModuleID = "if-simples.bc"
target triple = "x86_64-pc-linux-gnu"
target datalayout = "e-m:e-p270:32:32-p271:32:32-p272:64:64-i64:64-i128:128-f80:128-n8:16:32:64-S128"

define i32 @"main"()
{
entry:
  %"a" = alloca i32, align 4
  store i32 10, i32* %"a"
  %"b" = alloca i32, align 4
  store i32 30, i32* %"b"
  br label %"if"
if:
  %".5" = load i32, i32* %"a"
  %"a >= 10" = icmp sge i32 %".5", 10
  br i1 %"a >= 10", label %"if.if", label %"if.endif"
if.if:
  %".7" = load i32, i32* %"b"
  store i32 %".7", i32* %"a"
  br label %"if.endif"
if.endif:
  br label %"exit"
exit:
  %".11" = load i32, i32* %"b"
  ret i32 %".11"
}
