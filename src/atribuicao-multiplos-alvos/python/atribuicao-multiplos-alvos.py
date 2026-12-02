#!/usr/bin/env python3
# -*- coding: utf-8 -*-

import llvmlite
from llvmlite import ir
from llvmlite import binding as llvm

'''
Exemplo de atribuição a múltiplos alvos em LLVM-IR (TPP v1.1):
1. Atribuição múltipla:           a, b := 10, 20
2. Troca simultânea:              a, b := b, a
3. Tupla com dependência cruzada: (a, b) := (b, a + b)
4. Encadeamento:                  x := y := z := 42
5. Desempacotamento de função:    q, r := divmod_fn(17, 5)

Estratégia:
- Avaliar todas as expressões do lado direito primeiro em registradores SSA
  temporários e só depois emitir os `store` para os alvos.
- Para encadeamento, avaliar o valor uma única vez e emitir `store` em cada alvo.
- Para retorno múltiplo, retornar `{ i32, i32 }` via `insertvalue` e desempacotar
  com `extractvalue` antes dos `store`.
'''

# Inicialização do LLVM.
version = [int(p) for p in llvmlite.__version__.split('.')[:2]]
if version < [0, 45]:
    llvm.initialize()

llvm.initialize_all_targets()
llvm.initialize_native_target()
llvm.initialize_native_asmprinter()

# Cria o módulo.
module = ir.Module('atribuicao-multiplos-alvos.bc')
module.triple = llvm.get_process_triple()
target = llvm.Target.from_triple(module.triple)
target_machine = target.create_target_machine()
module.data_layout = target_machine.target_data

# Tipos básicos
i8 = ir.IntType(8)
i32 = ir.IntType(32)
zero = ir.Constant(i32, 0)

# Tipo de retorno agregado { i32, i32 } para divmod_fn
divmod_struct_type = ir.LiteralStructType([i32, i32])


def add_global_string(mod, text, name):
    data = (text + "\0").encode("utf8")
    c_str = ir.Constant(ir.ArrayType(i8, len(data)), bytearray(data))
    gvar = ir.GlobalVariable(mod, c_str.type, name=name)
    gvar.linkage = "private"
    gvar.unnamed_addr = True
    gvar.global_constant = True
    gvar.align = 1
    gvar.initializer = c_str
    return gvar


# Strings de formato para printf
fmt1 = add_global_string(module, "Atribuicao multipla: a=%d, b=%d\n", ".str.1")
fmt2 = add_global_string(module, "Troca (a, b := b, a): a=%d, b=%d\n", ".str.2")
fmt3 = add_global_string(module, "Tupla ((a, b) := (b, a + b)): a=%d, b=%d\n", ".str.3")
fmt4 = add_global_string(module, "Encadeamento (x := y := z := 42): x=%d, y=%d, z=%d\n", ".str.4")
fmt5 = add_global_string(module, "Desempacotamento (q, r := divmod(17, 5)): q=%d, r=%d\n", ".str.5")

# Declaração da função printf da libc
t_printf = ir.FunctionType(i32, [i8.as_pointer()], var_arg=True)
printf = ir.Function(module, t_printf, name="printf")

# =========================================================================
# Função auxiliar: { i32, i32 } @divmod_fn(i32 %dividendo, i32 %divisor)
# =========================================================================
t_divmod = ir.FunctionType(divmod_struct_type, [i32, i32])
divmod_fn = ir.Function(module, t_divmod, name="divmod_fn")
divmod_fn.args[0].name = "dividendo"
divmod_fn.args[1].name = "divisor"

entry_dm = divmod_fn.append_basic_block(name="entry")
exit_dm = divmod_fn.append_basic_block(name="exit")

builder = ir.IRBuilder(entry_dm)
dividendo, divisor = divmod_fn.args
quo = builder.sdiv(dividendo, divisor, name="quociente")
rem = builder.srem(dividendo, divisor, name="resto")

agg0 = builder.insert_value(ir.Constant(divmod_struct_type, ir.Undefined), quo, 0, name="agg0")
agg1 = builder.insert_value(agg0, rem, 1, name="agg1")

builder.branch(exit_dm)
builder.position_at_start(exit_dm)
builder.ret(agg1)

