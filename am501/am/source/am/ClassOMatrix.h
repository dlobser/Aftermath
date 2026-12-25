/***************************************
 Copyright 2015, by Greg Lobser as an
 unpublished work. All rights reserved.
 ***************************************/

#ifndef ClassOMatrix
#define ClassOMatrix
#include "amtypes.h"

extern void ClassOMatrixInit();

extern DictP    dictomatrix;
extern MessageP doomatrix;

#define omptr(m,ir,ic,nr) (m+((ic)*(nr))+(ir))

struct omatrix{
   Long    mp; 
   Long    nr;
   Long    nc;
   char    tag[KSTR];
   int     id;
   DoubleP data; 
};

extern OMatrixP omatobject();
extern void     Fgets(char *S,Long n,FILE *f);

extern void Fread(void *vp, int i1, int i2, FILE *fp);

extern void omatrx();
extern void omtrxaddtrend();
extern void omtrxremovetrend();
extern void omtrxScopyc();
extern void omtrxScopyc();
extern void omtrxScopyr();
extern void omtrxScopyr();
extern void omtrxVcopycx();
extern void omtrxVcopycxy();
extern void omtrxVcopycy();
extern void omtrxVcopyrx();
extern void omtrxVcopyrxy();
extern void omtrxVcopyry();
extern void omtrxsolve();

#endif
