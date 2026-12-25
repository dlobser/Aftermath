#

CC = gcc
CFLAGS = -O4

ahead:		ahead.o
		$(CC) $(CFLAGS) ahead.o -o ahead -lm

ahead.o:	ahead.c
		$(CC) $(CFLAGS) -c ahead.c

# ----- Install -----

install:	ahead
	sudo cp ahead /usr/local/bin; rm ahead

# ----- Clean -----

clean:	
	rm *.o

