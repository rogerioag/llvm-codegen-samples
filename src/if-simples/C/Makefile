CC = clang
CXX = clang++
LLVMCFG = llvm-config
OPT = opt
CFLAGS = -Wall `$(LLVMCFG) --cflags`
LDFLAGS = -Wall `$(LLVMCFG) --cflags --ldflags --libs core bitwriter`


all: if-simples.exe

if-simples.exe: if-simples.o
	$(CXX) if-simples.o -o if-simples.exe $(LDFLAGS)
	./if-simples.exe 2> if-simples.ll
	$(OPT) -passes=dot-cfg -disable-output if-simples.ll
	dot -Tpng .main.dot -o if-simples_cfg.png

if-simples.o: if-simples.c
	$(CC) -c if-simples.c -o if-simples.o $(CFLAGS)

out.ll: if-simples.exe
	./if-simples.exe >out.ll 2>&1

out-phi.ll: out.ll
	$(OPT) -S -mem2reg <out.ll >out-phi.ll

out-cfg.ll: out.ll
	$(OPT) -S -simplifycfg <out.ll >out-cfg.ll

out-o1.ll: out.ll
	$(OPT) -S -O1 <out.ll >out-o1.ll

clean:
	rm -rvf *.o *.exe out*.ll *.bc *.ll *.png .*.dot
