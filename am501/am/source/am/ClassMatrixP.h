/***************************************
 Copyright 2015, by Greg Lobser as an
 unpublished work. All rights reserved.
 ***************************************/

#ifndef ClassMatrixP
#define ClassMatrixP

#include "ClassP.h"
#include "ClassMatrix.h"
#include "global.h"

#define SIGN(a,b) ((b)<0 ? -fabs(a) : fabs(a))

extern void    getmatrix();
extern void    putmatrix();
extern CharP   prnmatrix();
extern CharP   idmatrix();
extern void    excmatrix();
extern DictP   ctxmatrix();
extern Long    cmpmatrix();
 
extern void    apply_getmp(MatrixP mat, long mp);
extern void    lubksb();

extern void    svdcmp();
extern void    mtrxadd();
extern void    mtrxappendcols();
extern void    mtrxappendrows();
extern void    mtrxcholesky();
extern void    mtrxclear();
extern void    mtrxcopyc();
extern void    mtrxcopyr();
extern void    mtrxcpy();
extern void    mtrxdiagonal();
extern void    mtrxeye();
extern void    mtrxfunction();
extern void    mtrxgetdt();
extern void    mtrxgetmp();
extern void    mtrxgetnc();
extern void    mtrxgetnr();
extern void    mtrxgett1();
extern void    mtrxindex();
extern void    mtrxinverse();
extern void    matmustwritef();
extern void    mtrxmax();
extern void    mtrxmean();
extern void    mtrxmin();
extern void    mtrxmul();
extern void    mtrxpartcol();
extern void    mtrxpartcols();
extern void    mtrxpartrow();
extern void    mtrxpartrows();
extern void    mtrxputvalue();
extern void    mtrxrmmean();
extern void    mtrxsdev();
extern void    mtrxshow();
extern void    mtrxshowtime();
extern void    mtrxsub();
extern void    mtrxsum();
extern void    mtrxsvd();
extern void    mtrxsvdnull();
extern void    mtrxtranspose();
extern void    mtrxzeroes();
extern void    varntmatrices();
extern void    varmaxtmatrix();
extern void    vartmemory();

#endif
