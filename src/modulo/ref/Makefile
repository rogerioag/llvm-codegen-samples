CC = clang

all: main

main: array-2d.c
	$(CC) -emit-llvm -S -c array-2d.c

clean:
	rm -rvf *.ll
