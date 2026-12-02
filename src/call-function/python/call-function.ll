; ModuleID = "call-function.bc"
target triple = "x86_64-pc-linux-gnu"
target datalayout = "e-m:e-p270:32:32-p271:32:32-p272:64:64-i64:64-i128:128-f80:128-n8:16:32:64-S128"

define i32 @"soma"(i32 %"a", i32 %"b")
{
entry:
  %"a_addr" = alloca i32
  %"b_addr" = alloca i32
  store i32 %"a", i32* %"a_addr"
  store i32 %"b", i32* %"b_addr"
  %"a_load" = load i32, i32* %"a_addr"
  %"b_load" = load i32, i32* %"b_addr"
  %"add_temp" = add i32 %"a_load", %"b_load"
  br label %"exit"
exit:
  ret i32 %"add_temp"
}

define i32 @"main"()
{
entry:
  %"retorno" = alloca i32
  store i32 0, i32* %"retorno"
  %"a" = alloca i32
  %"b" = alloca i32
  store i32 1, i32* %"a"
  store i32 2, i32* %"b"
  %"res" = alloca i32
  %".5" = load i32, i32* %"a"
  %".6" = load i32, i32* %"b"
  %"res_call" = call i32 @"soma"(i32 %".5", i32 %".6")
  store i32 %"res_call", i32* %"res"
  br label %"exit"
exit:
  %"ret_temp" = load i32, i32* %"res", align 4
  ret i32 %"ret_temp"
}
