/***************************************
 Copyright 2015, by Greg Lobser as an
 unpublished work. All rights reserved.
 ***************************************/

#ifndef ClassList
#define ClassList
#include "amtypes.h"

extern void ClassListInit();
extern char WriteNext();
extern void clearlist();
extern void pushlist();

extern DictP    dictoary;
extern MessageP dooary;

struct list {
       MessageP  c;
       ppointer *d;
       ListP     n; } ;

#endif
