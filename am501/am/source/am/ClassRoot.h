/***************************************
 Copyright 2015, by Greg Lobser as an
 unpublished work. All rights reserved.
 ***************************************/

#ifndef ClassRoot
#define ClassRoot
#include "amtypes.h"

extern int filesp;

extern void ClassRootInit();

extern struct dict *currentbase;
extern struct dict *dictexec;

extern struct dict *cxpop();
extern void cxpush();
extern void push(struct message *, void*);

extern Long   spi(Long i, Long sp1);
extern int    chk (Long,struct message *,char*, int,char*);
extern Long   stksize();
extern Long   test();
extern Long   AssertItem();
extern Long   AssertStack();
extern void   doreadcheckon();
extern void   doreadcheckoff();
extern double ran1();
extern double ran2();
extern void   fencepush();
extern Long   fencepop();
extern Long   fence();
extern void   fenceclear();
extern void   fenceset();
extern void FileStack(int, char*);
extern Long   cmp();
extern void   K11Log();
extern void   getK11Count();
extern void   cnvs();
extern void   cnvs_internal();
extern void   groupobj();
extern void   groupcomplex(); 
extern void   group(); 
extern void   clearStoring();
extern void   drop();
extern void   MakeObject();
extern void   funcexec();
extern Long   cnvreal(Long s, double *x);
extern int    AMopen(char*fname,char*fname2,int k,FILE **dfil);
extern void   getDate();
extern void   dostop();


#endif
