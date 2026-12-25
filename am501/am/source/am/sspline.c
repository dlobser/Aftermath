/***************************************
 Copyright 2015, by Greg Lobser as an
 unpublished work. All rights reserved.
 ***************************************/

#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include "errormsg.h"

#include "ClassP.h"
#include "ClassInt.h"
#include "ClassRoot.h"
#include "ClassSignal.h"
#include "ClassVector.h"
#include "ClassOMatrix.h"

#include "global.h"
#include "ssplineP.h"

#define square(x) ((x)*(x))

#define shiftxy ya=yb; yb=yc; yc=r

double *A0,*A1,*A2;
double *xv,*yv;
double *G;

void ssplineInit()
{ 
  dcinstall("adaptivefilter" ,doexec,sgnladaptivefilter ,dictsignal);
  dcinstall("ssoptimize"     ,doexec,vctorssalpha       ,dictvector);
  dcinstall("sspline"        ,doexec,vctorsspline       ,dictvector);
  dcinstall("ssplinecv"      ,doexec,vctorssplinecv     ,dictvector);
  dcinstall("ssplineextrema" ,doexec,vctorssplineextrema,dictvector);
  dcinstall("ssplintx"       ,doexec,vctorssplintx      ,dictvector);
  dcinstall("ssplintxv"      ,doexec,vctorssplintxv     ,dictvector);
  dcinstall("ssplintxd"      ,doexec,vctorssplintxd     ,dictvector);
  dcinstall("ssplintxdv"     ,doexec,vctorssplintxdv    ,dictvector);
  dcinstall("osctrack"       ,doexec,sgnlosctrack       ,dictvector);
}

/********** Aftermath Functions **********/

/*h#f*/ void vctorsspline()
/*h# Calculate a cubic smoothing spline. If alpha is entered as a zero,
  h# then this will be an interpolating spline and the original data values
  h# (in v) will be returned unaltered as the knots of the spline
  h# function. If a smoothing spline is calculated (alpha>0) then the
  h# contents of v will be altered. */
{ VectorP v;
  SignalP g;
  DoubleP xd,yd,gd;
  double  alpha;
  Long    n;
  
  if (AssertStack(3,doreal,dosignal,dovector)) StackError("vector","sspline");

  get(&v);     pop(); /*h#i(vector:v)Contains the raw data for fitting a smoothing spline.*/
  get(&g);     pop(); /*h#i(signal:g)Workspace to receive the second derivatives.*/
  get(&alpha); pop(); /*h#i(real:alpha)Smoothing parameter (>=0).*/

  xd = v->x;
  yd = v->y;
  gd = g->data;
  n  = v->np;

  ss_spline(xd,yd,gd,alpha,n);

  g->np = n;

  Result(dovector,v); /*h#=(vector:v)*/
  
}

/*h#f*/ void vctorssplinecv()
/*h# Calculate the cross validation error for a given smoothing parameter (alpha).*/
{ VectorP v;
  SignalP g;
  DoubleP xd,yd,gd;
  double  alpha;
  Long    n,nstep,ncv,nbuild;
  double  cv;

  if (AssertStack(4,doint,doreal,dosignal,dovector)) StackError("vector","ssplinecv");

  get(&v);     pop(); /*h#i(vector:v)Contains the raw data for fitting a smoothing spline.*/
  get(&g);     pop(); /*h#i(signal:g)Workspace to receive the second derivatives.*/
  get(&alpha); pop(); /*h#i(real:alpha)Smoothing parameter (>=0).*/
  get(&nstep); pop(); /*h#i(int:nstep)Fit <nstep> separate splines.*/

  xd = v->x;
  yd = v->y;
  gd = g->data;
  n  = v->np;

  ncv    = n/nstep;
  nbuild = n - ncv;

  if((xv = (double*)malloc(n*sizeof(double)))==NULL){
     printf("Unable to allocate memory for vector x in splinecv.\n");
     exit(1);
  }
  if((yv = (double*)malloc(n*sizeof(double)))==NULL){
     printf("Unable to allocate memory for vector y in splinecv.\n");
     exit(1);
  }
  if((A0 = (double*)malloc(nbuild*sizeof(double)))==NULL){
     printf("Unable to allocate memory for vector A0 in splinecv.\n");
     exit(1);
  }
  if((A1 = (double*)malloc(nbuild*sizeof(double)))==NULL){
     printf("Unable to allocate memory for vector A1 in splinecv.\n");
     exit(1);
  }
  if((A2 = (double*)malloc(nbuild*sizeof(double)))==NULL){
     printf("Unable to allocate memory for vector A2 in splinecv.\n");
     exit(1);
  }

  cv = ss_splinecv(xd,yd,gd,alpha,n,nstep);

  g->np = n;

  free(A2);
  free(A1);
  free(A0);
  free(yv);
  free(xv);

  Resultpr(doreal,&cv); /*h#o(real:cv)The cross validation mean square error.*/
  
}

