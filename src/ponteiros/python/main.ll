; ModuleID = "ponteiros_module.bc"
target triple = "x86_64-pc-linux-gnu"
target datalayout = "e-m:e-p270:32:32-p271:32:32-p272:64:64-i64:64-i128:128-f80:128-n8:16:32:64-S128"

define i32 @"main"()
{
entry:
  %"a" = alloca i32, align 4
  store i32 10, i32* %"a"
  %"p" = alloca ptr, align 8
  store i32* %"a", ptr %"p"
  %"p_val" = load ptr, ptr %"p"
  store i32 20, ptr %"p_val"
  %"a_val" = load i32, i32* %"a"
  ret i32 %"a_val"
}
