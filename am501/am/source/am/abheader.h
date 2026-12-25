/***************************************
 Copyright 2015, by Greg Lobser as an
 unpublished work. All rights reserved.
 ***************************************/

#ifndef ABHEADERH
#define ABHEADERH
#include "amtypes.h"
#include "global.h"

struct AHEADER {
   char     dtype [KSTR];
   char     tag   [KSTR];
   char     t1irig[KSTR];
   double   t1n2lk     ;
   double   t1skew     ;
   double   dt         ;
   double   t1         ;
   double   cal[6]     ;
   Long      np         ;
   int      mask       ;
   int      bshift     ;
   int      type       ;
   int      nb         ;
   int      ncal       ;
   double  *data1      ;
}; typedef struct AHEADER Aheader;

extern int   Find       ();
extern CharP value      ();
extern int   getI       ();
extern int   getX       ();
extern int   getR       ();
extern int   getS       ();
extern int   getSW      ();
extern void  printHeader();
extern void  Strcat     ();
extern void  getAheader ();

#endif


