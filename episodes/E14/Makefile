CC = gcc
CFLAGS = -O2 -Wall
OBJDUMP = objdump -d -M intel --no-show-raw-insn

all: run

# E13 answers: volatile, _Atomic and const in the -O2 machine code
answers-asm: answers.c
	$(CC) $(CFLAGS) -c answers.c && $(OBJDUMP) answers.o

# Two object files, one program
counter.o: counter.c
	$(CC) $(CFLAGS) -c counter.c
main.o: main.c
	$(CC) $(CFLAGS) -c main.c
prog: counter.o main.o
	$(CC) counter.o main.o -o prog

run: prog
	file counter.o main.o
	./prog

header: counter.o
	readelf -h counter.o

sections: counter.o
	readelf -S -W counter.o

nm: counter.o main.o
	nm counter.o
	nm main.o

reloc: main.o
	objdump -dr -M intel --no-show-raw-insn main.o

link: prog
	nm prog | grep -E ' (bump|calls|count|greeting|main|total|printf@.*)$$'
	$(OBJDUMP) --disassemble=main prog | grep call

# The two classic link errors
undef: main.o
	-$(CC) main.o -o prog_undef

multi: counter.o main.o
	$(CC) $(CFLAGS) -c dup.c
	-$(CC) counter.o main.o dup.o -o prog_multi

clean:
	rm -f *.o prog prog_undef prog_multi

.PHONY: all run answers-asm header sections nm reloc link undef multi clean
