CC = clang
CXX = clang++
LLVMCFG = llvm-config
OPT = opt
CFLAGS = -Wall `$(LLVMCFG) --cflags`
LDFLAGS = -Wall `$(LLVMCFG) --libs core --system-libs` `$(LLVMCFG) --ldflags` 

all: array-2d.exe

array-2d.exe: array-2d.o
	$(CXX) array-2d.o -o array-2d.exe $(LDFLAGS)
	./array-2d.exe 2> array-2d.ll
	$(OPT) -passes=dot-cfg -disable-output array-2d.ll
	dot -Tpng .main.dot -o array-2d_cfg.png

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
	rm -rvf *.o *.exe out*.ll *.bc *.ll *.png .*.dot

