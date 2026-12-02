CC = clang
OPT = opt

all: lls pngs exe

lls: main-c.ll io.ll

main-c.ll: main-c.c
	$(CC) -fno-discard-value-names -emit-llvm -S -c $^

io.ll: io.c
	$(CC) -fno-discard-value-names -emit-llvm -S -c $^

pngs: main-c.ll
	$(OPT) -passes=dot-cfg -disable-output main-c.ll
	dot -Tpng .main.dot -o main-c.ll.png

exe: main-c.ll io.ll
	llvm-link -S main-c.ll io.ll -o main-c-linked.ll
	$(CC) main-c-linked.ll -o main-c.exe

clean:
	rm -f *.ll *.png .*.dot *.exe
