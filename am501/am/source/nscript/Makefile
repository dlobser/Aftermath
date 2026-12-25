#

CC = gcc
CFLAGS = -O4

nscript:	script.o prolog.o
		$(CC) $(CFLAGS) script.o prolog.o -o nscript

script.o:	script.c
		$(CC) $(CFLAGS) -c script.c

prolog.o:	prolog.c
		$(CC) $(CFLAGS) -c prolog.c

prolog.c:	script.pro buildpro
		cat script.pro | ./buildpro > prolog.c

buildpro:	buildpro.c
		$(CC) -o buildpro buildpro.c

# ----- Install -----

install:	
	cp nscript /usr/local/bin
	rm nscript

# ----- Clean -----

clean:	
	rm *.o

