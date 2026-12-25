/***************************************
 Copyright 2015, by Greg Lobser as an
 unpublished work. All rights reserved.
 ***************************************/

#ifndef ClassMatrix
#define ClassMatrix
#include "amtypes.h"

extern void ClassMatrixInit();

extern DictP    dictmatrix;
extern MessageP domatrix;

#define MAXTMEMORY    1342177280  // Max temp matrix memory cannot be set larger than this (10GB)  
#define MAXNTMATRICES         20  // Max number of temporary matrices
#define TMEMORY        134217728  // Temp matrix memory ( 1 GB = 1024^3 / 8 bytes per double)
#define NTMATRICES            10  // Number of temporary matrices

#define mptr(m,ir,ic,nr) (m+((ic)*(nr))+(ir))

struct matrix{
   Long    mp; 
   int     nr;
   int     nc;
   int     id;
   int     ifnan;
   int     temp;
   double  t1;
   double  dt;
   char    tag[KSTR];
   DoubleP data; 
};

extern MatrixP  matobject(Long mp);
extern MatrixP tmatobject(Long mp,char *Name,double t1, double dt);

extern void matrx();
extern void apply_mtrxcpy(MatrixP m1, MatrixP m2);
extern int  ludcmp();
extern int  matsolve();
extern int     matinverse();

#endif

