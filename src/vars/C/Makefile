CC = clang
CXX = clang++
LLVMCFG = llvm-config
OPT = opt
CFLAGS = -Wall `$(LLVMCFG) --cflags`
LDFLAGS = -Wall `$(LLVMCFG) --libs --system-libs` `$(LLVMCFG) --ldflags`

all: vars.exe


vars.exe: vars.o
	$(CXX) vars.o -o vars.exe $(LDFLAGS)
	./vars.exe 2> vars.ll
	$(OPT) -passes=dot-cfg -disable-output vars.ll
	dot -Tpng .main.dot -o vars_cfg.png

vars.o: vars.c
	$(CC) -c vars.c -o vars.o $(CFLAGS)


out.ll: vars.exe
	./vars.exe >out.ll 2>&1


out-phi.ll: out.ll
	$(OPT) -S -mem2reg <out.ll >out-phi.ll

out-cfg.ll: out.ll
	$(OPT) -S -simplifycfg <out.ll >out-cfg.ll

out-o1.ll: out.ll
	$(OPT) -S -O1 <out.ll >out-o1.ll


clean:
	rm -rvf vars.o vars.exe out*.ll *.bc

clean-proj: clean
	rm -rvf *.ll *.png .*.dot
