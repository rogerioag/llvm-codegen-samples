; ModuleID = "switch_module.bc"
target triple = "x86_64-pc-linux-gnu"
target datalayout = "e-m:e-p270:32:32-p271:32:32-p272:64:64-i64:64-i128:128-f80:128-n8:16:32:64-S128"

define i32 @"main"()
{
entry:
  %"a" = alloca i32, align 4
  %"b" = alloca i32, align 4
  store i32 2, i32* %"a"
  store i32 0, i32* %"b"
  %"a_val" = load i32, i32* %"a"
  switch i32 %"a_val", label %"default" [i32 1, label %"case1" i32 2, label %"case2"]
case1:
  store i32 10, i32* %"b"
  br label %"merge"
case2:
  store i32 20, i32* %"b"
  br label %"merge"
default:
  store i32 30, i32* %"b"
  br label %"merge"
merge:
  %"b_val" = load i32, i32* %"b"
  ret i32 %"b_val"
}
