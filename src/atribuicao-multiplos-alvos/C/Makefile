CC = clang
CXX = clang++
LLVMCFG = llvm-config
OPT = opt
CFLAGS = -Wall `$(LLVMCFG) --cflags`
LDFLAGS = -Wall `$(LLVMCFG) --cflags --ldflags --libs core bitwriter`


all: atribuicao-multiplos-alvos.exe

atribuicao-multiplos-alvos.exe: atribuicao-multiplos-alvos.o
	$(CXX) atribuicao-multiplos-alvos.o -o atribuicao-multiplos-alvos.exe $(LDFLAGS)
	./atribuicao-multiplos-alvos.exe 2> atribuicao-multiplos-alvos.ll
	$(OPT) -passes=dot-cfg -disable-output atribuicao-multiplos-alvos.ll
	dot -Tpng .main.dot -o atribuicao-multiplos-alvos_cfg.png

atribuicao-multiplos-alvos.o: atribuicao-multiplos-alvos.c
	$(CC) -c atribuicao-multiplos-alvos.c -o atribuicao-multiplos-alvos.o $(CFLAGS)

out.ll: atribuicao-multiplos-alvos.exe
	./atribuicao-multiplos-alvos.exe >out.ll 2>&1

out-phi.ll: out.ll
	$(OPT) -S -mem2reg <out.ll >out-phi.ll

out-cfg.ll: out.ll
	$(OPT) -S -simplifycfg <out.ll >out-cfg.ll

out-o1.ll: out.ll
	$(OPT) -S -O1 <out.ll >out-o1.ll

clean:
	rm -rvf *.o *.exe out*.ll *.bc *.ll *.png .*.dot