/*h#f*/ void vctorssalpha()
/*h# Determine the optimal smoothing parameter that minimizes the cross
  h# validation mean square error of a smoothing spline.*/
{ VectorP v;
  SignalP g;
  DoubleP xd,yd,gd;
  double  alpha1,alpha2,alpha;
  Long    n,nstep,ncv,nbuild;
  double  cv;
  double  a1,a2,a3,a4,a5;
  double  c1,c2,c3,c4,c5;
  double  eps;

  if (AssertStack(3,doint,dosignal,dovector)) StackError("vector","ssalpha");

  get(&v);      pop(); /*h#i(vector:v)Contains the raw data for fitting a smoothing spline.*/
  get(&g);      pop(); /*h#i(signal:g)Workspace to receive the second derivatives.*/
  get(&nstep);  pop(); /*h#i(int:nstep)Fit <nstep> separate splines.*/

  eps = 1.e-12;

  xd = v->x;
  yd = v->y;
  gd = g->data;
  n  = v->np;

  ncv    = n/nstep;
  nbuild = n - ncv;

  if((xv = (double*)malloc(n*sizeof(double)))==NULL){
     printf("Unable to allocate memory for vector x in splinecv.\n");
     exit(1);
  }
  if((yv = (double*)malloc(n*sizeof(double)))==NULL){
     printf("Unable to allocate memory for vector y in splinecv.\n");
     exit(1);
  }
  if((A0 = (double*)malloc(nbuild*sizeof(double)))==NULL){
     printf("Unable to allocate memory for vector A0 in splinecv.\n");
     exit(1);
  }
  if((A1 = (double*)malloc(nbuild*sizeof(double)))==NULL){
     printf("Unable to allocate memory for vector A1 in splinecv.\n");
     exit(1);
  }
  if((A2 = (double*)malloc(nbuild*sizeof(double)))==NULL){
     printf("Unable to allocate memory for vector A2 in splinecv.\n");
     exit(1);
  }

  a1 = 0.0;
  a3 = 0.05;
  a5 = 0.1;

  c1   = ss_splinecv(xd,yd,gd,a1 ,n,nstep);
  c3   = ss_splinecv(xd,yd,gd,a3 ,n,nstep);
  c5   = ss_splinecv(xd,yd,gd,a5 ,n,nstep);

  while(c3>c5){
     a3  = a5;
     c3  = c5;
     a5 *= 2.0;
     c5  = ss_splinecv(xd,yd,gd,a5 ,n,nstep);
  }

  while((a5-a1)>eps){
     a2 = (a1+a3)/2.0;
     a4 = (a3+a5)/2.0;
     c2 = ss_splinecv(xd,yd,gd,a2,n,nstep);
     c4 = ss_splinecv(xd,yd,gd,a4,n,nstep);

     if(c2<c4){
        a5 = a3; c5 = c3;
        a3 = a2; c3 = c2;
     }
     else{
        a1 = a3; c1 = c3;
        a3 = a4; c3 = c4;
     }
  }

  a2 = (a1+a3)/2.0;

  Resultpr(doreal,&a2); /*h#o(real:alpha)The cross validation mean square error.*/

  g->np = n;

  free(A2);
  free(A1);
  free(A0);
  free(yv);
  free(xv);

}

/*h#f*/ void vctorssplineextrema()
/*h# Return the extreme points (max and min values) of the spline function.*/
{ VectorP v,vr;
  SignalP g;
  DoubleP xd,yd,gd,vxr,vyr;
  Long    i,n,nr;
  double  xi,yi;
  double  xl,xr,yl,yr,gl,gr;
  double  x1,x2,x3,x4,x5,z1,z2,s,h;
  double  ra,rb,rc;
  double  accel;
  int     if1,if2;
  double  xi1,yi1,xi2,yi2;

  if (AssertStack(3,dovector,dosignal,dovector)) StackError("vector","ssplineextrema");

  get(&v);  pop(); /*h#i(vector:v)Contains the knots (from sspline) for the smoothing spline.*/
  get(&g);  pop(); /*h#i(signal:g)Contains the second derivatives (from sspline) at the knots.*/
  get(&vr); pop(); /*h#i(vector:xi)Return the max/mins of the spline function*/

  xd  = v->x;
  yd  = v->y;
  gd  = g->data;
  vxr = vr->x;
  vyr = vr->y;
  n   = v->np;

  gd[ 0 ] = 0.0;
  gd[n-1] = 0.0;

  nr = 0;
  for(i=0; i<(n-1); i++){
     gl = gd[i  ];
     gr = gd[i+1];
     xl = xd[i  ];
     xr = xd[i+1];
     yl = yd[i  ];
     yr = yd[i+1];
     h  = xr-xl;
     s  = (yr-yl)/h;
     ra = 3*h*h*(gr-gl);
     rb = 6*h*h*gl;
     rc = 6*yr - 6*yl - h*h*gr - 2*h*h*gl;

     x1 = -rb;
     x2 = x1*x1;
     x3 = 4*ra*rc;

     if(x2>x3){
       if1 = 0;
       if2 = 0;
       x4  = 2*ra;
       x5  = sqrt(x2-x3);
       z1  = (x1+x5)/x4;
       z2  = (x1-x5)/x4;
       if((z1>=0)&&(z1<=1)){    /* min                       */
          accel = 2*ra*z1 + rb; /* max: accel<0 min: accel>0 */
          xi1 = xi = h*z1 + xl;
          yi1 = ((xi-xl)*yr + (xr-xi)*yl)/h
              - (1.0/6.0)*(xi-xl)*(xr-xi)*((1+(xi-xl)/h)*gr + (1+(xr-xi)/h)*gl);
          if1 = 1;
       }
       if((z2>=0)&&(z2<=1)){    /* max                       */
          accel = 2*ra*z2 + rb; /* max: accel<0 min: accel>0 */
          xi2 = xi = h*z2 + xl;
          yi2 = ((xi-xl)*yr + (xr-xi)*yl)/h
              - (1.0/6.0)*(xi-xl)*(xr-xi)*((1+(xi-xl)/h)*gr + (1+(xr-xi)/h)*gl);
          if2 = 1;
       }
       if(if1&&if2){
          if(xi1<xi2){ vxr[nr] = xi1;  vyr[nr] = yi1; nr++;
                       vxr[nr] = xi2;  vyr[nr] = yi2; nr++; }
          else{        vxr[nr] = xi2;  vyr[nr] = yi2; nr++;
                       vxr[nr] = xi1;  vyr[nr] = yi1; nr++; }
       }
       else if(if1){   vxr[nr] = xi1;  vyr[nr] = yi1; nr++; }
       else if(if2){   vxr[nr] = xi2;  vyr[nr] = yi2; nr++; }
     }
  }
  vr->np = nr;
  Result(dovector,vr); /*h#=(vector:vr)The vector of extremal points.*/
}

