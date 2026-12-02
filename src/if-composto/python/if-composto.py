#!/usr/bin/env python
# -*- coding: utf-8 -*

import llvmlite
from llvmlite import ir
from llvmlite import binding as llvm

'''
Este módulo contém uma função main e criação de um array unidimensional como variável global e outro como local.
Será gerado um código em LLVM como este em C:

int main(){

	int a = 1;
	int b = 2;
	int c = 0;

	if(a < b) {
		c = 5; 
	}
	else {
		c = 6;
	}

	if(a < 1024){
		c = 10;
	}
	else {
		c = 20;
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
module = ir.Module('if-composto.bc')

module.triple = llvm.get_process_triple()
target = llvm.Target.from_triple(module.triple)
target_machine = target.create_target_machine()
module.data_layout = target_machine.target_data

# Cria um valor zero para colocar no retorno.
Zero = ir.Constant(ir.IntType(32), 0)

# Declara o tipo do retorno da função main.
mainFnReturnType = ir.IntType(32)
# Cria a função main.
t_func_main = ir.FunctionType(mainFnReturnType, ())

# Declara a função main.
main = ir.Function(module, t_func_main, name='main')

# Declara o bloco de entrada.
entryBlock = main.append_basic_block('entry')
exitBasicBlock = main.append_basic_block('exit')

# Adiciona o bloco de entrada.
builder = ir.IRBuilder(entryBlock)

# Cria o valor de retorno e inicializa com zero.
returnVal = builder.alloca(ir.IntType(32), name='retorno')
builder.store(Zero, returnVal)

#	int a = 1;
a = builder.alloca(ir.IntType(32), name='a')
a.align = 4
#	int b = 2;
b = builder.alloca(ir.IntType(32), name='b')
b.align = 4
#	int c = 0;
c = builder.alloca(ir.IntType(32), name='c')
c.align = 4

# Inicializa as variáveis.
builder.store(ir.Constant(ir.IntType(32), 1), a)
builder.store(ir.Constant(ir.IntType(32), 2), b)
builder.store(ir.Constant(ir.IntType(32), 0), c)

# Declara os blocos básicos para o primeiro if.
#	if(a < b) {
#		c = 5; 
#	}
#	else {
#		c = 6;
#	}
ifbegin_1 = main.append_basic_block('ifbegin_1')
iftrue_1 = main.append_basic_block('iftrue_1')
iffalse_1 = main.append_basic_block('iffalse_1')
ifend_1 = main.append_basic_block('ifend_1')

builder.branch(ifbegin_1)

# Carrega as variáveis a e b para comparação.
# IRBuilder.load(ptr, name='', align=None)
builder.position_at_end(ifbegin_1)
a_cmp = builder.load(a, 'a_cmp', align=4)
b_cmp = builder.load(b, 'b_cmp', align=4)


#  IRBuilder.icmp_signed(cmpop, lhs, rhs, name='')
If_1 = builder.icmp_signed('<', a_cmp, b_cmp, name='if_test_1')
builder.cbranch(If_1, iftrue_1, iffalse_1)

builder.position_at_end(iftrue_1)
builder.store(ir.Constant(ir.IntType(32), 5), c)
builder.branch(ifend_1)

builder.position_at_end(iffalse_1)
builder.store(ir.Constant(ir.IntType(32), 6), c)
builder.branch(ifend_1)

builder.position_at_end(ifend_1)

# Declara os blocos básicos para o if.
#	if(a < 1024){
#		c = 10;
#	}
#	else {
#		c = 20;
#	}
	
#	return 0;
ifbegin_2 = main.append_basic_block('ifbegin_2')
iftrue_2 = main.append_basic_block('iftrue_2')
iffalse_2 = main.append_basic_block('iffalse_2')
ifend_2 = main.append_basic_block('ifend_2')

builder.branch(ifbegin_2)

builder.position_at_end(ifbegin_2)
a_cmp_2 = builder.load(a, 'a_cmp_2', align=4)
If_2 = builder.icmp_signed('<', a_cmp_2, ir.Constant(ir.IntType(32), 1024), name='if_test_1')
builder.cbranch(If_2, iftrue_2, iffalse_2)

builder.position_at_end(iftrue_2)
builder.store(ir.Constant(ir.IntType(32), 10), c)
builder.branch(ifend_2)

builder.position_at_end(iffalse_2)
builder.store(ir.Constant(ir.IntType(32), 20), c)
builder.branch(ifend_2)

builder.position_at_end(ifend_2)

# Cria um salto para o bloco de saída.
builder.branch(exitBasicBlock);

# Adiciona o bloco de saída.
builder = ir.IRBuilder(exitBasicBlock)
  
# Cria o return.
builder.ret(builder.load(returnVal, ""))

arquivo = open('if-composto.ll', 'w')
arquivo.write(str(module))
arquivo.close()
print(module)

# Shutdown.
# Finaliza a execução do LLVM.
llvm.shutdown()
