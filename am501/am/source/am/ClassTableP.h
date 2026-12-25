/***************************************
 Copyright 2015, by Greg Lobser as an
 unpublished work. All rights reserved.
 ***************************************/

#ifndef ClassTableP
#define ClassTableP

#include "ClassP.h"
#include "ClassTable.h"
#include "ClassSignal.h"
#include "ClassVector.h"


/********************************************/
extern int ccount;

#define mptr(m,ir,ic,nr) (m+((ic)*(nr))+(ir))

/********************************************/

extern void   gettable();
extern void   puttable();
extern CharP  prntable();
extern CharP  idtable();
extern void   exctable();
extern DictP  ctxtable();
extern Long   cmptable();

#endif

