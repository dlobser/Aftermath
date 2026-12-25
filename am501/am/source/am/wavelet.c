/***************************************
 Copyright 2015, by Greg Lobser as an
 unpublished work. All rights reserved.
 ***************************************/

#include <stdio.h>
#include <math.h>
#include "ClassRoot.h"
#include "wavelet.h"
#include "amtypes.h"

typedef struct {
  int ncof,ioff,joff;
  double *cc, *cr;
} wavefilt;

wavefilt wfilt;

void (*wtstep)() = daub4;

void wt1(a,n,isign)
double *a;
Long    n;
int     isign;
{ Long nn;
  if(n<4) return;
  if(isign>=0){
     for(nn=n; nn>=4; nn>>=1){
        wtstep(a,nn,isign);
     }
  }
  else{
     for(nn=4; nn<=n; nn<<=1){
        wtstep(a,nn,isign);
     }
  }
}

#define c0  0.4829629131445341
#define c1  0.8365163037378079
#define c2  0.2241438680420134
#define c3 -0.1294095225512604

void daub4(a,n,isign)
double *a;
Long    n;
int     isign;
{ double *wksp;
  Long nh,nh1,i,j;

  if(n<4) return;
  wksp = vector(1,n);
  nh1 =(nh=n >> 1)+1;
  if(isign >= 0){
     for(i=1,j=1; j<=n-3; j+=2,i++){
        wksp[i]    = c0*a[j] + c1*a[j+1] + c2*a[j+2] + c3*a[j+3];
        wksp[i+nh] = c3*a[j] - c2*a[j+1] + c1*a[j+2] - c0*a[j+3];
     }
     wksp[i]    = c0*a[n-1] + c1*a[n] + c2*a[1] + c3*a[2];
     wksp[i+nh] = c3*a[n-1] - c2*a[n] + c1*a[1] - c0*a[2];
  }
  else{
     wksp[1] = c2*a[nh] + c1*a[n] + c0*a[1] + c3*a[nh1];
     wksp[2] = c3*a[nh] - c0*a[n] + c1*a[1] - c2*a[nh1];
     for(i=1,j=3; i<nh; i++){
        wksp[j++] = c2*a[i] + c1*a[i+nh] + c0*a[i+1] + c3*a[i+nh1];
        wksp[j++] = c3*a[i] - c0*a[i+nh] + c1*a[i+1] - c2*a[i+nh1];
     }
  }
  for(i=1; i<=n; i++) a[i] = wksp[i];
  free_vector(wksp,1,n);
}

void pwtset(n)
int n;
{ Long k;
  double sig = -1.0;
  static double c4[5]   = {  0.0000000000000000,
                             0.4829629131445341,
                             0.8365163037378079,
                             0.2241438680420134,
                            -0.1294095225512604  };

  static double c12[13] = {  0.000000000000,
                             0.111540743350,
                             0.494623890398,
                             0.751133908021,
                             0.315250351709,
                            -0.226264693965,
                            -0.129766867567,
                             0.097501605587,
                             0.027522865530,
                            -0.031582039318,
                             0.000553842201,
                             0.004777257511,
                            -0.001077301085  };

  static double c20[21] = {  0.000000000000,
                             0.026670057901,
                             0.188176800078,
                             0.527201188932,
                             0.688459039454,
                             0.281172343661,
                            -0.249846424327,
                            -0.195946274377,
                             0.127369340336,
                             0.093057364604,
                            -0.071394147166,
                            -0.029457536822,
                             0.033212674059,
                             0.003606553567,
                            -0.010733175483,
                             0.001395351747,
                             0.001992405295,
                            -0.000685856695,
                            -0.000116466855,
                             0.000093588670,
                            -0.000013264203  };

  static double c4r[5],c12r[13],c20r[21];

  wfilt.ncof=n;
  if(n==4){
     wfilt.cc=c4;
     wfilt.cr=c4r;
  }
  else if(n==12){
     wfilt.cc=c12;
     wfilt.cr=c12r;
  }
  else if(n==20){
     wfilt.cc=c20;
     wfilt.cr=c20r;
  }
  else{
     printf("Unimplemented value n in pwtset.\n");
     dostop();
     return;
  }

  for(k=1; k<=n; k++){
     wfilt.cr[wfilt.ncof+1-k] = sig*wfilt.cc[k];
     sig = -sig;
  }
  wfilt.ioff = wfilt.joff = -(n>>1);
}

void pwt(a,n,isign)
double a[];
Long   n;
int    isign;
{ double ai,ai1,*wksp;
  ULong i,ii,j,jf,jr,k,n1,ni,nj,nh,nmod;

  if(n<4) return;
  wksp = vector(1,n);
  nmod = wfilt.ncof*n;
  n1 = n-1;
  nh = n>>1;
  for(j=1; j<=n; j++) wksp[j]=0.0;
  if(isign >= 0){
     for(ii=1,i=1; i<=n; i+=2,ii++){
        ni = i + nmod + wfilt.ioff;
        nj = i + nmod + wfilt.joff;
        for(k=1; k<=wfilt.ncof; k++){
           jf = n1&(ni+k);
           jr = n1&(nj+k);
           wksp[ii]    += wfilt.cc[k] * a[jf+1];
           wksp[ii+nh] += wfilt.cr[k] * a[jr+1];
        }
     }
  }
  else{
     for(ii=1,i=1; i<=n; i+=2,ii++){
        ai=a[ii];
        ai1 = a[ii+nh];
        ni = i+nmod+wfilt.ioff;
        nj = i+nmod+wfilt.joff;
        for(k=1; k<=wfilt.ncof; k++){
           jf = (n1&(ni+k))+1;
           jr = (n1&(nj+k))+1;
           wksp[jf] += wfilt.cc[k]*ai;
           wksp[jr] += wfilt.cr[k]*ai1;
        }
     }
  }
  for(j=1; j<=n; j++) a[j] = wksp[j];
  free_vector(wksp,1,n);
}
