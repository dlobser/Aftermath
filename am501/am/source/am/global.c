/***************************************
 Copyright 2015, by Greg Lobser as an
 unpublished work. All rights reserved.
 ***************************************/

#include <stdio.h>
#include "amtypes.h"
#include "global.h"

Long  starttime;
Long  sp,spsave,cxsp,cxmax,spbot,nfix,lastc;
Long  storing,rstoring,zeroread,logging,ifinclosed;
Long  addstoring,substoring,mulstoring,divstoring;
Long  wasstoring,wasrstoring;
int   reading,LocalEdits,EditsOff,EditsWereOff,Readcheck;
int   ifAftermathTag;
Long  k11count;
Long  npush=0;

FILE *fscratch;
FILE *logfile;

ppointer        stk;  
struct message **spc();
struct dict    *(*cxstk);
ppointer        spd();
spointer        spr();
spointer        sp0();

Long            (*exc)();
Long            exci();
Long            excc();

struct dict    *current;

void globalinit()
{ //Long:
  addstoring   = 0;
  cxmax        = 100;
  cxsp         = 1;
  divstoring   = 0;
  ifinclosed   = 1;
  k11count     = 0;
  lastc        = 0;
  logging      = 0;
  mulstoring   = 0;
  nfix         = 4;
  npush        = 0;
  rstoring     = 0;
  sp           = 0;
  spbot        = sp;
  spsave       = sp;
  starttime    = 0;
  storing      = 0;
  substoring   = 0;
  wasrstoring  = 0;
  wasstoring   = 0;
  zeroread     = 0;

// int
  reading        = 0;
  LocalEdits     = 0;
  EditsOff       = 0;
  EditsWereOff   = 0;
  Readcheck      = 1;
  ifAftermathTag = 1;
}
