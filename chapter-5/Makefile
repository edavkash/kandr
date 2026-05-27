CC=cc
# CFLAGS = -ggdb -I. -Wall -Wextra -Wformat=2 -std=c11
CFLAGS = -ggdb -I. 

all: buffer.o decl.o dcl.o

decl:
	$(CC) -o $@.out buffer.o decl.o
dcl:
	$(CC) -o $@.out buffer.o dcl.o

clean:
	rm -f *.o *.out
