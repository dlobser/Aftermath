/***************************************
 Copyright 2015, by Greg Lobser as an
 unpublished work. All rights reserved.
 ***************************************/

#ifndef ClassFileP
#define ClassFileP

#include "ClassP.h"
#include "ClassFileio.h"

/********************************************/
/********************************************/

extern int Listenup[];
extern void processSigalrm(int);
extern void processNop(int);
extern int timeradded;

extern void   getfileio();
extern void   putfileio();
extern CharP  prnfileio();
extern CharP  idfileio();
extern void   excfileio();
extern struct dict *ctxfileio();
extern Long   cmpfileio();

extern FileioP  fileioobject();

extern void appendfile();
extern void concat();
extern void demultiplex();
extern void getendoffile();
extern void getendoflines();
extern void getnext();
extern void gotonextline();
extern void gotostartline();
extern void lookfile();
extern void nbytesfile();
extern void nlinesfile();
extern void ifopenfile();
extern void openafile();
extern void openpfile();
extern void openprfile();
extern void openrfile();
extern void openwfile();
extern void parsechars();
extern void closefile();
extern void readfile();
extern void readfilechars();
extern void readfileI16();
extern void readfileI16s();
extern void readfileI32();
extern void readfileI32s();
extern void readfileNI16();
extern void readfileNI16s();
extern void readfileNI32();
extern void readfileNI32s();
extern void readfileR32();
extern void readfileR32s();
extern void readfileR64();
extern void readfileR64s();
extern void readfileWrd();
extern void seekfile();
extern void tellfile();
extern void tkwait();
extern void treadfile();
extern void twrites();
extern void twritev();
extern void writefilebyte();
extern void writefilechars();
extern void writefileI16();
extern void writefileI32();

#endif
