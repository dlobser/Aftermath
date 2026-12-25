/***************************************
 Copyright 2015, by Greg Lobser as an
 unpublished work. All rights reserved.
 ***************************************/

#ifndef MUST
#define MUST

#include "global.h"

struct MUSTHEADER {
   char     dtype [KSTR];
   char     tag   [KSTR];
   char     t1irig[KSTR];
   double   t1n2lk     ;
   double   t1skew     ;
   double   dt         ;
   double   t1         ;
   double   cal[6]     ;
   Long     np         ;
   int      mask       ;
   int      bshift     ;
   int      type       ;
   int      nb         ;
   int      ncal       ;
   double  *data1      ;
}; typedef struct MUSTHEADER MustHeader;

extern void   mustread();
extern void   getHeaderList();
extern void   swab2(void *k);
extern void   swab4(void *k);
extern void   swab8(void *k);
extern void   mustInit();

#endif
