CC = clang
CXX = clang++
LLVMCFG = llvm-config
OPT = opt
CFLAGS = -Wall `$(LLVMCFG) --cflags`
LDFLAGS = -Wall `$(LLVMCFG) --libs --system-libs` `$(LLVMCFG) --ldflags`

all: atribuicao.exe

atribuicao.exe: atribuicao.o
	$(CXX) atribuicao.o -o atribuicao.exe $(LDFLAGS)
	./atribuicao.exe 2> atribuicao.ll
	$(OPT) -passes=dot-cfg -disable-output atribuicao.ll
	dot -Tpng .main.dot -o atribuicao_cfg.png

atribuicao.o: atribuicao.c
	$(CC) -c atribuicao.c -o atribuicao.o $(CFLAGS)

out.ll: atribuicao.exe
	./atribuicao.exe >out.ll 2>&1

out-phi.ll: out.ll
	$(OPT) -S -mem2reg <out.ll >out-phi.ll

out-cfg.ll: out.ll
	$(OPT) -S -simplifycfg <out.ll >out-cfg.ll

out-o1.ll: out.ll
	$(OPT) -S -O1 <out.ll >out-o1.ll

clean:
	rm -rvf *.o *.exe out*.ll *.bc *.ll *.png .*.dot

