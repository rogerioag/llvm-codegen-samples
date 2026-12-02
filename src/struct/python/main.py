import llvmlite
from llvmlite import ir
from llvmlite import binding as llvm

'''
Este módulo contém um exemplo de criação e manipulação de uma struct (registro).
Será gerado um código em LLVM como este em C:

struct Ponto {
  int x;
  int y;
};

int main() {
  struct Ponto p;
  p.x = 10;
  p.y = 20;
  
  return p.x + p.y;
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
module = ir.Module('struct.bc')
module.triple = llvm.get_process_triple()
target = llvm.Target.from_triple(module.triple)
target_machine = target.create_target_machine()
module.data_layout = target_machine.target_data

# Definição do tipo struct
struct_type = ir.LiteralStructType([ir.IntType(32), ir.IntType(32)])

# Declaração da função principal
main_type = ir.FunctionType(ir.IntType(32), [])
main = ir.Function(module, main_type, "main")

# Cria o bloco de entrada
entry_block = main.append_basic_block("entry")
builder = ir.IRBuilder(entry_block)

# struct Ponto p;
p_var = builder.alloca(struct_type, name="p")
p_var.align = 4

# Constantes de índice para o GEP
zero_idx = ir.Constant(ir.IntType(32), 0)
idx_x = ir.Constant(ir.IntType(32), 0)
idx_y = ir.Constant(ir.IntType(32), 1)

# p.x = 10;
px_ptr = builder.gep(p_var, [zero_idx, idx_x], name="px_ptr")
builder.store(ir.Constant(ir.IntType(32), 10), px_ptr)

# p.y = 20;
py_ptr = builder.gep(p_var, [zero_idx, idx_y], name="py_ptr")
builder.store(ir.Constant(ir.IntType(32), 20), py_ptr)

# return p.x + p.y;
px_val = builder.load(px_ptr, name="px_val")
py_val = builder.load(py_ptr, name="py_val")

sum_val = builder.add(px_val, py_val, name="sum")

builder.ret(sum_val)

with open('main.ll', 'w') as f:
    f.write(str(module))
print(module)

llvm.shutdown()
