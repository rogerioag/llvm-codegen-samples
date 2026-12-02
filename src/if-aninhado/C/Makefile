CC = clang
CXX = clang++
LLVMCFG = llvm-config
OPT = opt
CFLAGS = -Wall `$(LLVMCFG) --cflags`
LDFLAGS = -Wall `$(LLVMCFG) --cflags --ldflags --libs core bitwriter`


all: main

main: clean main.o
	$(CXX) main.o -o main.exe $(LDFLAGS)
	./main.exe > if-aninhado.ll
	$(OPT) -passes=dot-cfg -disable-output if-aninhado.ll
	dot -Tpng .main.dot -o if-aninhado_cfg.png

main.o: main.c
	$(CC) -c main.c -o main.o $(CFLAGS)

out.ll: main.exe
	./main.exe >out.ll 2>&1

out-phi.ll: out.ll
	$(OPT) -S -mem2reg <out.ll >out-phi.ll

out-cfg.ll: out.ll
	$(OPT) -S -simplifycfg <out.ll >out-cfg.ll

out-o1.ll: out.ll
	$(OPT) -S -O1 <out.ll >out-o1.ll

clean:
	rm -rvf main.o main.exe out*.ll *.bc

clean-proj: clean
	rm -rvf *.ll *.png .*.dot