/*h#f*/ void vctorssplintx()
/*h# Interpolate the spline function at a single real value x.*/
{ VectorP v;
  SignalP g;
  DoubleP xd,yd,gd;
  Long    n;
  double  xi,result;

  if (AssertStack(3,doreal,dosignal,dovector)) StackError("vector","ssplintx");

  get(&v);  pop(); /*h#i(vector:v)Contains the knots (from sspline) for the smoothing spline.*/
  get(&g);  pop(); /*h#i(signal:g)Contains the second derivatives (from sspline) at the knots.*/
  get(&xi); pop(); /*h#i(real:xi)Interpolate at x*/

  xd = v->x;
  yd = v->y;
  gd = g->data;
  n  = v->np;

  result = ss_splintx(xi,xd,yd,gd,n);

  Resultpr(doreal,&result); /*h#o(real:result)The interpolated value.*/
}

/*h#f*/ void vctorssplintxv()
/*h# Interpolate the spline function at each x-value in a vector.*/
{ VectorP v,vin;
  SignalP g,xin;
  DoubleP xd,yd,gd,vinx,viny;
  Long    m,n;
  double  result,t1,dt;
  int     ifsignal,ifvector;

  if (AssertItem(0,1,dovector))          StackError("vector","ssplintxv");
  if (AssertItem(1,1,dosignal))          StackError("vector","ssplintxv");
  if (AssertItem(2,2,dosignal,dovector)) StackError("vector","ssplintxv");

  ifsignal = test(2,dosignal);
  ifvector = test(2,dovector);

                get(&v);   pop();   /*h#i(vector:v)Contains the knots (from sspline) for the smoothing spline.*/
                get(&g);   pop();   /*h#i(signal:g)Contains the second derivatives (from sspline) at the knots.*/
  if(ifvector){ get(&vin); pop(); } /*h#i(vector:vin)Interpolate at each x in the vector*/
  else        { get(&xin); pop(); } /*h#i(signal:xin)Interpolate at time in the signal*/

  gd   = g->data;
  xd   = v->x;
  yd   = v->y;
  n    = v->np;

  if(ifvector){
     m    = vin->np;
     vinx = vin->x;
     viny = vin->y;
     ss_splintxv_vector(vinx,viny,xd,yd,gd,m,n);
     Result(dovector,vin); /*h#=(vector:vin)The interpolated data.*/
  }else{
     m    = xin->np;
     t1   = xin->t1;
     dt   = xin->dt;
     viny = xin->data;
     ss_splintxv_signal(t1,dt,viny,xd,yd,gd,m,n);
     Result(dosignal,xin); /*h#=(signal:xin)The interpolated data.*/
  }
}


/*h#f*/ void vctorssplintxd()
/*h# Interpolate the first derivative of the spline function at a single
  h# real value x.*/
{ VectorP v;
  SignalP g;
  DoubleP xd,yd,gd;
  Long    n;
  double  xi,result;

  if (AssertStack(3,doreal,dosignal,dovector)) StackError("vector","ssplintxd");

  get(&v);  pop(); /*h#i(vector:v)Contains the knots (from sspline) for the smoothing spline.*/
  get(&g);  pop(); /*h#i(signal:g)Contains the second derivatives (from sspline) at the knots.*/
  get(&xi); pop(); /*h#i(real:xi)Interpolate at x*/

  xd = v->x;
  yd = v->y;
  gd = g->data;
  n  = v->np;

  result = ss_splintxd(xi,xd,yd,gd,n);

  Resultpr(doreal,&result); /*h#o(real:result)The interpolated value.*/
}

