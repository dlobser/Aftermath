/***************************************
 Copyright 2015, by Greg Lobser as an
 unpublished work. All rights reserved.
 ***************************************/

#ifndef ClassXaryP
#define ClassXaryP

#include "ClassP.h"
#include "ClassXary.h"

/********************************************/
extern int notstopped;
/********************************************/

extern void   getxary();
extern void   putxary();
extern CharP  prnxary();
extern CharP  idxary();
extern void   excxary();
extern DictP  ctxxary();
extern Long   cmpxary();

extern void doderive();
extern void dofor();
extern void doforall();
extern void doif();
extern void doifelse();
extern void dointg_romberg();
extern void dorepeat();
extern void dountil();
extern void dowhile();
extern void dozero_root();

#endif
