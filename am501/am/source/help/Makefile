#

CC = gcc
CFLAGS =	-O

CFILES =        \
am.c            \
ClassRoot.c     \
ClassBoolean.c  \
ClassClass.c    \
ClassExname.c   \
ClassFileio.c   \
ClassInt.c      \
ClassList.c     \
ClassMark.c     \
ClassOMatrix.c   \
ClassMatrix.c   \
ClassName.c     \
ClassObj.c      \
ClassReal.c     \
ClassSignal.c   \
ClassString.c   \
ClassTable.c    \
ClassUser.c     \
ClassVector.c   \
ClassVector2.c  \
ClassXary.c     \
abheader.c      \
amplots.c       \
btable2.c       \
dict2.c         \
document.c      \
eispack.c       \
errormsg.c      \
filter.c        \
fitxy.c	        \
global.c        \
init.c          \
interp.c        \
lex.c           \
mfile.c         \
mfile_list.c    \
must.c          \
sspline.c       \
stack.c         \
ts.c            \
wav.c           \
wavelet.c

AM             = am
AMPATHdest     = "../../classes"

# -----------------------------------------------

help:		help.mtp

new:		getinstall gethelp commands.am build_help.am
		./getinstall ../am $(CFILES) > installs.dat
		am commands
		./gethelp ../am $(CFILES) > help.dat
		am build_help

install:
		mv help.mtp $(AMPATHdest)
		rm gethelp
		rm getinstall

clean:
		rm *.o
		rm help.dat 
		rm commands.mtp 
		rm classes.dat 
		rm functions.dat 
		rm commands.dat 
		rm installs.dat

# -----------------------------------------------

help.mtp:	help.dat
		$(AM) build_help

help.dat:
		./gethelp $(CFILES) > help.dat

# -----------------------------------------------

installs.mtp:	installs.dat
		$(AM) commands

installs.dat:	
		cd ../am
		 grep "dcinstall(" *.c > ../help/installs.dat

# -----------------------------------------------

gethelp:	gethelp.o
		$(CC) $(CFLAGS) gethelp.o -o gethelp

gethelp.o:	gethelp.c
		$(CC) $(CFLAGS) -c gethelp.c

# -----------------------------------------------

getinstall:	getinstall.o
		$(CC) $(CFLAGS) getinstall.o -o getinstall

getinstall.o:	getinstall.c
		$(CC) $(CFLAGS) -c getinstall.c