/*h#f*/ void vctorssplintxdv()
/*h# Interpolate the first derivative of the spline function at each
  h# x-value of a vector.*/
{ VectorP v,vin;
  SignalP g;
  DoubleP xd,yd,gd,vinx,viny;
  Long    m,n;
  double  result;

  if (AssertStack(3,dovector,dosignal,dovector)) StackError("vector","ssplintxdv");

  get(&v);   pop(); /*h#i(vector:v)Contains the knots (from sspline) for the smoothing spline.*/
  get(&g);   pop(); /*h#i(signal:g)Contains the second derivatives (from sspline) at the knots.*/
  get(&vin); pop(); /*h#i(real:xi)Interpolate the first derivative at each x in the vector*/

  xd   = v->x;
  yd   = v->y;
  vinx = vin->x;
  viny = vin->y;
  gd   = g->data;
  m    = vin->np;
  n    = v->np;

  ss_splintxdv(vinx,viny,xd,yd,gd,m,n);

  Result(dovector,vin); /*h#=(vector:vin)The interpolated first derivatives.*/
}



/********** Smoothing Spline Functions **********/

void ss_buildAA(double *ti,double alpha,Long n)
{ int     p=3;
  double *v;
  double  h1,h2,h3,a1,a2,a3,b1,b2;
  Long    i,n2;

  n2 = n-2;

/*---------------------------------------------------*/

  h1 = ti[1]-ti[0]; a1 = 1./h1; b1 = h1/6.;
  h2 = ti[2]-ti[1]; a2 = 1./h2; b2 = h2/6.;
  h3 = ti[3]-ti[2]; a3 = 1./h3;

  for(i=0; i<n2; i++){
     A0[i] = 2*(alpha*(a1*a1 + a1*a2 + a2*a2)+b1+b2);
     h1 = h2; h2 = h3;
     if(i<(n2-2)) h3 = ti[i+4]-ti[i+3];
     a1 = a2; a2 = a3;     a3 = 1./h3;
     b1 = b2; b2 = h2/6.;
  }


/*---------------------------------------------------*/

  h1 = ti[1]-ti[0]; a1 = 1./h1;
  h2 = ti[2]-ti[1]; a2 = 1./h2; b2 = h2/6.;
  h3 = ti[3]-ti[2]; a3 = 1./h3;

  for(i=0; i<(n2-1); i++){
     A1[i] = b2-alpha*(a1*a2 + a2*a3 + 2.*a2*a2);
     h1 = h2; h2 = h3;
     if(i<(n2-2)) h3 = ti[i+4]-ti[i+3];
     a1 = a2; a2 = a3;     a3 = 1./h3;
              b2 = h2/6.;
  }

/*---------------------------------------------------*/

  h2 = ti[2]-ti[1]; a2 = 1./h2;
  h3 = ti[3]-ti[2]; a3 = 1./h3;
  for(i=0; i<(n2-2); i++){
     A2[i] = alpha*a2*a3;
     h1 = h2; h2 = h3;
     if(i<(n2-3)) h3 = ti[i+4]-ti[i+3];
     a2=a3;
     a3 = 1./h3;
  }
}

void ss_buildAAx(double *ti,double alpha,Long n)
{ int     p=3;
  double *v;
  double  h1,h2,h3,a1,a2,a3,b1,b2;
  Long    i,n2;

  n2 = n-2;

/*---------------------------------------------------*/

  h1 = ti[1]-ti[0]; a1 = 1./h1; b1 = h1/6.;
  h2 = ti[2]-ti[1]; a2 = 1./h2; b2 = h2/6.;
  h3 = ti[3]-ti[2]; a3 = 1./h3;

  for(i=0; i<n2; i++){
     A0[i] = 2*(alpha*(a1*a1 + a1*a2 + a2*a2)+b1+b2);
     h1 = h2; h2 = h3;
     if(i<(n2-2)) h3 = ti[i+4]-ti[i+3];
     a1 = a2; a2 = a3;     a3 = 1./h3;
     b1 = b2; b2 = h2/6.;
  }


/*---------------------------------------------------*/

  h1 = ti[1]-ti[0]; a1 = 1./h1;
  h2 = ti[2]-ti[1]; a2 = 1./h2; b2 = h2/6.;
  h3 = ti[3]-ti[2]; a3 = 1./h3;

  for(i=0; i<(n2-1); i++){
     A1[i] = b2-alpha*(a1*a2 + a2*a3 + 2.*a2*a2);
     h1 = h2; h2 = h3;
     if(i<(n2-2)) h3 = ti[i+4]-ti[i+3];
     a1 = a2; a2 = a3;     a3 = 1./h3;
              b2 = h2/6.;
  }

/*---------------------------------------------------*/

  h2 = ti[2]-ti[1]; a2 = 1./h2;
  h3 = ti[3]-ti[2]; a3 = 1./h3;
  for(i=0; i<(n2-2); i++){
     A2[i] = alpha*a2*a3;
     h1 = h2; h2 = h3;
     if(i<(n2-3)) h3 = ti[i+4]-ti[i+3];
     a2=a3;
     a3 = 1./h3;
  }
}

void ss_buildG(double *y,double *ti,Long n)
{ Long   i,n2;
  double h1,h2,h3,a1,a2,a3,b1,b2;

  n2 = n-2;

  h1 = ti[1]-ti[0]; a1 = 1./h1;
  h2 = ti[2]-ti[1]; a2 = 1./h2;
  for(i=0; i<n2; i++){
     G[i] = a1*y[i] - (a1+a2)*y[i+1] + a2*y[i+2];
     a1 = a2;
     a2 = 1./(ti[i+3]-ti[i+2]);
  }
}

