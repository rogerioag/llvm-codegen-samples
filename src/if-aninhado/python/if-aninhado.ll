; ModuleID = "if-aninhado.bc"
target triple = "x86_64-pc-linux-gnu"
target datalayout = "e-m:e-p270:32:32-p271:32:32-p272:64:64-i64:64-i128:128-f80:128-n8:16:32:64-S128"

define i32 @"main"()
{
entry:
  %"retorno" = alloca i32, align 4
  %"a" = alloca i32, align 4
  %"b" = alloca i32, align 4
  %"c" = alloca i32, align 4
  %"d" = alloca i32, align 4
  store i32 0, i32* %"retorno"
  store i32 5, i32* %"a"
  store i32 10, i32* %"b"
  store i32 20, i32* %"c"
  store i32 0, i32* %"d"
  br label %"if1_begin"
exit:
  ret i32 0
if1_begin:
  %"a_cmp" = load i32, i32* %"a", align 4
  %"b_cmp" = load i32, i32* %"b", align 4
  %"if1_test" = icmp sle i32 %"a_cmp", %"b_cmp"
  br i1 %"if1_test", label %"if1_then", label %"if1_else"
if1_then:
  br label %"if2_begin"
if1_else:
  br label %"if3_begin"
if1_end:
  br label %"exit"
if2_begin:
  %"b_cmp.1" = load i32, i32* %"b", align 4
  %"c_cmp" = load i32, i32* %"c", align 4
  %"if2_test" = icmp sle i32 %"b_cmp.1", %"c_cmp"
  br i1 %"if2_test", label %"if2_then", label %"if2_else"
if2_then:
  store i32 1, i32* %"d"
  br label %"if2_end"
if2_else:
  store i32 2, i32* %"d"
  br label %"if2_end"
if2_end:
  br label %"if1_end"
if3_begin:
  %"b_cmp.2" = load i32, i32* %"b", align 4
  %"c_cmp.1" = load i32, i32* %"c", align 4
  %"if3_test" = icmp sle i32 %"b_cmp.2", %"c_cmp.1"
  br i1 %"if3_test", label %"if3_then", label %"if3_else"
if3_then:
  store i32 3, i32* %"d"
  br label %"if3_end"
if3_else:
  store i32 4, i32* %"d"
  br label %"if3_end"
if3_end:
  br label %"if1_end"
}
