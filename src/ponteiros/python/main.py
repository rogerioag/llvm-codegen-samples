import llvmlite
from llvmlite import ir
from llvmlite import binding as llvm

'''
Este módulo contém um exemplo de manipulação de ponteiros.
Será gerado um código em LLVM como este em C:

int main() {
  int a = 10;
  int *p = &a;
  *p = 20;
  
  return a;
}
'''

# Inicialização do LLVM
version = [int(p) for p in llvmlite.__version__.split('.')[:2]]
if version < [0, 45]:
    llvm.initialize()

llvm.initialize_all_targets()
llvm.initialize_native_target()
llvm.initialize_native_asmprinter()

# Cria o módulo
module = ir.Module('ponteiros_module.bc')
module.triple = llvm.get_process_triple()
target = llvm.Target.from_triple(module.triple)
target_machine = target.create_target_machine()
module.data_layout = target_machine.target_data

# Declaração da função principal
main_type = ir.FunctionType(ir.IntType(32), [])
main = ir.Function(module, main_type, "main")

# Cria o bloco de entrada
entry_block = main.append_basic_block("entry")
builder = ir.IRBuilder(entry_block)

# int a;
a_var = builder.alloca(ir.IntType(32), name="a")
a_var.align = 4

# a = 10;
builder.store(ir.Constant(ir.IntType(32), 10), a_var)

# int *p;
# Com o advento dos opaque pointers, um ponteiro é apenas ir.PointerType()
ptr_type = ir.PointerType() # Cria tipo ponteiro (llvm > 15 usa opaque pointers)
p_var = builder.alloca(ptr_type, name="p")
p_var.align = 8

# p = &a; (o próprio a_var é um ponteiro retornado pelo alloca)
# precisamos fazer um bitcast se o LLVM for antigo, mas com opaque pointers não é necessário.
# Vamos assumir llvm_version recente (llvmlite 0.40+ com LLVM 14+)
builder.store(a_var, p_var)

# *p = 20;
# Carrega o endereço que p aponta
p_val = builder.load(p_var, name="p_val")
# Armazena 20 naquele endereço
builder.store(ir.Constant(ir.IntType(32), 20), p_val)

# return a;
a_val = builder.load(a_var, name="a_val")
builder.ret(a_val)

with open('main.ll', 'w') as f:
    f.write(str(module))
print(module)

llvm.shutdown()