void ss_rebuildy(double *ti, double *y, double *g, double alpha, Long n)
{ Long i;
  double a1,a2;

  a1 = 1./(ti[1]-ti[0]);
  a2 = 1./(ti[2]-ti[1]);

  y[0] -= alpha * a1 * g[0];
  y[1] -= alpha * (a2*g[1] - (a1+a2)*g[0]);
  for(i=2; i<(n-2); i++){
    a1 = a2;
    a2 = 1./(ti[i+1]-ti[i]);
    y[i] -= alpha * (a1*g[i-2] - (a1+a2)*g[i-1] + a2*g[i]);
  }
  a1 = a2;
  a2 = 1./(ti[i+1]-ti[i]);

  y[n-2] -= alpha * (a1*g[n-4] - (a1+a2)*g[n-3]);
  y[n-1] -= alpha * (a2*g[n-3]);
}

void ss_cholesky(Long n)
{ Long i;

  A0[0]  = sqrt(A0[0]);
  A1[0] /= A0[0];
  A2[0] /= A0[0];

  A0[1]  = sqrt(A0[1] - square(A1[0]));
  A1[1]  = (A1[1]-A1[0]*A2[0])/A0[1];
  A2[1]  = (A2[1])/A0[1];

  for(i=2; i<(n-2); i++){
     A0[i] = sqrt(A0[i] - square(A1[i-1]) - square(A2[i-2]));
     A1[i] = (A1[i] - A1[i-1]*A2[i-1])/A0[i];
     A2[i] = (A2[i])/A0[i];
  }

  A0[n-2] = sqrt(A0[n-2] - square(A1[n-3]) - square(A2[n-4]));
  A1[n-2] = (A1[n-2] - A1[n-3]*A2[n-3])/A0[n-2];

  A0[n-1] = sqrt(A0[n-1] - square(A1[n-2]) - square(A2[n-3]));

}

void ss_backsolve(Long n)
{ Long   i;

  G[0] /= A0[0];
  G[1] = (G[1] - A1[0]*G[0])/A0[1];
  for(i=2; i<n; i++){
     G[i] = (G[i] - A2[i-2]*G[i-2] - A1[i-1]*G[i-1])/A0[i];
  }

  G[n-1] /= A0[n-1];
  G[n-2]  = (G[n-2] - A1[n-2]*G[n-1])/A0[n-2];
  for(i=n-3; i>=0; i--){
     G[i] = (G[i] - A1[i]*G[i+1] - A2[i]*G[i+2])/A0[i];
  }

}

void ss_spline(double *x, double *y, double *g, double alpha, Long n)
{ int i;
  Long n2;

  g[0  ] = 0.0;
  g[n-1] = 0.0;

  G  = g+1;
  n2 = n-2;

  if((A0 = (double*)malloc(n*sizeof(double)))==NULL){
     printf("Unable to allocate memory for vector A0 in spline.\n");
     exit(1);
  }
  if((A1 = (double*)malloc(n*sizeof(double)))==NULL){
     printf("Unable to allocate memory for vector A1 in spline.\n");
     exit(1);
  }
  if((A2 = (double*)malloc(n*sizeof(double)))==NULL){
     printf("Unable to allocate memory for vector A2 in spline.\n");
     exit(1);
  }

  ss_buildAA   (x,alpha,n    );
  ss_buildG    (y,x,n        );
  ss_cholesky  (n2           );
  ss_backsolve (n2           );
  ss_rebuildy  (x,y,G,alpha,n);

  free(A2);
  free(A1);
  free(A0);
}

double ss_splinecv(double *xx, double *yy, double *g, double alpha, Long nn, Long nstep)
{ static double mse;

  int     i,j;
  Long    n,n2;
  Long    istep,jstep,nsum;
  double  *xxp,*yyp,*xp,*yp;
  double  xi,yi,yout,y1;
  double  xl,xr,yl,yr,gl,gr,h;

  g[0  ] = 0.0;
  g[nn-1] = 0.0;

  G      = g+1;

  nsum = 0;
  mse  = 0.0;
  for(istep=0; istep<nstep; istep++){

     n  = 0;
     xp = xv;   xxp  = xx;
     yp = yv;   yyp  = yy;
     for(i=0; i<nn; i++){
        if(((i-istep)%nstep)!=0){
           *xp++ = *xxp++;
           *yp++ = *yyp++;
           n++;
        }
        else{
           xxp++;
           yyp++;
        }
     }

     n2     = n-2;

     ss_buildAA   (xv,alpha,n    );
     ss_buildG    (yv,xv,n        );
     ss_cholesky  (n2           );

     ss_backsolve (n2           );
     ss_rebuildy  (xv,yv,G,alpha,n);

     j = 0;
     for(jstep=istep; jstep<nn; jstep+=nstep){
        xi = xx[jstep];
        yi = yy[jstep];

        while((xi>xv[j])&&(j<(n-1))) j++;
        if(xi<xv[j]) j--;

        if(j<0){
           h    = xv[1]-xv[0];
           y1   = (yv[1]-yv[0])/h - g[1]*h/6;
           yout = y1*(xi-xv[0]) + yv[ 0 ];
        }
        else if(j>=(n-1)){
           h    = xv[n-1]-xv[n-2];
           y1   = (yv[n-1]-yv[n-2])/h + g[n-2]*h/6;
           yout = y1*(xi-xv[n-1]) + yv[n-1];
        }
        else{

           xl = xv[j  ];
           xr = xv[j+1];
           yl = yv[j  ];
           yr = yv[j+1];
           gl = g[j  ];
           gr = g[j+1];
           h  = xr-xl ;

           yout = ((xi-xl)*yr + (xr-xi)*yl)/h
                - (1.0/6.0)*(xi-xl)*(xr-xi)*((1+(xi-xl)/h)*gr + (1+(xr-xi)/h)*gl);

        }

        mse += square(yout-yi);
        nsum++;

     }
  }
  mse /= (double)nsum;

  return(mse);
}

