#!/usr/bin/env python
# -*- coding: utf-8 -*

import llvmlite
from llvmlite import ir
from llvmlite import binding as llvm

'''
Este módulo contém uma função main e cria um conjunto de ifs aninhados.
Será gerado um código em LLVM como este em C:

int main() {
	int a = 5;
	int b = 10;
	int c = 20;
	int d = 0;

	if (a <= b) {
		if (b <= c) {
			d = 1;
		}
		else {
			d = 2;
		}
	}
	else {
		if (b <= c) {
			d = 3;
		}
		else {
			d = 4;
		}
	}

	return 0;
}

'''

# Inicialização do LLVM.
# Parse the major and minor version numbers
version = [int(p) for p in llvmlite.__version__.split('.')[:2]]

# Only call initialize() on versions older than 0.45
if version < [0, 45]:
    llvm.initialize()

llvm.initialize_all_targets()
llvm.initialize_native_target()
llvm.initialize_native_asmprinter()

# Cria o módulo.
module = ir.Module('if-aninhado.bc')

module.triple = llvm.get_process_triple()
target = llvm.Target.from_triple(module.triple)
target_machine = target.create_target_machine()
module.data_layout = target_machine.target_data

Zero = ir.Constant(ir.IntType(32), 0)

# Declara a função main.
main = ir.Function(module, ir.FunctionType(ir.IntType(32), ()), name='main')

# Declara blocos de entrada e saída da função.
entryBlock = main.append_basic_block('entry')
exitBasicBlock = main.append_basic_block('exit')

builder = ir.IRBuilder(entryBlock)

returnVal = builder.alloca(ir.IntType(32), name='retorno')
returnVal.align = 4

a = builder.alloca(ir.IntType(32), name='a')
a.align = 4
b = builder.alloca(ir.IntType(32), name='b')
b.align = 4
c = builder.alloca(ir.IntType(32), name='c')
c.align = 4
d = builder.alloca(ir.IntType(32), name='d')
d.align = 4

builder.store(ir.Constant(ir.IntType(32), 0), returnVal)
builder.store(ir.Constant(ir.IntType(32), 5), a)
builder.store(ir.Constant(ir.IntType(32), 10), b)
builder.store(ir.Constant(ir.IntType(32), 20), c)
builder.store(Zero, d)

# Declara blocos do if mais externo.
if1_begin = main.append_basic_block('if1_begin')
if1_then = main.append_basic_block('if1_then')
if1_else = main.append_basic_block('if1_else')
if1_end = main.append_basic_block('if1_end')


builder.branch(if1_begin)

# Início do if mais externo: if (a <= b)
builder.position_at_end(if1_begin)

a_cmp = builder.load(a, 'a_cmp', align=4)
b_cmp = builder.load(b, 'b_cmp', align=4)
cond1 = builder.icmp_signed('<=', a_cmp, b_cmp, name='if1_test')
builder.cbranch(cond1, if1_then, if1_else)

# if1 then
builder.position_at_end(if1_then)

# Declara blocos do if2.
if2_begin = main.append_basic_block('if2_begin')
if2_then = main.append_basic_block('if2_then')
if2_else = main.append_basic_block('if2_else')
if2_end = main.append_basic_block('if2_end')

builder.branch(if2_begin)

# Início do if2: if (b <= c).
builder.position_at_end(if2_begin)

b_cmp = builder.load(b, 'b_cmp', align=4)
c_cmp = builder.load(c, 'c_cmp', align=4)
cond1 = builder.icmp_signed('<=', b_cmp, c_cmp, name='if2_test')

builder.cbranch(cond1, if2_then, if2_else)

builder.position_at_end(if2_then)
builder.store(ir.Constant(ir.IntType(32), 1), d)

builder.branch(if2_end)

builder.position_at_end(if2_else)

builder.store(ir.Constant(ir.IntType(32), 2), d)

builder.branch(if2_end)

builder.position_at_end(if2_end)

# Salta para fim do if1.
builder.branch(if1_end)

# if1_else.
builder.position_at_end(if1_else)

if3_begin = main.append_basic_block('if3_begin')
if3_then = main.append_basic_block('if3_then')
if3_else = main.append_basic_block('if3_else')
if3_end = main.append_basic_block('if3_end')

builder.branch(if3_begin)

# if (b <= c)
builder.position_at_end(if3_begin)

b_cmp = builder.load(b, 'b_cmp', align=4)
c_cmp = builder.load(c, 'c_cmp', align=4)
cond1 = builder.icmp_signed('<=', b_cmp, c_cmp, name='if3_test')
builder.cbranch(cond1, if3_then, if3_else)

builder.position_at_end(if3_then)

builder.store(ir.Constant(ir.IntType(32), 3), d)

builder.branch(if3_end)

builder.position_at_end(if3_else)

builder.store(ir.Constant(ir.IntType(32), 4), d)

builder.branch(if3_end)

builder.position_at_end(if3_end)

builder.branch(if1_end)

# if1_end.
builder.position_at_end(if1_end)

# Salta para o bloco de saída.
builder.branch(exitBasicBlock)

builder.position_at_end(exitBasicBlock)

builder.ret(ir.Constant(ir.IntType(32), 0))

with open('if-aninhado.ll', 'w') as arquivo:
    arquivo.write(str(module))
print(module)

# Shutdown.
# Finaliza a execução do LLVM.
llvm.shutdown()
