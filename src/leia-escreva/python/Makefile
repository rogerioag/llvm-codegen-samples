PY = python
CC = clang
OPT = opt

all: lls pngs exe

lls: meu_modulo.ll io.ll

meu_modulo.ll: main.py
	$(PY) main.py

io.ll: io.c
	$(CC) -fno-discard-value-names -emit-llvm -S -c io.c

pngs: meu_modulo.ll
	$(OPT) -passes=dot-cfg -disable-output meu_modulo.ll
	dot -Tpng .main.dot -o meu_modulo.ll.png

exe: meu_modulo.ll io.ll
	llvm-link meu_modulo.ll io.ll -o meu_modulo.bc
	$(CC) meu_modulo.bc -o meu_modulo.exe

clean:
	rm -f *.ll *.bc *.o *.png .*.dot *.exe