double ss_splintx(double xi, double *x, double *y, double*g, Long n)
{ static double yout;
  Long i;
  double xl,xr,yl,yr,gl,gr,h;
  double yp;

  if(xi<x[0]){
     h    = x[1]-x[0];
     yp   = (y[1]-y[0])/h - g[1]*h/6;
     yout = yp*(xi-x[0]) + y[ 0 ];
  }
  else if(xi>x[n-1]){
     i    = n-2;
     h    = x[i+1]-x[i];
     yp   = (y[i+1]-y[i])/h + g[i]*h/6;
     yout = yp*(xi-x[i+1]) + y[i+1];
  }
  else{
     i = 0;
     while((i<(n-1))&&(xi>x[i]))i++;
     i--;

     xl = x[i  ];
     xr = x[i+1];
     yl = y[i  ];
     yr = y[i+1];
     gl = g[i  ];
     gr = g[i+1];
     h  = xr-xl ;

     yout = ((xi-xl)*yr + (xr-xi)*yl)/h
          - (1.0/6.0)*(xi-xl)*(xr-xi)*((1+(xi-xl)/h)*gr + (1+(xr-xi)/h)*gl);

  }
  return(yout);
}

void ss_splintxv_signal(double t1, double dt, double *vy, double *x, double *y, double*g, Long m, Long n)
{ static double yout;
  Long i,j;
  double xl,xr,yl,yr,gl,gr,h;
  double xi,yp;

  j = 0;
  for(i=0; i<m; i++){
     xi = t1+(i*dt);
     while((xi>x[j])&&(j<(n-1))) j++;
     if(xi<x[j]) j--;

     if(j<0){
        h    = x[1]-x[0];
        yp   = (y[1]-y[0])/h - g[1]*h/6;
        yout = yp*(xi-x[0]) + y[ 0 ];
        j = 0;
     }
     else if(j>(n-2)){
        h    = x[n-1]-x[n-2];
        yp   = (y[n-1]-y[n-2])/h + g[n-2]*h/6;
        yout = yp*(xi-x[n-1]) + y[n-1];
     }
     else{

        xl = x[j  ];
        xr = x[j+1];
        yl = y[j  ];
        yr = y[j+1];
        gl = g[j  ];
        gr = g[j+1];
        h  = xr-xl ;

        yout = ((xi-xl)*yr + (xr-xi)*yl)/h
             - (1.0/6.0)*(xi-xl)*(xr-xi)*((1+(xi-xl)/h)*gr + (1+(xr-xi)/h)*gl);

     }
     vy[i] = yout;
  }
}

void ss_splintxv_vector(double *vx, double *vy, double *x, double *y, double*g, Long m, Long n)
{ static double yout;
  Long i,j;
  double xl,xr,yl,yr,gl,gr,h;
  double xi,yp;

  j = 0;
  for(i=0; i<m; i++){
     xi = vx[i];
     while((xi>x[j])&&(j<(n-1))) j++;
     if(xi<x[j]) j--;

     if(j<0){
        h    = x[1]-x[0];
        yp   = (y[1]-y[0])/h - g[1]*h/6;
        yout = yp*(xi-x[0]) + y[ 0 ];
        j = 0;
     }
     else if(j>(n-2)){
        h    = x[n-1]-x[n-2];
        yp   = (y[n-1]-y[n-2])/h + g[n-2]*h/6;
        yout = yp*(xi-x[n-1]) + y[n-1];
     }
     else{

        xl = x[j  ];
        xr = x[j+1];
        yl = y[j  ];
        yr = y[j+1];
        gl = g[j  ];
        gr = g[j+1];
        h  = xr-xl ;

        yout = ((xi-xl)*yr + (xr-xi)*yl)/h
             - (1.0/6.0)*(xi-xl)*(xr-xi)*((1+(xi-xl)/h)*gr + (1+(xr-xi)/h)*gl);

     }
     vy[i] = yout;
  }
}

