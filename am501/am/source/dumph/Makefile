#

CC = gcc
CFLAGS = -O4

dumph:		dumph.o
		$(CC) $(CFLAGS) dumph.o -o dumph

dumph.o:	dumph.c
		$(CC) $(CFLAGS) -c dumph.c

# ----- Install -----

install:	
	cp dumph /usr/local/bin; rm dumph

# ----- Clean -----

clean:	
	rm *.o

