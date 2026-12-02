; ModuleID = 'if_simples_module'
source_filename = "if_simples_module"

define i32 @main() {
entry:
  %a = alloca i32, align 4
  %b = alloca i32, align 4
  store i32 10, ptr %a, align 4
  store i32 30, ptr %b, align 4
  %a_cmp = load i32, ptr %a, align 4
  %if_test = icmp sge i32 %a_cmp, 10
  br i1 %if_test, label %iftrue, label %ifend

exit:                                             ; preds = %ifend
  %ret_val = load i32, ptr %b, align 4
  ret i32 %ret_val

iftrue:                                           ; preds = %entry
  %b_val = load i32, ptr %b, align 4
  store i32 %b_val, ptr %a, align 4
  br label %ifend

ifend:                                            ; preds = %iftrue, %entry
  br label %exit
}