double ss_splintxd(double xi, double *x, double *y, double*g, Long n)
{ static double yout;
  Long i;
  double xl,xr,yl,yr,gl,gr,h;
  double z1,z2,z3;

  if(xi<=x[0]){
    h    = x[1]-x[0];
    yout = (y[1]-y[0])/h - g[1]*h/6;
  }
  else if(xi>=x[n-1]){
    i    = n-2;
    h    = x[i+1]-x[i];
    yout = (y[i+1]-y[i])/h + g[i]*h/6;
  }
  else{
     i = 0;
     while((i<(n-1))&&(xi>=x[i]))i++;
     i--;

     xl = x[i  ];
     xr = x[i+1];
     yl = y[i  ];
     yr = y[i+1];
     gl = g[i  ];
     gr = g[i+1];
     h  = xr-xl ;

     z1  = yr-yl;

     z2  = ( xr-2*xi+xl)*h;
     z2 += ( 2*xi*xr - 3*xi*xi - 2*xl*xr + 4*xi*xl - xl*xl);
     z2 *= (gr/6);

     z3  = ( xr-2*xi+xl)*h;
     z3 += (-2*xi*xl + 3*xi*xi + 2*xl*xr - 4*xi*xr + xr*xr);
     z3 *= (gl/6);

     yout = (z1-z2-z3)/h;

  }

  return(yout);
}

void ss_splintxdv(double *vx, double *vy, double *x, double *y, double*g, Long m, Long n)
{ static double yout;
  Long i,j;
  double xl,xr,yl,yr,gl,gr,h;
  double xi,yp;
  double z1,z2,z3;

  j = 0;
  for(i=0; i<m; i++){
     xi = vx[i];
     while((xi>x[j])&&(j<(n-1))) j++;
     if(xi<x[j]) j--;

     if(j<0){
        h    = x[1]-x[0];
        yout = (y[1]-y[0])/h - g[1]*h/6;
     }
     else if(j>=(n-1)){
        h    = x[n-1]-x[n-2];
        yout = (y[n-1]-y[n-2])/h + g[n-2]*h/6;
     }
     else{

        xl = x[j  ];
        xr = x[j+1];
        yl = y[j  ];
        yr = y[j+1];
        gl = g[j  ];
        gr = g[j+1];
        h  = xr-xl ;

        z1  = yr-yl;

        z2  = ( xr-2*xi+xl)*h;
        z2 += ( 2*xi*xr - 3*xi*xi - 2*xl*xr + 4*xi*xl - xl*xl);
        z2 *= (gr/6);

        z3  = ( xr-2*xi+xl)*h;
        z3 += (-2*xi*xl + 3*xi*xi + 2*xl*xr - 4*xi*xr + xr*xr);
        z3 *= (gl/6);

        yout = (z1-z2-z3)/h;

     }
     vy[i] = yout;
  }

}

void osc_coefficients(fn,Q,dt,p0,p1,q1,q2)
double fn,Q,dt;
double *p0,*p1,*q1,*q2;
{ double w,a,b;

  w  = pi2*fn;
  if (Q>0){
     a   = sqrt(4.0*Q*Q-1);
     *p0 = w*dt/Q;
     b   = a*(*p0)/2.0;
     *p1 = (*p0)*exp(-(*p0)/2.0)*(((2.0*Q*Q-1.0)*sin(b)/a)-cos(b));
     *q1 = 2.0*exp(-(*p0)/2.0)*cos(b);
     *q2 = -exp(-(*p0));
  }
  else{
     *p0 = 0.0;
     *p1 = sin(w*dt)*w*dt;
     *q1 = cos(w*dt)*2.0;
     *q2 = -1.0;
  }
}

/*h#f*/ void sgnlosctrack()
/*h# Single degree of freedom damped oscillator, suitable for a relative
  h# response spectrum calculation.  If more response points are requested
  h# than are available in the input time history, a residual response is
  h# calculated. This is accomplished by forcing the oscillator with a
  h# constant (dc) input level.
  h# 
  h# The dc input level is not automatically set to zero. It is set equal
  h# to the average of the last "nri" points of the input time history. If
  h# "nri" is entered as zero, then the dc input level is set to 0.0.*/

