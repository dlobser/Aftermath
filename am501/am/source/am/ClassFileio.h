/***************************************
 Copyright 2015, by Greg Lobser as an
 unpublished work. All rights reserved.
 ***************************************/

#ifndef ClassFile
#define ClassFile
#include "amtypes.h"

extern void ClassFileioInit();

extern DictP    dictfileio;
extern MessageP dofileio;

extern void createfileio();

struct fileio {
  char  fname[KSTR];
  FILE *fpr;
  FILE *fpw;
  int   ifopenr;
  int   ifopenw;
  int   ifprocess;
  int   fd1[2];
  int   fd2[2];
  int   EOL;
  int   EOFILE;
};

#endif
