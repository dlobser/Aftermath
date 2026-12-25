/***************************************
 Copyright 2015, by Greg Lobser as an
 unpublished work. All rights reserved.
 ***************************************/

#ifndef ClassVector
#define ClassVector
#include "amtypes.h"
#include "global.h"

extern void ClassVectorInit();
extern void hpsort();
extern Long getvi1i2();
extern void vctorgetmp();

extern DictP    dictvector;
extern MessageP dovector;

struct vector{
   Long    mp;       Long    mp_r;
   Long    np;       Long    np_r;
   DoubleP x;        DoubleP x_r;
   DoubleP y;        DoubleP y_r;
   char   tag[KSTR];
   int     id;
};


#endif
