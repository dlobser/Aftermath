/***************************************
 Copyright 2015, by Greg Lobser as an
 unpublished work. All rights reserved.
 ***************************************/

#ifndef ERR
#define ERR

#include "global.h"

/*
#define confused(w)                                                      \
{ sprintf(STR,"I can not make any sense of \"%s\" in this context.",w); \
  printm(STR);                                                          \
  printm("Additional documentation:");                                   \
  printm("------------------------");                                    \
  if (document("any",w)) printm("   Not available");                     \
  dostop(); }
*/

#define confused(w)                                                      \
{  printm(" ");                                                          \
   sprintf(STR,"I can not make any sense of \"%s\" in this context.",w); \
   printm(STR);                                                          \
   sprintf(STR,"$%s explain",w);                                         \
   STRP = STR;                                                           \
   push(dostr,STRP);                                                     \
   interpretstr();                                                       \
   dostop();                                                             \
}

#define  confusedword(w)                                             \
 { sprintf(STR,"I haven't the foggiest idea what \"%s\" means!",w); \
   printm(STR);                                                     \
   dostop(); \
 }

extern int notstopped;

#endif
