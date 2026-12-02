
PNGS := $(patsubst %.c,%.png,$(wildcard *.c))
LLS := $(patsubst %.c,%.ll,$(wildcard *.c))
EXES := $(patsubst %.c,%.exe,$(wildcard *.c))

CC = clang
OPT=opt

all : lls pngs exes

lls: $(LLS)

pngs: $(PNGS)

exes: $(EXES)

%.png : %.ll
	$(OPT) -passes=dot-cfg -disable-output $^
	dot -Tpng .main.dot -o $^.png

%.ll : %.c
	$(CC) -fno-discard-value-names -emit-llvm -S -c $^

%.exe : %.ll
	$(CC) $^ -o $@

clean:
	rm *.ll
	rm *.png
	rm .*.dot
	rm *.exe
