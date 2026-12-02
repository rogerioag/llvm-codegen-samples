; ModuleID = "meu_modulo.bc"
target triple = "unknown-unknown-unknown"
target datalayout = ""

declare void @"escrevaInteiro"(i32 %".1")

define i32 @"main"()
{
bloco_entrada:
  %"a" = alloca i32, align 4
  store i32 10, i32* %"a"
  br label %"valida_while"
bloco_saida:
  ret i32 0
valida_while:
  %".4" = load i32, i32* %"a"
  %".5" = icmp sgt i32 %".4", 0
  br i1 %".5", label %"executa_while", label %"bloco_saida"
executa_while:
  %".7" = load i32, i32* %"a"
  call void @"escrevaInteiro"(i32 %".7")
  %".9" = load i32, i32* %"a"
  %".10" = sub i32 %".9", 1
  store i32 %".10", i32* %"a"
  br label %"valida_while"
}
