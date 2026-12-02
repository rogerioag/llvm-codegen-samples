; ModuleID = 'meu_modulo'
source_filename = "meu_modulo"

@B = common global [2048 x [2048 x i64]] zeroinitializer, align 16

define i64 @main() {
entry:
  %retorno = alloca i64, align 8
  store i64 0, ptr %retorno, align 4
  %D = alloca [2048 x [2048 x float]], i64 0, align 16
  %elem_of_B = load i64, ptr getelementptr inbounds ([2048 x [2048 x i64]], ptr @B, i32 0, i32 1, i32 1), align 4
  %temp = add i64 %elem_of_B, 10
  store i64 %temp, ptr getelementptr inbounds ([2048 x [2048 x i64]], ptr @B, i32 0, i32 0, i32 1), align 4
  %ptr_D_1_1 = getelementptr inbounds [2048 x [2048 x float]], ptr %D, i32 0, i32 1, i32 1
  %elem_of_D = load float, ptr %ptr_D_1_1, align 4
  %temp2 = fadd float %elem_of_D, 1.000000e+01
  %ptr_D_0_1 = getelementptr inbounds [2048 x [2048 x float]], ptr %D, i32 0, i32 0, i32 1
  store float %temp2, ptr %ptr_D_0_1, align 4
  br label %end

end:                                              ; preds = %entry
  %0 = load i64, ptr %retorno, align 4
  ret i64 %0
}
