LLVM_CONFIG?=llvm-config
CXX=clang++
CC=clang
LDFLAGS=`$(LLVM_CONFIG) --ldflags` `$(LLVM_CONFIG) --libs` `$(LLVM_CONFIG) --system-libs`
CFLAGS=`$(LLVM_CONFIG) --cflags`

all: main.exe

main.exe: main.o
	$(CXX) main.o $(LDFLAGS) -o main.exe

main.o: main.c
	$(CC) $(CFLAGS) -c main.c

clean:
	rm -f main.exe main.o *.ll