{ SignalP si;
  VectorP vf;
  DoubleP ti,vx,vy;
  double  fn,Q,t1;
  double  xstart,xi,w,dt,a,b,x0,x1;
  double  p0,p1,q1,q2,r1,r2,r;
  double  time1,time2,time3;
  double  freq1,freq2,fmin,fmax,smooth;
  double  xa,xb,xc,ya,yb,yc;
  double  ca,cb,cc,cd,ce,cf;
  Long    i,k,n,ni,nri;
  int     first;

  if (AssertStack(6,doreal,doreal,doreal,doreal,dosignal,dovector))
     StackError("signal","osctrack");

  get(&vf);     pop(); /*h#i(vector:vf)Signal to receive the response      */
  get(&si);     pop(); /*h#i(signal:si)Input time history                  */
  get(&Q);      pop(); /*h#i(double:Q)Quality factor (damping)            */
  get(&fmax);   pop(); /*h#i(double:fmax)Upper prefilter frequency*/
  get(&fmin);   pop(); /*h#i(double:fmin)Lower prefilter frequency*/
  get(&smooth); pop(); /*h#i(double:smooth)Smoothing parameter*/

  fn = (fmin+fmax)/2.0;

  ni = si->np;
  t1 = si->t1;
  dt = si->dt;
  vf->np = 0;
  if ((vf->np)>(vf->mp)) vf->np = vf->mp;
  ti    = si->data;
  vx    = vf->x;
  vy    = vf->y;

  osc_coefficients(fn,Q,dt,&p0,&p1,&q1,&q2);

  xstart  = *ti;
  r       = xstart*(p0+p1+q1+q2);
  x0 = x1 = r1 = r2 = r;

  k = 0;
  yc = r;
  yb = yc+1.0;
  ya = yb+1.0;
  time1 = time2 = time3 = t1;
  first=1;
  while(((ya>yb)||(yc>yb))&&(k<ni)){
     x1 = x0;
     x0 = *(ti+k);
     r  = p0*x0 + p1*x1 + q1*r1 + q2*r2;
     shiftxy;
     r2 = r1;
     r1 = r ;
     if((ya<=yb)&&(yc<=yb)){
        time1  = time2;
        time2  = time3;
        time3  = t1 + (k-1)*dt;
        time3 += dt*(ya-yc)/(2*(ya-2*yb+yc));
     }
     k++;
  }

  x1 = x0;
  x0 = *(ti+k);
  r  = p0*x0 + p1*x1 + q1*r1 + q2*r2;
  shiftxy;
  r2 = r1;
  r1 = r ;
  k++;

  while(((ya>yb)||(yc>yb))&&(k<ni)){
     x1 = x0;
     x0 = *(ti+k);
     r  = p0*x0 + p1*x1 + q1*r1 + q2*r2;
     shiftxy;
     r2 = r1;
     r1 = r ;
     if((ya<=yb)&&(yc<=yb)){
        time1  = time2;
        time2  = time3;
        time3  = t1 + (k-1)*dt;
        time3 += dt*(ya-yc)/(2*(ya-2*yb+yc));
     }
     k++;
  }

  freq1 = fn;
  for(i=k; i<ni; i++){
     x1 = x0;
     x0 = *(ti+i);
     r  = p0*x0 + p1*x1 + q1*r1 + q2*r2;
     shiftxy;
     r2 = r1;
     r1 = r ;
     if((ya<=yb)&&(yc<=yb)){
        time1  = time2;
        time2  = time3;
        time3  = t1 + (i-1)*dt;
        time3 += dt*(ya-yc)/(2*(ya-2*yb+yc));

        freq2 = 2.0/(time3-time1);
        if(freq2>fmax) freq2 = fmax;
        if(freq2<fmin) freq2 = fmin;
        freq1 += smooth * (freq2-freq1);
        *vx++ = time2;
        *vy++ = freq1;
        if(vf->np < vf->mp) (vf->np)++;

        osc_coefficients(freq1,Q,dt,&p0,&p1,&q1,&q2);
     }
  }
  Result(dovector,vf); /*h#=(vector:vf)*/
}

/*h#f*/ void sgnladaptivefilter()
/*h# This implements a FIR filter by performing a convolution with the
  h# provided impulse response function (filter coefficients). A set of
  h# filter coefficients are provided in a matrix. The location of a
  h# particular impulse response function is indexed with a frequency
  h# schedule.*/

{ SignalP  xin,xout,xfs;
  OMatrixP m;
  double   T1,Dt,t,mf1,mdf;
  double  *mp,*mpa,*mpb,*xpi,*xpo,*xpfs,*xp,*xptr;
  Long     nt,nr,nc,ia,ib,i,j,ifreq;
  double   a,b,toffset,freq,suma,sumb,ffreq;

  if (AssertStack(6,doreal,doreal,doomatrix,dosignal,dosignal,dosignal))
     StackError("signal","adaptivefilter");

  get(&xout);   pop(); /*h#i(signal:xout) Filtered data                     */
  get(&xin);    pop(); /*h#i(signal:xin) Input data                         */
  get(&xfs);    pop(); /*h#i(signal:xf) Frequency schedule)                 */
  get(&m);      pop(); /*h#i(matrix:m) Matrix of impulse response functions.*/
  get(&mdf);    pop(); /*h#i(real:mdf) Matrix frequencies: delta f          */
  get(&mf1);    pop(); /*h#i(real:mf1) Matrix frequencies: starting freq    */

  nt   = xin->np;
  T1   = xin->t1;
  Dt   = xin->dt;
  xpi  = xin->data;
  xpo  = xout->data;
  xpfs = xfs->data;
  mp   = m->data;

  nr  = m->nr;
  nc  = m->nc;

  toffset = nr*Dt/2.0;

  t  = T1 + toffset;
  for(i=0; i<(nt-nr); i++){

     ifreq =  (t-xfs->t1)/xfs->dt;
     ffreq = ((t-xfs->t1)/xfs->dt) - ifreq;
     freq  = xpfs[ifreq] + ffreq*(xpfs[ifreq+1]-xpfs[ifreq]);

     ia    = (freq-mf1)/mdf;
     b     = (freq-mf1)/mdf - ia;
     a     = 1-b;

     if(ia<0)       ia = 0;
     if(ia>=(nc-1)) ia = nc-1;

     mpa = mp  + ia*nr;
     mpb = mpa + nr;

     suma = sumb = 0.0;
     xp = xpi;
     for(j=0; j<nr; j++){
        suma += (*mpa++)*(*xp);
        sumb += (*mpb++)*(*xp++);
     }
     *xpo = a*suma + b*sumb;

     xpo++;
     xpi++;
     t += Dt;
  }
  xout->t1 = T1 + toffset;
  xout->dt = Dt;
  xout->np = nt - nr;

  Result(dosignal,xout); /*h#=(signal:xout)*/
}
