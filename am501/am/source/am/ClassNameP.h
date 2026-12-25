/***************************************
 Copyright 2015, by Greg Lobser as an
 unpublished work. All rights reserved.
 ***************************************/

#ifndef ClassNameP
#define ClassNameP

#include "ClassP.h"
#include "ClassName.h"

/********************************************/
extern Long   cxsp;
extern int    visibility;
extern DictP *cxstk;
/********************************************/

extern void   getname();
extern void   putname();
extern CharP  prnname();
extern CharP  idname();
extern void   excname();
extern DictP  ctxname();
extern Long   cmpname();

extern void defined();
extern void Doarrowright();
extern void doarrowright();
extern void doarrowleft();
extern void doarrowup();
extern void docolon();
extern void dohash();
extern void doquestion();


#endif
