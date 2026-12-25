/***************************************
 Copyright 2015, by Greg Lobser as an
 unpublished work. All rights reserved.
 ***************************************/

#include <stdio.h>
#include <memory.h>
#include <math.h>
#include "errormsg.h"
#include "global.h"
#include "ClassReal.h"
#include "ClassInt.h"
#include "ClassSignal.h"
#include "ClassString.h"
#include "ClassRoot.h"
#include "ClassP.h"

/*
 * Zero pad a signal.
 */
void pad(tfp,np,nu)
DoubleP tfp;
Long   np,nu;
{ Long i,j,np2,npp,npnew;
  npnew = pow2(nu);
  np2   = np/2;
  npp   = npnew-np+np2;
  for (i=np2; i<np; i++){
     j = npnew-np+i;
     *(tfp+j) = *(tfp+i);
  }
  for (i=np2; i<npp; i++) *(tfp+i) = 0.0;
}

/* 
 * Construct bandpass filter transfer function.  Transition point = 0.5
 */
/*h#f*/ void sgnlxfer()
/*h# Build a transfer function for the Aftermath filter. There is a single
  h# intermediate transition point of 0.5. If the filter cutoff frequency
  h# falls between discrete frequencies defined by the FFT, then the
  h# transition point is shifted (rounded off) to the closest discrete
  h# frequency. */
{ SignalP tf;
  DoubleP tfp;
  double f1,f2,df,dt,pass,sr;
  Long   i,mp,np1,np2,nu1,nu2,g1,g2;

  if (AssertStack(6,doreal,doreal,doint,doint,doreal,dosignal,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL)) StackError("signal","xfer");

  get(&tf);  pop(); /*h#i(signal:tf)Output signal to hold transfer function*/
  get(&sr);  pop(); /*h#i(real:sr)sampling rate                            */
  get(&nu2); pop(); /*h#i(int:nu2)s**nu2 ==> size of large filter window   */
  get(&nu1); pop(); /*h#i(int:nu1)s**nu1 ==> size of small filter window   */
  get(&f2);  pop(); /*h#i(real:f2)Upper frequency cutoff                   */
  get(&f1);  pop(); /*h#i(real:f1)Lower frequency cutoff                   */


  tfp = tf->data;
  mp  = tf->mp;
  np1 = pow2(nu1);
  np2 = pow2(nu2);
  dt  = 1./sr;
  df  = 1./(np1*dt);
  if (np2<=mp){
     tf->type |= 1;
     tf->np    = np2;
     tf->t1    = 0.0;
     tf->dt    = 1./(np2*dt);
     pass      = pow2(nu2-nu1);
     g1  = (Long)(2.0*nint(f1/df)); g1=max(g1,0);
     g2  = (Long)(2.0*nint(f2/df)); g2=min(g2,np1);
     for (i=0;  i<g1;  i+=2){ *tfp=0.0;  tfp++; *tfp=0.0; tfp++; }
     for (i=g1; i<g2;  i+=2){ *tfp=pass; tfp++; *tfp=0.0; tfp++; }
     for (i=g2; i<np1; i+=2){ *tfp=0.0;  tfp++; *tfp=0.0; tfp++; }
     tfp = tf->data;
     if (g1>0  ) *(tfp+g1)=pass/2.;
     if (g2<np1) *(tfp+g2)=pass/2.; else *(tfp+1)=pass;

     realfft(tfp-1,np1/2,-1);
     pad(tfp,np1,nu2);
     realfft(tfp-1,np2/2,1);
     Result(dosignal,tf); /*h#=(signal:tf)*/
  }
  else{
     printa("Xfer failed - wrong input parameters");
     dostop(); return;
  }
}

/* 
 * Construct bandpass filter transfer function.  Transition point = 0.5
 */
