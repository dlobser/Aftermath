/***************************************
 Copyright 2015, by Greg Lobser as an
 unpublished work. All rights reserved.
 ***************************************/

#ifndef SPLINEPH
#define SPLINEPH

extern double  *A0,*A1,*A2;
extern double  *G;

extern void   ss_buildA         (double *ti,double alpha,Long n);
extern void   ss_buildB         (                        Long n);
extern void   ss_buildb         (double *y,double *ti,Long n);
extern void   ss_cholesky       (Long b);
extern void   ss_backsolve      (Long n);
extern void   ss_rebuildy       (double *ti, double *y, double *g, double alpha, Long n);
extern void   ss_spline         (double *x, double *y, double *g, double alpha, Long n);
extern double ss_splinecv       (double *x, double *y, double *g, double alpha, Long n, Long nstep);
extern double ss_splintx        (double xi, double *x, double *y, double*g, Long n);
extern double ss_splintxd       (double xi, double *x, double *y, double*g, Long n);
extern void   ss_splintxv_vector(double *vx, double *vy, double *x, double *y, double*g, Long m, Long n);
extern void   ss_splintxv_signal(double t1, double dt, double *vy, double *x, double *y, double*g, Long m, Long n);
extern void   ss_splintxdv      (double *vx, double *vy, double *x, double *y, double*g, Long m, Long n);

extern void sgnladaptivefilter();
extern void vctorssalpha();
extern void vctorsspline();
extern void vctorssplinecv();
extern void vctorssplineextrema();
extern void vctorssplintx();
extern void vctorssplintxv();
extern void vctorssplintxd();
extern void vctorssplintxdv();
extern void sgnlosctrack();

extern void ssplineInit();


#endif
