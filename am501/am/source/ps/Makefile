#

LD_LIBRARY_PATH = 1

PROGS   =       buildprolog psam epsam
PS    	=	postscript.c
G 	=	global.prolog
P	=	plotting.prolog
T	= 	tables.prolog
V	= 	viewgraphs.prolog
A	=	art.prolog
E	=	eps.prolog
CC      =       gcc

#### Sun-4 Flags

CFLAGS	=	-O

#### SGI Flags

# CFLAGS	=	-O -cckr

# --------------------------------------------------------------------

all:		$(PROGS)

psam:		$(PS) amprolog.o buildprolog
		$(CC) $(CFLAGS) $(PS) amprolog.o -o psam

epsam:		$(PS) amartprolog.o buildprolog
		$(CC) $(CFLAGS) $(PS) amartprolog.o -o epsam

# --------------------------------------------------------------------

prolog.o:	prolog.c art.prolog buildprolog
		$(CC) $(CFLAGS) -c prolog.c

buildprolog:	buildprolog.c
		$(CC) $(CFLAGS) buildprolog.c -o buildprolog

# --------------------------------------------------------------------

amprolog.c:	     $(G) $(P) $(T) $(V)   	    buildprolog
		cat  $(G) $(P) $(T) $(V) 	  | ./buildprolog > amprolog.c

amartprolog.c:	     $(G) $(P) $(T) $(V) $(A) $(E)   buildprolog
		cat  $(G) $(P) $(T) $(V) $(A) $(E) | ./buildprolog > amartprolog.c

art.c:		     $(G) $(T) $(A)      	    buildprolog
		cat  $(G) $(T) $(A)      	  | ./buildprolog > art.c

Art.c:		     $(G) $(A)      		    buildprolog
		cat  $(G) $(A)      		  | ./buildprolog > Art.c

table.c:	     $(G) $(T)           	    ./buildprolog
		cat  $(G) $(T)           	  | ./buildprolog > table.c

# ----- Install -----

install:
	cp psam  /usr/local/bin ; rm psam
	cp epsam /usr/local/bin ; rm epsam
	rm buildprolog

# ----- Clean -----

clean:	
	rm *.o


