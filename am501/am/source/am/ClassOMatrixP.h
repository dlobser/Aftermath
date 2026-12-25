/***************************************
 Copyright 2015, by Greg Lobser as an
 unpublished work. All rights reserved.
 ***************************************/

#ifndef ClassOMatrixP
#define ClassOMatrixP

#include "ClassP.h"
#include "ClassOMatrix.h"
#include "global.h"

#define SIGN(a,b) ((b)<0 ? -fabs(a) : fabs(a))
#define max(x,y) ((x)>(y) ? (x) : (y))
#define min(x,y) ((x)<(y) ? (x) : (y))

/********************************************/
extern void pltdraw3d();
extern void PKrtape();
extern void PKwtape();
extern void rtape_();
extern int  sortcompare();
/********************************************/

extern void   getomatrix();
extern void   putomatrix();
extern CharP  prnomatrix();
extern CharP  idomatrix();
extern void   excomatrix();
extern DictP  ctxomatrix();
extern Long   cmpomatrix();

extern void    msvdcmp(double **a,Long m,Long n,double **w,double **v);

extern void    eigsrt();
extern DoubleP vector();
extern int     oludcmp();
extern int     omatinverse();
extern int     omatsolve();
extern int     sorthistlevel();
extern LongP   ivector();
extern void    aformaread();
extern void    free_ivector();
extern void    free_vector();
extern void    getomatrix();
extern void    histcolorimage();
extern void    histimage();
extern void    histlevel();
extern void    image();
extern void    imagebytes();
extern void    olubksb();
extern void    omatdcom1();
extern void    omtrxaddrows();
extern void    omtrxamoeba();
extern void    omtrxassemble();
extern void    omtrxaugmentrows();
extern void    omtrxaugmentcols();
extern void    omtrxcm_copy();
extern void    omtrxclear();
extern void    omtrxcnvc();
extern void    omtrxcolmult();
extern void    omtrxdeterminant();
extern void    omtrxdiagonal();
extern void    omtrxijmax();
extern void    omtrxijmin();
extern void    omtrxmultdiagonal();
extern void    omtrxrowmult();
extern void    omtrxRevtranspose();
extern void    omtrxSMcopyc();
extern void    omtrxSMcopyr();
extern void    omtrxlmcopy();
extern void    omtrxlmccopy();
extern void    omtrxVMcopycx();
extern void    omtrxVMcopycxy();
extern void    omtrxVMcopycy();
extern void    omtrxVMcopyrx();
extern void    omtrxVMcopyrxy();
extern void    omtrxVMcopyry();
extern void    omtrxadd();
extern void    omtrxcholesky();
extern void    omtrxcolpermutations();
extern void    omtrxputvalue();
extern void    omtrxcpy();
extern void    omtrxdcom1();
extern void    omtrxeread();
extern void    omtrxereadi();
extern void    omtrxewrited();
extern void    omtrxewritef();
extern void    omtrxfunction();
extern void    omtrxgetmp();
extern void    omtrxgetnc();
extern void    omtrxgetnr();
extern void    omtrxgetsize();
extern void    omtrxidentity();
extern void    omtrxifdiagonal();
extern void    omtrxindex();
extern void    omtrxinit();
extern void    omtrxinverse();
extern void    omtrxmean();
extern void    omtrxmax();
extern void    omtrxmin();
extern void    omtrxmul();
extern void    omtrxrank();
extern void    omtrxLpartition();
extern void    omtrxSpartition();
extern void    omtrxIpartition();
extern void    omtrxop4dimensions();
extern void    omtrxop4read();
extern void    omtrxop4readcol();
extern void    omtrxpartition();
extern void    omtrxLpartrows();
extern void    omtrxSpartrows();
extern void    omtrxIpartrows();
extern void    omtrxpartrows();
extern void    omtrxLpartcols();
extern void    omtrxSpartcols();
extern void    omtrxIpartcols();
extern void    omtrxpartcols();
extern void    omtrxpoly();
extern void    omtrxread();
extern void    omtrxreadbwbmp();
extern void    omtrxreadcolorbmp();
extern void    omtrxregression();
extern void    omtrxrowpermutations();
extern void    omtrxsetcol();
extern void    omtrxsetrow();
extern void    omtrxsetpart();
extern void    omtrxshow();
extern void    omtrxsort();
extern void    omtrxsub();
extern void    omtrxsum();
extern void    omtrxsvd();
extern void    omtrxtqli();
extern void    omtrxtrace();
extern void    omtrxtranspose();
extern void    omtrxtred2();
extern void    omtrxvarimax();
extern void    omtrxwrite();
extern void    omtrxwritebwbmp();
extern void    omtrxwritecolorbmp();
extern void    omtrxzero();
extern void    svdcmp();
extern void    tred2();

#endif