/*h#f*/ void sgnlxfer2()
/*h# Build a transfer function for the Aftermath filter. There is a single
  h# intermediate transition point of 0.5. If the filter cutoff frequency
  h# falls between discrete frequencies defined by the FFT, then the
  h# transition point is shared via a convex combination between adjacent
  h# discrete frequencies. */
{ SignalP tf;
  DoubleP tfp;
  double f1,f2,df,dt,pass,sr;
  double fi,r,pass1,pass2;
  Long   i,mp,np1,np2,nu1,nu2,g1,g2;

  if (AssertStack(6,doreal,doreal,doint,doint,doreal,dosignal,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL)) StackError("signal","xfer");

  get(&tf);  pop(); /*h#i(signal:tf)Output signal to hold transfer function*/
  get(&sr);  pop(); /*h#i(real:sr)sampling rate                            */
  get(&nu2); pop(); /*h#i(int:nu2)s**nu2 ==> size of large filter window   */
  get(&nu1); pop(); /*h#i(int:nu1)s**nu1 ==> size of small filter window   */
  get(&f2);  pop(); /*h#i(real:f2)Upper frequency cutoff                   */
  get(&f1);  pop(); /*h#i(real:f1)Lower frequency cutoff                   */


  tfp = tf->data;
  mp  = tf->mp;
  np1 = pow2(nu1);
  np2 = pow2(nu2);
  dt  = 1./sr;
  df  = 1./(np1*dt);
  if (np2<=mp){
     tf->type |= 1;
     tf->np    = np2;
     tf->t1    = 0.0;
     tf->dt    = 1./(np2*dt);
     pass      = pow2(nu2-nu1);
     g1 = (Long)(f1/df); g1*=2; g1=max(g1,0  );
     g2 = (Long)(f2/df); g2*=2; g2=min(g2,np1);
     for (i=0;  i<g1;  i+=2){ *tfp=0.0;  tfp++; *tfp=0.0; tfp++; }
     for (i=g1; i<g2;  i+=2){ *tfp=pass; tfp++; *tfp=0.0; tfp++; }
     for (i=g2; i<np1; i+=2){ *tfp=0.0;  tfp++; *tfp=0.0; tfp++; }
     tfp = tf->data;
     if(g2>=np1) *(tfp+1)=pass;
     if (g1>0  ){
        fi = g1*df/2.0;
        r  = (f1-fi)/df;
        pass1 = pass*(1.0-r)/2.0;
        pass2 = pass*(2.0-r)/2.0;
        *(tfp+g1  ) = pass1;
        *(tfp+g1+2) = pass2;
     }

     if (g2<np1){
        fi = g2*df/2.0;
        r  = (f2-fi)/df;
        pass1 = pass*((r+1)/2.0);
        pass2 = pass*(r/2.0);
        *(tfp+g2  ) = pass1;
        *(tfp+g2+2) = pass2;
     }

     realfft(tfp-1,np1/2,-1);
     pad(tfp,np1,nu2);
     realfft(tfp-1,np2/2,1);
     Result(dosignal,tf); /*h#=(signal:tf)*/
  }
  else{
     printa("Xfer failed - wrong input parameters");
     dostop(); return;
  }
}

/* 
 * Construct bandpass filter Impulse Response function.
 */
/*h#f*/ void sgnlirf()
/*h# This command is waiting for further documentation.*/
{ SignalP tf;
  DoubleP tfp;
  double  f1,f2,df,dt,pass,sr;
  Long    i,mp,np,nu,g1,g2;

  if (AssertStack(5,doreal,doreal,doint,doreal,dosignal,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL))
     StackError("signal","irf");

  get(&tf);  pop(); /* Output signal to hold transfer function  */
  get(&sr);  pop(); /* sampling rate                            */
  get(&nu);  pop(); /* s**nu2 ==> size of large filter window   */
  get(&f2);  pop(); /* Upper frequency cutoff                   */
  get(&f1);  pop(); /* Lower frequency cutoff                   */

  tfp = tf->data;
  mp  = tf->mp;
  np  = pow2(nu);
  dt  = 1./sr;
  df  = 1./(np*dt);
  if (np<=mp){
     tf->type  = 0;
     tf->np    = np;
     tf->t1    = 0.0;
     tf->dt    = dt;
/*   pass      = pow2(nu2-nu1); */
     pass      = df;
     g1  = 2*nint(f1/df); g1=max(g1,0);
     g2  = 2*nint(f2/df); g2=min(g2,np);
     for (i=0;  i<g1;  i+=2){ *tfp=0.0;   tfp++; *tfp=0.0; tfp++; }
     for (i=g1; i<g2;  i+=2){ *tfp=pass;  tfp++; *tfp=0.0; tfp++; }
     for (i=g2; i<np;  i+=2){ *tfp=0.0;   tfp++; *tfp=0.0; tfp++; }
     tfp = tf->data;
     if (g1>0)  *(tfp+g1)=pass/2.;
     if (g2<np) *(tfp+g2)=pass/2.;
     realfft(tfp-1,np/2,-1);
     Result(dosignal,tf); /*h#=(signal:tf)*/
  }
  else{
     printa("irffailed - wrong input parameters");
     dostop(); return;
  }
}

