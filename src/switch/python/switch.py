import llvmlite
from llvmlite import ir
from llvmlite import binding as llvm

'''
Este módulo contém um exemplo de instrução switch.
Será gerado um código em LLVM como este em C:

int main() {
  int a = 2;
  int b = 0;
  
  switch(a) {
    case 1:
      b = 10;
      break;
    case 2:
      b = 20;
      break;
    default:
      b = 30;
      break;
  }
  
  return b;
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
module = ir.Module('switch_module.bc')
module.triple = llvm.get_process_triple()
target = llvm.Target.from_triple(module.triple)
target_machine = target.create_target_machine()
module.data_layout = target_machine.target_data

# Declaração da função principal
main_type = ir.FunctionType(ir.IntType(32), [])
main = ir.Function(module, main_type, "main")

# Cria os blocos
entry_block = main.append_basic_block("entry")
case1_block = main.append_basic_block("case1")
case2_block = main.append_basic_block("case2")
default_block = main.append_basic_block("default")
merge_block = main.append_basic_block("merge")

builder = ir.IRBuilder(entry_block)

# Aloca as variáveis
a = builder.alloca(ir.IntType(32), name="a")
a.align = 4
b = builder.alloca(ir.IntType(32), name="b")
b.align = 4

# Inicializa
builder.store(ir.Constant(ir.IntType(32), 2), a)
builder.store(ir.Constant(ir.IntType(32), 0), b)

# Carrega 'a' para avaliar no switch
a_val = builder.load(a, name="a_val")

# Cria a instrução switch apontando para default
switch_inst = builder.switch(a_val, default_block)
switch_inst.add_case(ir.Constant(ir.IntType(32), 1), case1_block)
switch_inst.add_case(ir.Constant(ir.IntType(32), 2), case2_block)

# Case 1
builder.position_at_end(case1_block)
builder.store(ir.Constant(ir.IntType(32), 10), b)
builder.branch(merge_block)

# Case 2
builder.position_at_end(case2_block)
builder.store(ir.Constant(ir.IntType(32), 20), b)
builder.branch(merge_block)

# Default
builder.position_at_end(default_block)
builder.store(ir.Constant(ir.IntType(32), 30), b)
builder.branch(merge_block)

# Merge
builder.position_at_end(merge_block)
b_val = builder.load(b, name="b_val")
builder.ret(b_val)

with open('switch.ll', 'w') as f:
    f.write(str(module))
print(module)

llvm.shutdown()
