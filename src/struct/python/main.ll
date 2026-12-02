; ModuleID = "struct.bc"
target triple = "x86_64-pc-linux-gnu"
target datalayout = "e-m:e-p270:32:32-p271:32:32-p272:64:64-i64:64-i128:128-f80:128-n8:16:32:64-S128"

define i32 @"main"()
{
entry:
  %"p" = alloca {i32, i32}, align 4
  %"px_ptr" = getelementptr {i32, i32}, {i32, i32}* %"p", i32 0, i32 0
  store i32 10, i32* %"px_ptr"
  %"py_ptr" = getelementptr {i32, i32}, {i32, i32}* %"p", i32 0, i32 1
  store i32 20, i32* %"py_ptr"
  %"px_val" = load i32, i32* %"px_ptr"
  %"py_val" = load i32, i32* %"py_ptr"
  %"sum" = add i32 %"px_val", %"py_val"
  ret i32 %"sum"
}
