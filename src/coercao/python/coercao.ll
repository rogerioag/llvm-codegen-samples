; ModuleID = "coercao.bc"
target triple = "x86_64-pc-linux-gnu"
target datalayout = "e-m:e-p270:32:32-p271:32:32-p272:64:64-i64:64-i128:128-f80:128-n8:16:32:64-S128"

define i32 @"main"()
{
entry:
  %"retorno" = alloca i32, align 4
  store i32 0, i32* %"retorno"
  %"a" = alloca i32, align 4
  store i32 1, i32* %"a"
  %"b" = alloca float, align 4
  store float 0x3ff0000000000000, float* %"b"
  %"temp1" = load i32, i32* %"a"
  %"temp2" = sitofp i32 %"temp1" to float
  %"temp3" = load float, float* %"b"
  %"temp4" = fadd float %"temp2", %"temp3"
  %"temp5" = fptosi float %"temp4" to i32
  store i32 %"temp5", i32* %"a"
  %"temp6" = load float, float* %"b"
  %"temp7" = load i32, i32* %"a"
  %"temp8" = sitofp i32 %"temp7" to float
  %"temp9" = fadd float %"temp6", %"temp8"
  store float %"temp9", float* %"b"
  br label %"exit"
exit:
  %"temp_retorno" = load i32, i32* %"retorno"
  ret i32 %"temp_retorno"
}
