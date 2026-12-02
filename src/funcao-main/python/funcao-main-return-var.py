#!/usr/bin/env python
# -*- coding: utf-8 -*

import llvmlite
from llvmlite import ir
from llvmlite import binding as llvm

'''
Este módulo contém uma função main e criação de um array unidimensional como variável global e outro como local.
Será gerado um código em LLVM como este em C:


int main() {
  int retorno = 0;
  return retorno;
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
module = ir.Module('funcao-main-return-var.bc')

module.triple = llvm.get_process_triple()
target = llvm.Target.from_triple(module.triple)
target_machine = target.create_target_machine()
module.data_layout = target_machine.target_data

# É possível criar algumas variaveis de apoio 
inteiro = ir.IntType(32) #nesse caso inteiro recebe um i32
functy = ir.FunctionType(inteiro, ()) # nessa linha é declrado o tipo de retorno e os argumentos da função FunctionType(type, (list of type))

# Declarar a função main
main = ir.Function(module, functy, name='main')

# Declara o bloco de entrada
entryBlock = main.append_basic_block('entry')
endBasicBlock = main.append_basic_block('exit')

#Adiciona o bloco de entrada
builder = ir.IRBuilder(entryBlock)

# Declarando e alocando a variavel 'retorno' com o tipo inteiro
retorno = builder.alloca(ir.IntType(32), name='retorno')

# Define o alinhamento
retorno.align = 4

# define uma constande 0 do tipo i32
Zero32 = ir.Constant(ir.IntType(32), 0) 

#armazena o 0 na váriavel retorno
builder.store(Zero32, retorno)

# Cria um salto para o bloco de saída
builder.branch(endBasicBlock)

# Adiciona o bloco de saida
builder.position_at_end(endBasicBlock)

# Cria o return
returnVal_temp = builder.load(retorno, name='ret_temp', align=4)
builder.ret(returnVal_temp)

arquivo = open('funcao-main-return-var.ll', 'w')
arquivo.write(str(module))
arquivo.close()
print(module)

# Shutdown.
# Finaliza a execução do LLVM.
llvm.shutdown()
