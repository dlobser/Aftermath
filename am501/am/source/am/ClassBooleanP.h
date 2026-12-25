/***************************************
 Copyright 2015, by Greg Lobser as an
 unpublished work. All rights reserved.
 ***************************************/

#ifndef ClassBooleanP
#define ClassBooleanP

#include "ClassP.h"
#include "ClassBoolean.h"

/********************************************/
/********************************************/

extern void   getboolean();
extern void   putboolean();
extern CharP  prnboolean();
extern CharP  idboolean();
extern void   excboolean();
extern struct dict *ctxboolean();
extern Long    cmpboolean();

extern void doand();
extern void donot();
extern void door();
extern void doxor();

#endif
