; ModuleID = 'meu_modulo'
source_filename = "meu_modulo"

define i32 @main() {
entry:
  %retorno = alloca i32, align 4
  store i32 0, ptr %retorno, align 4
  %a = alloca i32, align 4
  %b = alloca i32, align 4
  %c = alloca i32, align 4
  store i32 1, ptr %a, align 4
  store i32 2, ptr %b, align 4
  store i32 0, ptr %c, align 4
  br label %ifbegin_1

exit:                                             ; preds = %ifend_2
  %final_ret = load i32, ptr %retorno, align 4
  ret i32 %final_ret

ifbegin_1:                                        ; preds = %entry
  %a_cmp = load i32, ptr %a, align 4
  %b_cmp = load i32, ptr %b, align 4
  %if_test_1 = icmp slt i32 %a_cmp, %b_cmp
  br i1 %if_test_1, label %iftrue_1, label %iffalse_1

iftrue_1:                                         ; preds = %ifbegin_1
  store i32 5, ptr %c, align 4
  br label %ifend_1

iffalse_1:                                        ; preds = %ifbegin_1
  store i32 6, ptr %c, align 4
  br label %ifend_1

ifend_1:                                          ; preds = %iffalse_1, %iftrue_1
  br label %ifbegin_2

ifbegin_2:                                        ; preds = %ifend_1
  %a_ldr_2 = load i32, ptr %a, align 4
  %if_test_2 = icmp slt i32 %a_ldr_2, 1024
  br i1 %if_test_2, label %iftrue_2, label %iffalse_2

iftrue_2:                                         ; preds = %ifbegin_2
  store i32 10, ptr %c, align 4
  br label %ifend_2

iffalse_2:                                        ; preds = %ifbegin_2
  store i32 20, ptr %c, align 4
  br label %ifend_2

ifend_2:                                          ; preds = %iffalse_2, %iftrue_2
  br label %exit
}

