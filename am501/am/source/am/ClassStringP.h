/***************************************
 Copyright 2015, by Greg Lobser as an
 unpublished work. All rights reserved.
 ***************************************/

#ifndef ClassStringP
#define ClassStringP

#include "ClassP.h"
#include "ClassString.h"

#define outcheck  \
   if (txtout==NULL){ printa("Error:  Output file has not been opened.\n"); \
                      dostop(); }

#define incheck  \
   if (txtin==NULL){ printa("Error:  Input file has not been opened.\n"); \
                     dostop(); }

extern char            datfilname[];
/********************************************/
extern Long            ioerror;
/********************************************/

extern void   getstr();
extern void   putstr();
extern CharP  prnstr();
extern CharP  idstr();
extern void   excstr();
extern DictP  ctxstr();
extern Long   cmpstr();

extern void strascii();
extern void bindec();
extern void copyedits();
extern void doload();
extern void doreload();
extern void dologfile();
extern void dosystem();
extern void environment();
extern void expandampath();
extern void fileexist();
extern void ifforma();
extern void hexdec();
extern void hms();
extern void incheckstr();
extern void interpretstr();
extern void intxtfile();
extern void mtrxefind();
extern void mtrxelist();
extern void mtrxenmatrices();
extern void outtxtfile();
extern void doprintf();
extern void stringappend();
extern void stringcut();
extern void stringindex();
extern void stringfind();
extern void stringfindi();
extern void stringfindeach();
extern void stringlen();
extern void stringlower();
extern void stringifnumber();
extern void stringmessage();
extern void stringrecentf();
extern void stringrecentd();
extern void stringrecentfm();
extern void stringrecentfc();
extern void stringrecentdm();
extern void stringrecentdc();
extern void stringreplace();
extern void stringreplacenp();
extern void stringtoken();
extern void stringupper();
extern void stringview();
extern void stringstrip();
extern void stringstripall();
extern void stringstripl();
extern void stringstripr();
extern void writestr();
extern void writetxt();

#endif
