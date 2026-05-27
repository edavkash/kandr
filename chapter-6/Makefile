CC = cc
CFLAGS = -ggdb -I. -Wall -Wextra #-fsanitize=memory -fno-omit-frame-pointer

all: keyword.o  keytab.o hashtab.o tnode.o word.o buffer.o

tnode:
	$(CC) $(CFLAGS) tnode.o word.o buffer.o -o a.out

hashtab:  
	$(CC) $(CFLAGS) hashtab.o word.o buffer.o -o a.out

keytab:	   
	$(CC) $(CFLAGS) keytab.o word.o buffer.o -o keytab.out

keyword:	   
	$(CC) $(CFLAGS) keyword.o word.o buffer.o -o keyword.out

clean:
	rm -f *.o *.out