# =========================================================================
# Função principal: i32 @main()
# =========================================================================
t_main = ir.FunctionType(i32, [])
main = ir.Function(module, t_main, name="main")

entry_main = main.append_basic_block(name="entry")
exit_main = main.append_basic_block(name="exit")

builder = ir.IRBuilder(entry_main)

# Alocação e inicialização das variáveis locais
retorno = builder.alloca(i32, name="retorno")
a = builder.alloca(i32, name="a")
b = builder.alloca(i32, name="b")
x = builder.alloca(i32, name="x")
y = builder.alloca(i32, name="y")
z = builder.alloca(i32, name="z")
q = builder.alloca(i32, name="q")
r = builder.alloca(i32, name="r")

for var in (retorno, a, b, x, y, z, q, r):
    var.align = 4
    builder.store(zero, var)


def call_printf(fmt_gvar, *vals):
    fmt_ptr = builder.gep(fmt_gvar, [zero, zero], inbounds=True)
    builder.call(printf, [fmt_ptr, *vals])


# -------------------------------------------------------------------------
# 1. Atribuição múltipla: a, b := 10, 20
#    Avalia todo o lado direito antes de emitir os stores.
# -------------------------------------------------------------------------
rhs_vals = [ir.Constant(i32, 10), ir.Constant(i32, 20)]
for target_var, val in zip((a, b), rhs_vals):
    builder.store(val, target_var)

call_printf(fmt1, builder.load(a, name="a_p1"), builder.load(b, name="b_p1"))

# -------------------------------------------------------------------------
# 2. Troca simultânea: a, b := b, a
#    Carrega ambos os valores em registradores SSA antes dos stores.
# -------------------------------------------------------------------------
swap_vals = [builder.load(b, name="swap_b"), builder.load(a, name="swap_a")]
for target_var, val in zip((a, b), swap_vals):
    builder.store(val, target_var)

call_printf(fmt2, builder.load(a, name="a_p2"), builder.load(b, name="b_p2"))

# -------------------------------------------------------------------------
# 3. Tupla com dependência cruzada: (a, b) := (b, a + b)
#    Avalia b e (a + b) antes de modificar a ou b.
# -------------------------------------------------------------------------
tup_a = builder.load(a, name="tup_a")
tup_b = builder.load(b, name="tup_b")
tup_vals = [tup_b, builder.add(tup_a, tup_b, name="tup_sum")]
for target_var, val in zip((a, b), tup_vals):
    builder.store(val, target_var)

call_printf(fmt3, builder.load(a, name="a_p3"), builder.load(b, name="b_p3"))

# -------------------------------------------------------------------------
# 4. Encadeamento: x := y := z := 42
#    Avalia o valor uma única vez e armazena da direita para a esquerda.
# -------------------------------------------------------------------------
chain_val = ir.Constant(i32, 42)
for target_var in (z, y, x):
    builder.store(chain_val, target_var)

call_printf(
    fmt4,
    builder.load(x, name="x_p4"),
    builder.load(y, name="y_p4"),
    builder.load(z, name="z_p4"),
)

# -------------------------------------------------------------------------
# 5. Desempacotamento de retorno múltiplo: q, r := divmod_fn(17, 5)
# -------------------------------------------------------------------------
dm_res = builder.call(
    divmod_fn,
    [ir.Constant(i32, 17), ir.Constant(i32, 5)],
    name="dm_res",
)
dm_vals = [
    builder.extract_value(dm_res, 0, name="dm_q"),
    builder.extract_value(dm_res, 1, name="dm_r"),
]
for target_var, val in zip((q, r), dm_vals):
    builder.store(val, target_var)

call_printf(fmt5, builder.load(q, name="q_p5"), builder.load(r, name="r_p5"))

# Salto para o bloco de saída
builder.branch(exit_main)

# Bloco de saída
builder.position_at_start(exit_main)
builder.ret(builder.load(retorno, name="ret_val"))

# Salva o módulo em arquivo .ll
with open("atribuicao-multiplos-alvos.ll", "w") as arquivo:
    arquivo.write(str(module))

print(module)

# Finaliza a execução do LLVM.
llvm.shutdown()
