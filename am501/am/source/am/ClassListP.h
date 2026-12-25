/***************************************
 Copyright 2015, by Greg Lobser as an
 unpublished work. All rights reserved.
 ***************************************/

#ifndef ClassListP
#define ClassListP

#include "ClassP.h"
#include "ClassList.h"
#include "ClassSignal.h"
#include "ClassVector.h"


/********************************************/
extern int ccount;

#define mptr(m,ir,ic,nr) (m+((ic)*(nr))+(ir))

/********************************************/

extern void   getoary();
extern void   putoary();
extern CharP  prnoary();
extern CharP  idoary();
extern void   excoary();
extern DictP  ctxoary();
extern Long   cmpoary();

extern void mtrxlistmul();
extern void addlist();
extern void docase();
extern void cnvxary();
extern void copyml();
extern void copycml();
extern void copymlc();
extern void dofind();
extern void dofindindex();
extern void doswitch();
extern void fpoplist();
extern void fpushlist();
extern void listintersect();
extern void listsubtract();
extern void doget();
extern void doindex();
extern void oasize();
extern void poplist();
extern void removelist();
extern void replacelist();
extern void listreverse();
extern void listsort();
extern void listwrite();
extern void listwtape();
extern void listunion();

#endif

