CC = clang
CXX = clang++
LLVMCFG = llvm-config
OPT = opt
CFLAGS = -Wall `$(LLVMCFG) --cflags`
LDFLAGS = -Wall `$(LLVMCFG) --cflags --ldflags --libs core bitwriter`


all: modulo.exe

modulo.exe: modulo.o
	$(CXX) modulo.o -o modulo.exe $(LDFLAGS)
	./modulo.exe 2> modulo.ll
	$(OPT) -passes=dot-cfg -disable-output modulo.ll
	dot -Tpng .main.dot -o modulo_cfg.png

modulo.o: modulo.c
	$(CC) -c modulo.c -o modulo.o $(CFLAGS)

out.ll: modulo.exe
	./modulo.exe >out.ll 2>&1

out-phi.ll: out.ll
	$(OPT) -S -mem2reg <out.ll >out-phi.ll

out-cfg.ll: out.ll
	$(OPT) -S -simplifycfg <out.ll >out-cfg.ll

out-o1.ll: out.ll
	$(OPT) -S -O1 <out.ll >out-o1.ll

clean:
	rm -rvf *.o *.exe out*.ll *.bc *.ll *.png .*.dot


