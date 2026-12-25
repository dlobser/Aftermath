/***************************************
 Copyright 2015, by Greg Lobser as an
 unpublished work. All rights reserved.
 ***************************************/

#ifndef ClassTable
#define ClassTable
#include "amtypes.h"

extern void ClassTableInit();

extern DictP    dictoary;
extern MessageP dooary;

struct table {
       MessageP  c;
       ppointer *d;
       TableP    n; } ;

#endif