/*h#f*/ void sgnlfilter()
/*h# Apply a band pass filter to a signal. This accomplishes in the
  h# frequency domain the equivalent of performing a convolution of the
  h# signal with an impulse response function (IRF). The size of the IRF is
  h# determined by nu1. Because this function is implemented with the FFT,
  h# nu1 is an exponent of two (i.e. nu1=5 means that the IRF size is
  h# 32). Basically, the larger the window size, the sharper the filter. So
  h# that the IRF does not overlap the discontinuity at the end of the
  h# signal, it is padded with zeroes. The parameter nu2 determines the
  h# size of the "larger" window which contains the IRF plus the
  h# zeroes. This is generally set to nu2=nu1+1.*/

{ SignalP b,tf,x,y;
  DoubleP xp,yp,tp,bp;
  Long i,j,np1,np2,nu1,nu2,offset,nblok,sizeblok;
  Long tnp,tnp2,xdelta;
  double  re,im;

  if (AssertStack(6,doint,doint,dosignal,dosignal,dosignal,dosignal,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL))
     StackError("signal","filter");

  get(&y);   pop(); /*h#i(signal:y)  Signal to receive filtered data          */
  get(&x);   pop(); /*h#i(signal:x)  Time history data                        */
  get(&tf);  pop(); /*h#i(signal:tf) Filter transfer function                 */
  get(&b);   pop(); /*h#i(signal:b)  buffer workspace                         */
  get(&nu2); pop(); /*h#i(int:nu2)   2**nu2 ==> size of large filter window   */
  get(&nu1); pop(); /*h#i(int:nu1)   2**nu1 ==> size of small filter window   */

  np1 = pow2(nu1);
  np2 = pow2(nu2);
  offset = np1/2;
  sizeblok = np2-np1;

  xp = x->data;
  yp = y->data;
  tp = tf->data;
  bp = b->data;

  tnp2 = (tf->np);
  tnp  = tnp2/2;
    
  nblok = ((x->np)-np1)/sizeblok;
 
  for (i=0; i<nblok; i++){
     memcpy(bp,xp,tnp2*sizeof(*xp));
     realfft(bp-1,tnp,1);
     *bp     *= *tp;
     *(bp+1) *= *(tp+1);
     for (j=2; j<tnp2; j+=2){
        re = *(bp+j); im = *(bp+j+1);
        *(bp+j)   = ((re**(tp+j))-(im**(tp+j+1)));
        *(bp+j+1) = ((im**(tp+j))+(re**(tp+j+1)));
     }
     realfft(bp-1,tnp,-1);
     memcpy(yp,bp+offset,sizeblok*sizeof(*bp));
     xp+=sizeblok;
     yp+=sizeblok;
  }
  xdelta = (x->np) - (nblok*(np2-np1)) - (2*offset);
  if (xdelta>0){
     xp-=sizeblok;
     yp-=sizeblok;
     xp+=xdelta;
     yp+=xdelta;
     memcpy(bp,xp,tnp2*sizeof(*xp));
     realfft(bp-1,tnp,1);
     *bp     *= *tp;
     *(bp+1) *= *(tp+1);
     for (j=2; j<tnp2; j+=2){
        re = *(bp+j); im = *(bp+j+1);
        *(bp+j)   = ((re**(tp+j))-(im**(tp+j+1)));
        *(bp+j+1) = ((im**(tp+j))+(re**(tp+j+1)));
     }
     realfft(bp-1,tnp,-1);
     memcpy(yp,bp+offset,sizeblok*sizeof(*bp));
  }
  y->type = 0;
  y->dt   = x->dt;
  y->t1   = x->t1 + (offset*(x->dt));
  y->np   = (nblok*(np2-np1))+xdelta;
  Result(dosignal,y); /* h#=(signal:y)Result*/
}

