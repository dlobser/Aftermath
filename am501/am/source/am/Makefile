#

 PROGS  = am
 CC     = gcc
 LINK   = gcc
 CFLAGS = -O

# CFLAGS = -O -I/usr/include/malloc

########## Files ##########

OBJECTFILESae =           \
am.o                     \
ClassRoot.o              \
ClassBoolean.o           \
ClassClass.o             \
ClassExname.o            \
ClassFileio.o            \
ClassInt.o               \
ClassList.o              \
ClassMark.o              \
ClassOMatrix.o           \
ClassMatrix.o            \
ClassName.o              \
ClassObj.o               \
ClassReal.o              \
ClassSignal.o            \
ClassString.o            \
ClassTable.o             \
ClassUser.o              \
ClassVector.o            \
ClassVector2.o           \
ClassXary.o              \
abheader.o               \
amplots.o                \
btable2.o                \
dict2.o                  \
document.o               \
eispack.o                \
errormsg.o               \
filter.o                 \
fitxy.o	                 \
global.o                 \
interp.o                 \
lex.o                    \
mfile.o                  \
mfile_list.o             \
must.o                   \
sspline.o                \
stack.o                  \
ts.o                     \
wav.o                    \
wavelet.o

OBJECTFILESa =           \
init.o

########## Programs ##########

all:               $(PROGS)

new:            
		echo $(USER)
		make am_mac

am_mac:		   $(OBJECTFILESae) $(OBJECTFILESa)
	           $(LINK) -o am $(OBJECTFILESae) $(OBJECTFILESa) -lm

clean:             
	           rm *.o

install:           
	           cp am /usr/local/bin; rm am

########## Build Object Files ##########

am.o:              am.c
	           $(CC) -c am.c $(CFLAGS)

ClassRoot.o:       ClassRoot.c
	           $(CC) -c ClassRoot.c $(CFLAGS)

ClassBoolean.o:    ClassBoolean.c
	           $(CC) -c ClassBoolean.c $(CFLAGS)

ClassClass.o:      ClassClass.c
	           $(CC) -c ClassClass.c $(CFLAGS)

ClassExname.o:     ClassExname.c
	           $(CC) -c ClassExname.c $(CFLAGS)

ClassFileio.o:     ClassFileio.c
	           $(CC) -c ClassFileio.c $(CFLAGS)

ClassInt.o:        ClassInt.c
	           $(CC) -c ClassInt.c $(CFLAGS)

ClassList.o:       ClassList.c
	           $(CC) -c ClassList.c $(CFLAGS)

ClassMark.o:       ClassMark.c
	           $(CC) -c ClassMark.c $(CFLAGS)

ClassOMatrix.o:    ClassOMatrix.c
	           $(CC) -c ClassOMatrix.c $(CFLAGS)

ClassMatrix.o:     ClassMatrix.c
	           $(CC) -c ClassMatrix.c $(CFLAGS)

ClassName.o:       ClassName.c
	           $(CC) -c ClassName.c $(CFLAGS)

ClassObj.o:        ClassObj.c
	           $(CC) -c ClassObj.c $(CFLAGS)

ClassReal.o:       ClassReal.c
	           $(CC) -c ClassReal.c $(CFLAGS)

ClassSignal.o:     ClassSignal.c
	           $(CC) -c ClassSignal.c $(CFLAGS)

ClassString.o:     ClassString.c
	           $(CC) -c ClassString.c $(CFLAGS)

ClassTable.o:      ClassTable.c
	           $(CC) -c ClassTable.c $(CFLAGS)

ClassUser.o:       ClassUser.c
	           $(CC) -c ClassUser.c $(CFLAGS)

ClassVector.o:     ClassVector.c
	           $(CC) -c ClassVector.c $(CFLAGS)

ClassVector2.o:    ClassVector2.c
	           $(CC) -c ClassVector2.c $(CFLAGS)

ClassXary.o:       ClassXary.c
	           $(CC) -c ClassXary.c $(CFLAGS)

abheader.o:        abheader.c
	           $(CC) -c abheader.c $(CFLAGS)

amplots.o:         amplots.c
	           $(CC) -c amplots.c $(CFLAGS)

btable2.o:         btable2.c
	           $(CC) -c btable2.c $(CFLAGS)

dict2.o:           dict2.c
	           $(CC) -c dict2.c $(CFLAGS)

document.o:        document.c
	           $(CC) -c document.c $(CFLAGS)

eispack.o:         eispack.c
	           $(CC) -c eispack.c $(CFLAGS)

errormsg.o:        errormsg.c
	           $(CC) -c errormsg.c $(CFLAGS)

filter.o:          filter.c
	           $(CC) -c filter.c $(CFLAGS)

fitxy.o:           fitxy.c   
	           $(CC) -c fitxy.c    $(CFLAGS)

forma.o:           forma.c
	           $(CC) -c forma.c $(CFLAGS)

global.o:          global.c
	           $(CC) -c global.c $(CFLAGS)

init.o:            init.c
	           $(CC) -c init.c $(CFLAGS)

interp.o:          interp.c
	           $(CC) -c interp.c $(CFLAGS)

lex.o:             lex.c
	           $(CC) -c lex.c $(CFLAGS)

mfile.o:           mfile.c
	           $(CC) -c mfile.c $(CFLAGS)

mfile_list.o:      mfile_list.c
	           $(CC) -c mfile_list.c $(CFLAGS)

must.o:            must.c
	           $(CC) -c must.c $(CFLAGS)

pkforma.o:         pkforma.c
	           $(CC) -c pkforma.c $(CFLAGS)

sspline.o:         sspline.c
	           $(CC) -c sspline.c $(CFLAGS)

ts.o:              ts.c
	           $(CC) -c ts.c $(CFLAGS)

wav.o:             wav.c
	           $(CC) -c wav.c $(CFLAGS)

wavelet.o:         wavelet.c
	           $(CC) -c wavelet.c $(CFLAGS)

