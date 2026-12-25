/***************************************
 Copyright 2015, by Greg Lobser as an
 unpublished work. All rights reserved.
 ***************************************/

#ifndef ClassIntP
#define ClassIntP

#include "ClassP.h"
#include "ClassInt.h"

/********************************************/
extern spointer        spr();
/********************************************/

extern void   getint(LongP d);
extern void   putint(LongP *d);
extern CharP  prnint();
extern CharP  idint();
extern void   excint(MessageP c, ppointer *d);
extern DictP  ctxint();
extern Long    cmpint();

extern void addi();
extern void ceiling2();
extern void centerfreq();
extern void combinations();
extern void csgnl();
extern void decbin();
extern void dechex();
extern void divi();
extern void doandbyte();
extern void dogmtime();
extern void doefind();
extern void doflag();
extern void dogray();
extern void doinvgray();
extern void domod();
extern void donegint();
extern void donotbyte();
extern void doorbyte();
extern void dopause();
extern void dopausemicro();
extern void doshiftbyte();
extern void doswab2();
extern void doswab4();
extern void doxorbyte();
extern void factorial();
extern void fix();
extern void floor2();
extern void intabs();
extern void intascii();
extern void intmax();
extern void intmin();
extern void lowerfreq();
extern void muli();
extern void nreverse();
extern void orderstatistics();
extern void permutations();
extern void pick();
extern void Pow2();
extern void roll();
extern void sci();
extern void stringjustify();
extern void stringstrjustify();
extern void stringtab();
extern void subi();
extern void upperfreq();
extern void vctorlogscale();

#endif
