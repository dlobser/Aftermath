/***************************************
 Copyright 2015, by Greg Lobser as an
 unpublished work. All rights reserved.
 ***************************************/

#include <stdio.h>
#include <stdlib.h>
// #include <malloc.h>
#include <memory.h>
#include <math.h>
#include <fcntl.h>
#include <ctype.h>
#include "errormsg.h"
#include "global.h"
#include "ClassVectorP.h"
#include "ClassSignal.h"
#include "ClassRoot.h"
#include "amtypes.h"

/*h#f*/ void vctorinterpxy()
/*h# A piecewise linear function is defined by connecting each point in
  h# vector (v1) with a straight line. The y-values of vector v2 are then
  h# obtained by evaluating the function for each x-value in v2 If any of
  h# the x-values in v2 times fall outside the range defined in the vector
  h# v1, then these are calculated by extrapolation from the points at the
  h# appropriate end of the vector.*/

{ VectorP v1,v2;
  DoubleP xp1,xp2,xp3,yp1,yp2,yp3,xplast;
  double  x,y,x1,y1,x2,y2;
  double  x1min,x2min,ymin;
  Long    i,np1,np2;
  
  if (AssertStack(2,dovector,dovector,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL)) StackError("vector","interpxy");
  
  get(&v2); pop(); /*h#i(signal:v2)Vector with its x-values defined.*/
  get(&v1); pop(); /*h#i(vector:v1)Vector containing the interpolation data.*/

  xp1 = v1->x; xp2 = xp1+1;
  yp1 = v1->y; yp2 = yp1+1;
  np1 = v1->np;
  xp3 = v2->x;
  yp3 = v2->y;
  np2 = v2->np;

  x1min = x1 = *xp1++;
  ymin  = y1 = *yp1++;
  for(i=1; i<np1; i++){
     x2 = *xp1++;
     y2 = *yp1++;
     if(x1>x2){
        printm("Vector v1 must be in nondecreasing order.");
        push(dovector,v1);
        Resultp(dovector,v2);
        dostop(); return;
     }
     if(x2<x1min) x1min=x2;
     if(y2<ymin ) ymin =y2;
     x1 = x2;
  }
  x2min = x1 = *xp3++;
  for(i=1; i<np2; i++){
     x2 = *xp3++;
     if(x1>x2){
        printm("Vector v2 must be in nondecreasing order.");
        push(dovector,v1);
        Resultp(dovector,v2);
        dostop(); return;
     }
     if(x2<x2min) x2min=x2;
     x1 = x2;
  }

  xp1 = v1->x;
  yp1 = v1->y;
  xp3 = v2->x;

  xplast = xp1 + v1->np - 1;
  for(i=0; i<np2; i++){
    x = *xp3;
    while(((*xp2<x)&&(xp2<xplast))||(*xp1 == *xp2)) { 
      xp2++; yp2++; 
      xp1++; yp1++;
    }
    x1 = *xp1;  y1 = *yp1;
    x2 = *xp2;  y2 = *yp2;
    y  = y1 + ((x-x1)*(y2-y1)/(x2-x1));

    *yp3 = y;
    xp3++;
    yp3++;
  }
  Result(dovector,v2); /*h#=(vector:v2)*/
}

/*h#f*/ void vctorinterpxY()
/*h# A piecewise linear-log function is defined by connecting each point in
  h# vector (v1) with a straight line. The y-values of vector v2 are then
  h# obtained by evaluating the function for each x-value in v2 If any of
  h# the x-values in v2 times fall outside the range defined in the vector
  h# v1, then these are calculated by extrapolation from the points at the
  h# appropriate end of the vector.*/

{ VectorP v1,v2;
  DoubleP xp1,xp2,xp3,yp1,yp2,yp3,xplast;
  double  x,y,x1,y1,x2,y2;
  double  x1min,x2min,ymin;
  Long    i,np1,np2;
  
  if (AssertStack(2,dovector,dovector,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL)) StackError("vector","interpxy");
  
  get(&v2); pop(); /*h#i(signal:v2)Vector with its x-values defined.*/
  get(&v1); pop(); /*h#i(vector:v1)Vector containing the interpolation data.*/

  xp1 = v1->x; xp2 = xp1+1;
  yp1 = v1->y; yp2 = yp1+1;
  np1 = v1->np;
  xp3 = v2->x;
  yp3 = v2->y;
  np2 = v2->np;

  x1min = x1 = *xp1++;
  ymin  = y1 = *yp1++;
  for(i=1; i<np1; i++){
     x2 = *xp1++;
     y2 = *yp1++;
     if(x1>x2){
        printm("Vector v1 must be in nondecreasing order.");
        push(dovector,v1);
        Resultp(dovector,v2);
        dostop(); return;
     }
     if(x2<x1min) x1min=x2;
     if(y2<ymin ) ymin =y2;
     x1 = x2;
  }
  x2min = x1 = *xp3++;
  for(i=1; i<np2; i++){
     x2 = *xp3++;
     if(x1>x2){
        printm("Vector v2 must be in nondecreasing order.");
        push(dovector,v1);
        Resultp(dovector,v2);
        dostop(); return;
     }
     if(x2<x2min) x2min=x2;
     x1 = x2;
  }
  if(ymin<=0.0){
     printm("The vector v1 y-values must be positive.");
     push(dovector,v1);
     Resultp(dovector,v2);
     dostop(); return;
  }

  xp1 = v1->x;
  yp1 = v1->y;
  xp3 = v2->x;

  xplast = xp1 + v1->np - 1;
  for(i=0; i<np2; i++){
    x = *xp3;
    while(((*xp2<x)&&(xp2<xplast))||(*xp1 == *xp2)) { 
      xp2++; yp2++; 
      xp1++; yp1++;
    }
    x1 = *xp1;  y1 = log(*yp1);
    x2 = *xp2;  y2 = log(*yp2);
    y  = y1 + ((x-x1)*(y2-y1)/(x2-x1));

    *yp3 = exp(y);
    xp3++;
    yp3++;
  }
  Result(dovector,v2); /*h#=(vector:v2)*/
}

/*h#f*/ void vctorinterpXy()
/*h# A piecewise log-linear function is defined by connecting each point in
  h# vector (v1) with a straight line. The y-values of vector v2 are then
  h# obtained by evaluating the function for each x-value in v2 If any of
  h# the x-values in v2 times fall outside the range defined in the vector
  h# v1, then these are calculated by extrapolation from the points at the
  h# appropriate end of the vector.*/

{ VectorP v1,v2;
  DoubleP xp1,xp2,xp3,yp1,yp2,yp3,xplast;
  double  x,y,x1,y1,x2,y2;
  double  x1min,x2min,ymin;
  Long    i,np1,np2;
  
  if (AssertStack(2,dovector,dovector,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL)) StackError("vector","interpxy");
  
  get(&v2); pop(); /*h#i(signal:v2)Vector with its x-values defined.*/
  get(&v1); pop(); /*h#i(vector:v1)Vector containing the interpolation data.*/

  xp1 = v1->x; xp2 = xp1+1;
  yp1 = v1->y; yp2 = yp1+1;
  np1 = v1->np;
  xp3 = v2->x;
  yp3 = v2->y;
  np2 = v2->np;

  x1min = x1 = *xp1++;
  ymin  = y1 = *yp1++;
  for(i=1; i<np1; i++){
     x2 = *xp1++;
     y2 = *yp1++;
     if(x1>x2){
        printm("Vector v1 must be in nondecreasing order.");
        push(dovector,v1);
        Resultp(dovector,v2);
        dostop(); return;
     }
     if(x2<x1min) x1min=x2;
     if(y2<ymin ) ymin =y2;
     x1 = x2;
  }
  x2min = x1 = *xp3++;
  for(i=1; i<np2; i++){
     x2 = *xp3++;
     if(x1>x2){
        printm("Vector v2 must be in nondecreasing order.");
        push(dovector,v1);
        Resultp(dovector,v2);
        dostop(); return;
     }
     if(x2<x2min) x2min=x2;
     x1 = x2;
  }
  if((x1min<=0.0)||(x2min<=0.0)){
     printm("The vector v1&v2 x-values must all be positive.");
     push(dovector,v1);
     Resultp(dovector,v2);
     dostop(); return;
  }

  xp1 = v1->x;
  yp1 = v1->y;
  xp3 = v2->x;

  xplast = xp1 + v1->np - 1;
  for(i=0; i<np2; i++){
    x = *xp3;
    while(((*xp2<x)&&(xp2<xplast))||(*xp1 == *xp2)) { 
      xp2++; yp2++; 
      xp1++; yp1++;
    }
    x1 = log(*xp1);  y1 = *yp1;
    x2 = log(*xp2);  y2 = *yp2;
    y  = y1 + ((log(x)-x1)*(y2-y1)/(x2-x1));

    *yp3 = y;
    xp3++;
    yp3++;
  }
  Result(dovector,v2); /*h#=(vector:v2)*/
}

/*h#f*/ void vctorinterpXY()
/*h# A piecewise log-log function is defined by connecting each point in
  h# vector (v1) with a straight line. The y-values of vector v2 are then
  h# obtained by evaluating the function for each x-value in v2 If any of
  h# the x-values in v2 times fall outside the range defined in the vector
  h# v1, then these are calculated by extrapolation from the points at the
  h# appropriate end of the vector.*/

{ VectorP v1,v2;
  DoubleP xp1,xp2,xp3,yp1,yp2,yp3,xplast;
  double  x,y,x1,y1,x2,y2;
  double  x1min,x2min,ymin;
  Long    i,np1,np2;
  
  if (AssertStack(2,dovector,dovector,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL)) StackError("vector","interpxy");
  
  get(&v2); pop(); /*h#i(signal:v2)Vector with its x-values defined.*/
  get(&v1); pop(); /*h#i(vector:v1)Vector containing the interpolation data.*/

  xp1 = v1->x; xp2 = xp1+1;
  yp1 = v1->y; yp2 = yp1+1;
  np1 = v1->np;
  xp3 = v2->x;
  yp3 = v2->y;
  np2 = v2->np;

  x1min = x1 = *xp1++;
  ymin  = y1 = *yp1++;
  for(i=1; i<np1; i++){
     x2 = *xp1++;
     y2 = *yp1++;
     if(x1>x2){
        printm("Vector v1 must be in nondecreasing order.");
        push(dovector,v1);
        Resultp(dovector,v2);
        dostop(); return;
     }
     if(x2<x1min) x1min=x2;
     if(y2<ymin ) ymin =y2;
     x1 = x2;
  }
  x2min = x1 = *xp3++;
  for(i=1; i<np2; i++){
     x2 = *xp3++;
     if(x1>x2){
        printm("Vector v2 must be in nondecreasing order.");
        push(dovector,v1);
        Resultp(dovector,v2);
        dostop(); return;
     }
     if(x2<x2min) x2min=x2;
     x1 = x2;
  }
  if((x1min<=0.0)||(x2min<=0.0)||(ymin<=0.0)){
     printm("The vector v1&v2 x-values and v1 y-values must all be positive.");
     push(dovector,v1);
     Resultp(dovector,v2);
     dostop(); return;
  }

  xp1 = v1->x;
  yp1 = v1->y;
  xp3 = v2->x;

  xplast = xp1 + v1->np - 1;
  for(i=0; i<np2; i++){
    x = *xp3;
    while(((*xp2<x)&&(xp2<xplast))||(*xp1 == *xp2)) { 
      xp2++; yp2++; 
      xp1++; yp1++;
    }
    x1 = log(*xp1);  y1 = log(*yp1);
    x2 = log(*xp2);  y2 = log(*yp2);
    y  = y1 + ((log(x)-x1)*(y2-y1)/(x2-x1));

    *yp3 = exp(y);
    xp3++;
    yp3++;
  }
  Result(dovector,v2); /*h#=(vector:v2)*/
}

/*h#f*/ void vctorcwpsdbands()
/*h# This command is waiting for further documentation.*/
{ SignalP s;
  VectorP v;
  DoubleP sptr;
  double  fmax;
  double  fa,fb,fdel,fdel2;
  Long    b1,b2,i,i1,i2,k,np;
  int     done;
  double  bandlvl,df,df1,df2,eps,f1,f2,freq,psd1,psd2,T1;

  if (AssertStack(5,doreal,doreal,doreal,dosignal,dovector,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL)) StackError("vector","cwpsdbands");

  get(&v);    pop(); /*h#i(vector:v)*/
  get(&s);    pop(); /*h#i(signal:s)*/
  get(&fdel); pop(); /*h#i(real:fdel)*/
  get(&fb);   pop(); /*h#i(real:fb)*/
  get(&fa);   pop(); /*h#i(real:fa)*/

  eps   = 0.0000000001;
  fdel2 = fdel/2.0;

  v->np = 0;
  df    = s->dt;
  T1    = s->t1;
  np    = s->np;
  sptr  = s->data;
  fmax  = df*(np-1);

  if(fb>(fmax-fdel2)) fb = fmax-fdel2;
  b1 = nint(fa/fdel); if(b1<1) b1 = 1;
  b2 = (Long)(fb/fdel); 

  for (i=b1; i<=b2; i++){
     bandlvl = 0.0;
     f2   = (i*fdel)-fdel2;
     done = 0;
     if (f2<fmax){
        while ((f2<((i*fdel)+fdel2))&&(f2<fmax)&&(!done)){
           f1=f2;
           k = (f1+eps)/df;
           f2 = df*(k+1);

           if (f2>((i*fdel)+fdel2)) { f2=((i*fdel)+fdel2); done=1; }
           if (f2>fmax) { f2=fmax;  done=1; }

           k    = (f1+eps)/df;
           df1  = f1 - (df*k);
           i1   = floor((f1-T1)/df);
           psd1 = (df1/df) 
                * (*(sptr+i1+1)- *(sptr+i1))+ *(sptr+i1);
    
           k    = (f2+eps)/df;
           df2  = f2 - (df*k);
           i2   = floor((f2-T1)/df);
           psd2 = (df2/df) 
                * (*(sptr+i2+1)- *(sptr+i2))+ *(sptr+i2);

           bandlvl = bandlvl + (.5 * (psd1+psd2)*(f2-f1));
           freq = i*fdel;
        }
        bandlvl /= fdel;
        vctoraddone(v,freq,bandlvl);
     }
  }
  Result(dovector,v); /*h#=(vector:v)*/
}

/*h#f*/ void vctordiv()
/*h# This command is waiting for further documentation.*/
{ VectorP a,b;
  DoubleP ayp,byp;
  Long    i,anp,bnp,np;
  double  r;

  if (AssertItem(1,2,doreal,dovector)) StackError("vector","/");

  get(&a); pop(); /*h#ia2b2(vector:a)*/

  anp = a->np;
  ayp = a->y;
  if (test(0,dovector)){
     get(&b); pop(); /*h#ia1(vector:b)*/
     bnp = b->np;
     byp = b->y;
     if (anp>bnp) np=bnp; else np=anp;
     vctorCompatible(b,a,np);
     for (i=0; i<anp; i++) { *ayp = (*byp++)/(*ayp); ayp++; }
     a->np = np;
     Result(dovector,a); /*h#oa1(vector:a)*/
  }
  else if (cnvreal(0,&r)){ /*h#i(b1(real:r)*/
     pop();
     for (i=0; i<np; i++)  *ayp++ /= r;
     Result(dovector,a); /*h#ob1(vector:a)*/
  }
}

/*h#f*/ void vctoredit()
/*h# This command is waiting for further documentation.*/
{ SignalP s;
  VectorP rejects;
  DoubleP t;
  double cm,t1,t2,tim,cutlo,cuthi;
  Long i,i1,i2,left,right;

  if (AssertStack(6,doreal,doreal,doreal,doreal,dosignal,dovector,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL)) StackError("vector","edit");

  get(&rejects); pop(); /*h#i(vector:rejects)*/
  get(&s);       pop(); /*h#i(signal:s)*/
  get(&cuthi);   pop(); /*h#i(real:cuthi)*/
  get(&cutlo);   pop(); /*h#i(real:cutlo)*/
  get(&t2);      pop(); /*h#i(real:t2)*/
  get(&t1);      pop(); /*h#i(real:t1)*/

  t  = s->data;
  i1 =     (t1-(s->t1))/(s->dt);
  i2 = 1 + (t2-(s->t1))/(s->dt);
  if (i1<0)   i1 = 0;
  if (i2<0)   i2 = 0;
  if (i1>=(s->np)) i1 = ((s->np)-1);
  if (i2>=(s->np)) i2 = ((s->np)-1);
  if (i1>i2)  i1 = i2;
  left = i1;

  do{
     while((left<i2)&&(((*(t+left)<cuthi))&&(*(t+left)>cutlo))) 
        left++;
     right=left;
     left--;
     while((right<i2)&&(((*(t+right)>cuthi))||(*(t+right)<cutlo)))
        right++;
/*
     if  (((*(t+left)<cuthi)&&(*(t+right)<cuthi))
        &&((*(t+left)>cutlo)&&(*(t+right)>cutlo)))
*/
        for(i=(left+1); i<right; i++){
           tim = (s->t1) + i*(s->dt);
           vctoraddone(rejects,tim,*(t+i));
           *(t+i) = (*(t+right)-(*(t+left)))
                  * ((double)(i-left)/(right-left))
                  + *(t+left);
        }
     left=right;
  } while(right<i2);
  Result(dosignal,s); /*h#=(signal:s)*/
}

/*h#f*/ void vctorenvelope()
/*h# This command is waiting for further documentation.*/
{ VectorP v,a;
  DoubleP vx,ax,vy,ay;
  Long   i,npv,npa;

  if (AssertStack(2,dovector,dovector,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL)) StackError("vector","envelope");

  get(&a); pop(); /*h#i(vector:a)*/
  get(&v); pop(); /*h#i(vector:v)*/

  npa = a->np;
  npv = v->np;
  vx  = v->x;
  vy  = v->y;
  ax  = a->x;
  ay  = a->y;
  if (npa==0){
     a->np = npv;
     if (a->mp<npv) a->np = a->mp;
     for(i=0; i<npv; i++){
        *ax = *vx; ax++; vx++;
        *ay = *vy; ay++; vy++;
     }
  }
  else{
     if (npv<npa) npa=npv;
     vctorCompatible(v,a,npa);
     a->np = npa;
     for(i=0; i<npa; i++){
        if (*vy> *ay) *ay= *vy;
        ay++; vy++;
     }
  }
  Result(dovector,a); /*h#=(vector:a)*/
}

/*h#f*/ void vctorfetch()
/*h# This command is waiting for further documentation.*/
{ VectorP v;
  Long i,i1,i2,np;
  DoubleP xp,yp;

  get(&v); pop(); /*h#ia2b2(vector:v)*/

  xp = v->x;
  yp = v->y;
  np = v->np;
  if (getvi1i2(v,&i1,&np,v->mp)){ /*h#i(real|int:t1|i1)Starting time -or- index*/
                                  /*h#i(real|int:t2|i2)Ending time -or- length*/
     i2 = i1+np-1;
     if (i2>(v->np-1)) i2 = (v->np-1);
     for (i=i1; i<=i2; i++){ 
        push(doreal,xp+i);
        push(doreal,yp+i); /*h#o(real:x[i],y[i],x[i+1],y[i+1],...)*/
     }
     Result(doreal,yp+i2);
  }
}
 
/*h#f*/ void vctorgetmp()
/*h# This command is waiting for further documentation.*/
{ VectorP v;
  DoubleP dx,dy;
  Long mp,np,nm;
  double t;
 
  get(&v); pop(); /*h#iA2b1(vector:v)*/
  if (storing) {
     get(&np); pop(); /*h#iA1(int:n)*/
     v->np = v->np_r = 0;
     if (np > v->mp_r){
        dx = v->x_r;
        dy = v->y_r;
        nm = (np+1)*sizeof(double);
        v->x  = v->x_r = (DoubleP)realloc(dx,nm);
        v->y  = v->y_r = (DoubleP)realloc(dy,nm);
        v->mp = v->mp_r = np;
     }
     storing = 0;
  }   
  else {
     mp = v->mp;
     Resultpi(doint,&mp); /*h#ob1(int:mp)*/
  }
}

/*h#f*/ void vctorgetnp()
/*h# This command is waiting for further documentation.*/
{ VectorP v;
  Long mp,np;

  get(&v); pop(); /*h#iA2b1(vector:v)*/

  if (storing) {
     get(&np); pop(); /*h#iA1(int:np)*/
     mp = v->mp;
     if (np>mp) np=mp;
     v->np = np;
     storing = 0;
  }
  else {
     np = v->np;
     Resultpi(doint,&np); /*h#ob1(int:np)*/
  }
}

/*h#f*/ void vpack()
/*h# This command is waiting for further documentation.*/
{ VectorP  v1,v2;
  double  *x1,*y1,*x2,*y2;
  float    rxmin,rxmax,rxd;
  float    rxa,rxb,rx1,rx2,ry1,ry2,rx,ry;
  Long      i,n1,k,maxpix;

  if (AssertStack(2,dovector,dovector,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL))StackError("vector","pack");

  get(&v2);     pop(); /*h#i(vector:vd)Packed vector*/
  get(&v1);     pop(); /*h#i(vector:vd)Data vector*/
  get(&maxpix); pop(); /*h#i(int:maxpix)Number of pixels to pack into*/

  n1 = v1->np;

  if(v2->mp < 2*maxpix){
     printm("Receiving vector less than 2*maxpix in vpack.");
     dostop(); return;
  }

  v2->np = 2*maxpix;

  x1 = v1->x;
  rxmin = rxmax = *x1;
  for(i=0; i<n1; i++){
     if((*x1) < rxmin) rxmin = *x1;
     if((*x1) > rxmax) rxmax = *x1;
     x1++;
  }

  x1  = v1->x;
  y1  = v1->y;
  x2 = v2->x;
  y2 = v2->y;

  rxd = (double)(rxmax-rxmin)/(double)(maxpix);

  k   = 0;
  for(i=1; i<=maxpix; i++){
     rxa = rxmin + ((double)(i-1)*rxd);
     rxb = rxmin + ((double)i*rxd);
     rx  = *x1;
     ry  = *y1;
     rx1 = rx2 = rx;
     ry1 = ry2 = ry;
     while((rx <= rxb)&&(k<n1)){
        k++;
        if(k<n1){
           if(ry>ry2){ rx2 = rx; ry2 = ry; }
           if(ry<ry1){ rx1 = rx; ry1 = ry; }
           x1++; rx = *x1;
           y1++; ry = *y1;
        }
     }

     if(rx1<rx2){
        *x2 = (float)rx1; x2++;
        *y2 = (float)ry1; y2++;
        *x2 = (float)rx2; x2++;
        *y2 = (float)ry2; y2++;
     }
     else{
        *x2 = (float)rx2; x2++;
        *y2 = (float)ry2; y2++;
        *x2 = (float)rx1; x2++;
        *y2 = (float)ry1; y2++;
     }
  }
  v2->np = 2*maxpix;

  Result(dovector,v2); /*h#=(vector:v2)*/
}

/*h#f*/ void vgnuwrite()
/*h# This command is waiting for further documentation.*/
{ VectorP  v;
  char     Fname[256];
  double  *x,*y;
  float   *xt,*yt,*xtp,*ytp;
  float    rn,rx,ry,rxmin,rxmax,rymin,rymax,rxd;
  float    rx1,rx2,rx1p,rx2p,ry1,ry2;
   Long     i,n,maxpix,nt,k;
  FILE    *fptr;

  if (AssertStack(3,doint,dostr,dovector,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL))StackError("vector","gnuwrite");

  get(&v);      pop(); /*h#i(vector:vd)Data vector*/
  get(Fname);   pop(); /*h#i(string:File name)*/
  get(&maxpix); pop(); /*h#i(int:max # pixels in the x-axis*/

  if((fptr=fopen(Fname,"wb"))==NULL){
     printm("Unable to open binary file.");
     dostop(); return;
  }

  n = v->np;
  x = v->x;
  y = v->y;
  rn = (float)(n);

  if((n==0)||(n <= (2*maxpix))){
     fwrite(&rn,4,1,fptr);
     for(i=0; i<n; i++){
        rx = (float)(*x++);
        fwrite(&rx,4,1,fptr);
     }
     rn = 0;
     fwrite(&rn,4,1,fptr);
     for(i=0; i<n; i++){
        ry = (float)(*y++);
        fwrite(&ry,4,1,fptr);
     }
     fflush(fptr);
     fclose(fptr);
  }
 else{
     nt = 2*maxpix;
     rn = (float)nt;
     xt = (float*)malloc(100+(nt*sizeof(float)));
     yt = (float*)malloc(100+(nt*sizeof(float)));

     x   = v->x;
     rxmin = rxmax = *x;
     for(i=0; i<n; i++){
        if((*x) < rxmin) rxmin = *x;
        if((*x) > rxmax) rxmax = *x;
        x++;
     }

     xtp = xt;
     ytp = yt;
     x   = v->x;
     y   = v->y;
     rxd = (double)(rxmax-rxmin)/(double)(maxpix);

     k   = 0;
     for(i=1; i<=maxpix; i++){
        rx1 = rxmin + ((double)(i-1)*rxd);
        rx2 = rxmin + ((double)i*rxd);
        rx = *x;
        ry = *y;
        ry1 = ry2 = ry;
        while((rx <= rx2)&&(k<n)){
           k++;
           if(k<n){
              if(ry>ry2) ry2 = ry;
              if(ry<ry1) ry1 = ry;
              x++; rx = *x;
              y++; ry = *y;
           }
        }

        *xtp = (float)(rx1 + 0.25*rxd); xtp++;
        *ytp = (float)ry1;              ytp++;
        *xtp = (float)(rx1 + 0.75*rxd); xtp++;
        *ytp = (float)ry2;              ytp++;
     }
     fseek(fptr,0,0);
     rn = (float)(2*maxpix);
     
     xtp = xt;
     ytp = yt;
     fwrite(&rn,4,1,fptr);
     fwrite(xt,4,nt,fptr);
     rn = 0.0;
     fwrite(&rn,4,1,fptr);
     fwrite(yt,4,nt,fptr);
     fflush(fptr);
     fclose(fptr);
     free(yt);
     free(xt);
 }
}

/*h#f*/ void vctorhistogram()
/*h# This command is waiting for further documentation.*/
{ VectorP  vh,vd;
  double  *x,*y;
  double   center,step,Max,Min;
  double   val1,val;
  Long     i,k,mp,np,n1,n2;

  if (AssertStack(4,doreal,doreal,dovector,dovector,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL))
  StackError("vector","histogram");

  get(&vh);     pop(); /*h#i(vector:vh)Histogram*/
  get(&vd);     pop(); /*h#i(vector:vd)Data vector*/
  get(&step);   pop(); /*h#i(real:step)*/
  get(&center); pop(); /*h#i(real:center)*/

  mp = vh->mp;
  np = vd->np;
  x  = vd->y;

  Max = *x;
  Min = *x;

  for(i=1; i<np; i++){
     x++;
     if(*x > Max) Max = *x;
     if(*x < Min) Min = *x;
  }

  n1 = 0.999 + ((center-Min-(step/2.))/step);
  n2 = 0.999 + ((Max-center+(step/2.))/step);

  if((n1+n2)>mp){
     printf("Attempting to develop a histogram with %ld bins.\n",n1+n2);
     printf("The vector can only accomodate %ld\n",mp);
     return;
  }

  vh->np = n1+n2;

  val1 = center - (n1*step);

  x = vh->x;
  y = vh->y;
  for(i=0; i<(vh->np); i++){
     *x++ = val1 + i*step;
     *y++ = 0.0;
  }

  x = vd->y;
  y = vh->y;
  for(i=0; i<np; i++){
     k = .5+(*x - val1)/step;
     *(y+k) += 1.0;
     *x++;
  }

  Result(dovector,vh); /*h#=(vector:vh)*/

}

/*h#f*/ void vctorimax()
/*h# This command is waiting for further documentation.*/
{ VectorP v;
  DoubleP yp;
  double  ymax;
  Long    np,i,imax;

  get(&v); pop(); /*h#i(vector:v)*/

  np = v->np;
  yp = v->y;
  ymax = -BIG;
  imax = 0;
  for (i=0; i<np; i++){
     if (*yp>ymax) { ymax = *yp; imax = i; }
     yp++;
  }
  push(doint ,&imax);     /*h#o(int:imax)*/
  Resultpr(doreal,&ymax); /*h#o(real:ymax)*/
}

/*h#f*/ void vctorimin()
/*h# This command is waiting for further documentation.*/
{ VectorP v;
  DoubleP yp;
  double  ymin;
  Long    np,i,imin;

  get(&v); pop(); /*h#i(vector:v)*/

  np   = v->np;
  yp   = v->y;
  ymin = BIG;
  imin = 0;
  for (i=0; i<np; i++){
     if (*yp<ymin) { ymin = *yp; imin = i; }
     yp++;
  }
  push(doint ,&imin);     /*h#o(int:imin)*/
  Resultpr(doreal,&ymin); /*h#o(real:ymin)*/
}

/*h#f*/ void vctorindex()
/*h# This command is waiting for further documentation.*/
{ VectorP v;
  Long in,np;
  DoubleP xp,yp;
  double  x,y,ir;

  get(&v);  pop(); /*h#iA4b2(vector:v)*/
                   /*h#iA3b1(int:n)*/
                   /*h#iA2(real:y)*/
                   /*h#iA1(real:x)*/
                   /*h#ob1(real:x)*/
                   /*h#ob2(real:y)*/

  xp = v->x;
  yp = v->y;
  np = v->np;

  if (storing){
     if (AssertItem(0,2,doreal,doint)) StackError("vector","index");
     if (!AssertItem(0,1,doreal)){
        get(&ir); pop(); /*h#iA1(real:ir)*/

        in=0;
        while((fabs((*xp++)-ir)>epsilon)&&(in<np)) in++;
        if ((in>=np)||(in<0)){
           printm("Unable to locate real-valued index value.");
           Resultpr(doreal,&ir);
           dostop(); return;
        }
        if (AssertStack(1,doreal,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL)) StackError("vector","index");
        get(&y);  pop();
        *(yp+in) = y;
     }
     else if (!AssertItem(0,1,doint)){
        get(&in); pop();
        if (AssertStack(2,doreal,doreal,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL)) StackError("vector","index");
        if(in<0) in += np;
        if ((in>=np)||(in<0)){
           printm("The requested vector index value is out of range.\n");
           push(dovector,v);
           Resultpi(doint,&in);
           dostop(); return;
        }
        get(&y);  pop();
        get(&x);  pop();
        xp = v->x;
        *(xp+in) = x;
        *(yp+in) = y;
     }
     storing  = 0;
  }
  else{
     if (AssertItem(0,2,doint,doreal)) StackError("vector","index");
     if (!AssertItem(0,1,doreal)){
        get(&ir); pop();
        in=0;
        while((fabs((*xp++)-ir)>epsilon)&&(in<np)) in++;
        if (in==np){
           printm("Unable to locate real-valued index value.");
           Resultpr(doreal,&ir);
           dostop(); return;
        }
        Resultpr(doreal,yp+in);
     }
     else if (!AssertItem(0,1,doint)){
        get(&in); pop();
        if(in<0) in += v->np;
        xp = v->x;
        if ((in>=np)||(in<0)){
           printa("The requested vector index value is out of range.\n");
           push(dovector,v);
           Resultpi(doint,&in);
           dostop(); return;
        }
        push(doreal,xp+in);
        Resultpr(doreal,yp+in);
     }
  }
}

int intersection(double rx1, double ry1,
                 double rx2, double ry2,
                 double rx3, double ry3,
                 double rx4, double ry4,
                 double *rxa,double *rxb,double *rx,double *ry)
{ double b1,b2,slopea,slopeb;

  slopea = (ry2-ry1)/(rx2-rx1);
  slopeb = (ry4-ry3)/(rx4-rx3);       if(slopea==slopeb) return(0);

  b1     = (slopea*rx1)-ry1;
  b2     = (slopeb*rx3)-ry3;
  *rx    = (b1-b2)/(slopea-slopeb);
  *rxa   = (*rx-rx1)/(rx2-rx1);       if((*rxa<0.0)||(*rxa>1.0)) return(0);

  *rxb   = (*rx-rx3)/(rx4-rx3);       if((*rxb<0.0)||(*rxb>1.0)) return(0);

  *ry    = ((slopeb*b1)-(slopea*b2))
          /( slopea    - slopeb    );

  return(1);

}
  
/*h#f*/ void vctorintersect1()
/*h# Find all intersections, or crossings, of two vectors.*/
{ VectorP v1,v2,wij;
  DoubleP xp1,yp1,xp2,yp2,xpi,xpj;
  double  rxa,rxb,rx,ry;
  double x,y;
  Long   i,j,n;

  if (AssertStack(3,dovector,dovector,dovector,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL)) StackError("vector","intersect1");

  get(&wij); pop(); /*h#i(vector:wij)*/
  get(&v2);  pop(); /*h#i(vector:v2)*/
  get(&v1);  pop(); /*h#i(vector:v1)*/

  xpi = wij->x; xpj = wij->y;
  xp1 = v1->x;  yp1 = v1->y;
  xp2 = v2->x;  yp2 = v2->y;

  n = 0;
  for(i=0; i<=(v1->np-4); i++){
     for(j=i+2; j<=(v1->np-2); j++){
        if(intersection(*(xp1+i),*(yp1+i),*(xp1+i+1),*(yp1+i+1),
                        *(xp1+j),*(yp1+j),*(xp1+j+1),*(yp1+j+1),
                        &rxa,&rxb,&rx,&ry)){
           *xp2++ = rx;
           *yp2++ = ry;
           *xpi++ = (double)i + rxa;
           *xpj++ = (double)j + rxb;
           n++;
        }
     }
  }
  v2->np  = n;
  wij->np = n;
  Result(dovector,v2); /*h#=(vector:v2)*/
}

/*h#f*/ void vctorintersect2()
/*h# Find all intersections, or crossings, of two vectors.*/
{ VectorP v1,v2,v3;
  DoubleP xp1,yp1,xp2,yp2,xp3,yp3;
  double  rxa,rxb,rx,ry;
  double x,y;
  Long   i,j,n;

  if (AssertStack(3,dovector,dovector,dovector,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL)) StackError("vector","intersect");

  get(&v3); pop(); /*h#i(vector:v3)*/
  get(&v2); pop(); /*h#i(vector:v2)*/
  get(&v1); pop(); /*h#i(vector:v1)*/

  xp1 = v1->x;  yp1 = v1->y;
  xp2 = v2->x;  yp2 = v2->y;
  xp3 = v3->x;  yp3 = v3->y;

  n = 0;
  for(i=0; i<=(v1->np-2); i++){
     for(j=0;   j<=(v2->np-2); j++){
           if(intersection(*(xp1+i),*(yp1+i),*(xp1+i+1),*(yp1+i+1),
                           *(xp2+j),*(yp2+j),*(xp2+j+1),*(yp2+j+1),
                           &rxa,&rxb,&rx,&ry)){ *xp3++ = rx; *yp3++ = ry; n++; }
     }
  }
  v3->np = n;
  Result(dovector,v3); /*h#=(vector:v3)*/
}

/*h#f*/ void vctorinsert()
/*h# This command is waiting for further documentation.*/
{ VectorP v;
  DoubleP xp,yp;
  double x,y;
  Long   i,j,n;

  if (AssertStack(3,doreal,doreal,dovector,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL)) StackError("vector","insert");

  get(&v); pop(); /*h#i(vector:v)*/
  get(&y); pop(); /*h#i(real:y)*/
  get(&x); pop(); /*h#i(real:x)*/

  n  = v->np;
  i  = 0;
  xp = v->x;
  yp = v->y;

  if(n == v->mp){
     printf("Vector full.  Unable to insert another value.\n");
     push(doreal,&x);
     Resultpr(doreal,&y);
     dostop(); return;
  }

  while((i<n)&&(x> *(xp+i))) i++;

  for(j=n; j>i; j--){
     *(xp+j) = *(xp+j-1);
     *(yp+j) = *(yp+j-1);
  }

  *(xp+i) = x;
  *(yp+i) = y;
  v->np  += 1;

  Result(dovector,v); /*h#=(vector:v)*/

}

/*h#f*/ void vctorispl()
/*h# This command is waiting for further documentation.*/
{ VectorP v;
  DoubleP vyp;
  Long np,i;

  get(&v);  pop(); /*h#i(vector:v)*/

  vyp = v->y;
  np  = v->np;
  for (i=0; i<np; i++) { *vyp = spli(*vyp); vyp++; }
  Result(dovector,v); /*h#=(vector:v)*/
}

/*h#f*/ void vctorlookup()
/*h# This command is waiting for further documentation.*/
{ VectorP v;
  DoubleP vx,vy;
  double x,y;
  Long   i,n;
  Long   klo,khi,k;
  double x1,y1,x2,y2;

  if (AssertStack(2,doreal,dovector,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL)) StackError("vector","lookup");

  get(&v); pop(); /*h#i(vector:v)*/
  get(&x); pop(); /*h#i(real:x)*/

  vx = v->x;
  vy = v->y;
  n  = v->np;

  if(n==1){
     y = vy[0];
  }
  else{
     klo = 0;
     khi = n-1;
     while(khi-klo > 1){
        k = (khi+klo) >> 1;
        if(vx[k]>x) khi=k; 
        else        klo=k;
     }

     x1 = vx[klo]; x2 = vx[khi];
     y1 = vy[klo]; y2 = vy[khi];

     y = (x-x1)*(y2-y1)/(x2-x1) + y1;
  }

  Resultpr(doreal,&y); /*h#o(real:y)*/
}

/*h#f*/ void vctormax()
/*h# This command is waiting for further documentation.*/
{ VectorP v;
  DoubleP yp;
  double  ymax;
  Long    np,i;

  get(&v); pop(); /*h#i(vector:v)*/

  np = v->np;
  yp = v->y;
/*
  ymax = *yp++;
*/
  ymax = -BIG;
  
  for (i=0; i<np; i++){
     if (*yp>ymax) ymax = *yp;
     yp++;
  }
  Resultpr(doreal,&ymax); /*h#o(real:ymax)*/
}

/*h#f*/ void vctormin()
/*h# This command is waiting for further documentation.*/
{ VectorP v;
  DoubleP yp;
  double  ymin;
  Long    np,i;

  get(&v); pop(); /*h#i(vector:v)*/

  np = v->np;
  yp = v->y;
/*
  ymin = *yp++;
*/
  ymin = BIG;
  for (i=0; i<np; i++){
     if (*yp<ymin) ymin = *yp;
     yp++;
  }
  Resultpr(doreal,&ymin); /*h#o(real:ymin)*/
}

/*h#f*/ void vctormul()
/*h# This command is waiting for further documentation.*/
{ VectorP a,b;
  DoubleP ayp,byp;
  Long    i,anp,bnp,np;
  double  r;

  if (AssertItem(1,2,doreal,dovector)) StackError("vector","*");

  get(&a); pop(); /*h#ia2b2(vector:a)*/

  anp = a->np;
  ayp = a->y;
  if (test(0,dovector)){ /*h#ia1(vector:b)*/
     get(&b); pop();
     bnp = b->np;
     byp = b->y;
     if (anp>bnp) np=bnp; else np=anp;
     vctorCompatible(b,a,np);
     for (i=0; i<anp; i++) *ayp++ *= *byp++;
     a->np = np;
     Result(dovector,a);   /*h#=a1(vector:a)*/
  }
  else if (cnvreal(0,&r)){ /*h#ib1(real:r)*/
     pop();
     for (i=0; i<anp; i++)  *ayp++ *= r;
     Result(dovector,a);   /*h#=b1(vector:a)*/
  }
}

/*h#f*/ void vctornorm()
/*h# This command is waiting for further documentation.*/
{ VectorP v;
  Long    i,np,nxbloks,nybloks;
  DoubleP xp,yp;
  double  xf,xc,yf,yc;
  double  xo,xd,xm,yo,yd,ym,xsize,ysize,xpi,ypi;
  double (*sx)(),(*sy)();
  double  nop(),getlog();

  if (AssertStack(9,doreal,doreal,doreal,
                    doreal,doreal,doreal,
                    doreal,doreal,dovector,NL,NL,NL,NL,NL,NL,NL,NL)) StackError("vector","norm");

  get(&v);     pop(); /*h#i(vector:v)*/
  get(&ysize); pop(); /*h#i(real:ysize)*/
  get(&xsize); pop(); /*h#i(real:xsize)*/
  get(&ym);    pop(); /*h#i(real:ym)*/
  get(&yd);    pop(); /*h#i(real:yd)*/
  get(&yo);    pop(); /*h#i(real:yo)*/
  get(&xm);    pop(); /*h#i(real:xm)*/
  get(&xd);    pop(); /*h#i(real:xd)*/
  get(&xo);    pop(); /*h#i(real:xo)*/

  xp = v->x;
  yp = v->y;
  np = v->np;

  if (xd>0.0) sx=nop; else sx=getlog;
  if (yd>0.0) sy=nop; else sy=getlog;

  nxbloks = xsize*dpi;
  nybloks = ysize*dpi;

  xc = (*sx)(xo)*nxbloks/((*sx)(xo)-(*sx)(xm));
  xf = nxbloks/((*sx)(xm)-(*sx)(xo));
  yc = (*sy)(yo)*nybloks/((*sy)(yo)-(*sy)(ym));
  yf = nybloks/((*sy)(ym)-(*sy)(yo));

  for (i=0; i<np; i++){
     xpi = *(xp+i); ypi = *(yp+i);
/*
     *(xp+i) = min(20000.,max(-10000.,floor(xc+((*sx)(xpi)*xf))));
     *(yp+i) = min(20000.,max(-10000.,floor(yc+((*sy)(ypi)*yf))));
*/
     *(xp+i) =                        floor(xc+((*sx)(xpi)*xf))  ;
     *(yp+i) =                        floor(yc+((*sy)(ypi)*yf))  ;
  }

                          push(dovector,v  );     /*h#o(vector:v)*/
  xo = 0.0;               push(doreal,  &xo);     /*h#o(real:xo)*/
  xd = (double)nxbloks;   push(doreal,  &xd);     /*h#o(real:xd)*/
  xm = (double)nxbloks;   push(doreal,  &xm);     /*h#o(real:xm)*/
  yo = 0.0;               push(doreal,  &yo);     /*h#o(real:yo)*/
  yd = (double)nybloks;   push(doreal,  &yd);     /*h#o(real:yd)*/
  ym = (double)nybloks;   Resultpr(doreal,  &ym); /*h#o(real:ym)*/

}

/*h#f*/ void vctorpsdbands()
/*h# This command is waiting for further documentation.*/
{ SignalP s;
  VectorP v;
  DoubleP sptr;
  double  fmax;
  Long    b1,b2,i,i1,i2,k,np;
  int     done;
  double  bandlvl,df,df1,df2,eps,f1,f2,freq,psd1,psd2,T1;

  if (AssertStack(4,doint,doint,dosignal,dovector,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL)) StackError("vector","psdbands");

  get(&v);  pop(); /*h#i(vector:v)*/
  get(&s);  pop(); /*h#i(signal:s)*/
  get(&b2); pop(); /*h#i(int:b2)*/
  get(&b1); pop(); /*h#i(int:b1)*/

  eps = 0.0000000001;

  v->np = 0;
  df    = s->dt;
  T1    = s->t1;
  np    = s->np;
  sptr  = s->data;
  fmax  = df*(np-1);
  for (i=b1; i<=b2; i++){
     bandlvl = 0.0;
     f2   = fl(i);
     done = 0;
     if (f2<fmax){
        while ((f2<fh(i))&&(f2<fmax)&&(!done)){
           f1=f2;
           k = (f1+eps)/df;
           f2 = df*(k+1);
           if (f2>fh(i)){ f2=fh(i); done=1; }
           if (f2>fmax) { f2=fmax;  done=1; }

           k    = (f1+eps)/df;
           df1  = f1 - (df*k);
           i1   = floor((f1-T1)/df);
           psd1 = (df1/df) 
                * (*(sptr+i1+1)- *(sptr+i1))+ *(sptr+i1);
    
           k    = (f2+eps)/df;
           df2  = f2 - (df*k);
           i2   = floor((f2-T1)/df);
           psd2 = (df2/df) 
                * (*(sptr+i2+1)- *(sptr+i2))+ *(sptr+i2);

           bandlvl = bandlvl + (.5 * (psd1+psd2)*(f2-f1));
           freq = fc(i);
        }
        bandlvl /= (fh(i)-fl(i));
        vctoraddone(v,freq,bandlvl);
     }
  }
  Result(dovector,v); /*h#=(vector:v)*/
}

/*###*/ void vctormeanbands()
{ SignalP s;
  VectorP v;
  DoubleP sptr;
  double  fmax;
  Long    b1,b2,i,i1,i2,k,np;
  int     done;
  double  bandlvl,df,df1,df2,eps,f1,f2,freq,psd1,psd2;

  if (AssertStack(4,doint,doint,dosignal,dovector,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL)) StackError("vector","psdbands");

  get(&v);  pop();
  get(&s);  pop();
  get(&b2); pop();
  get(&b1); pop();

  eps = 0.0000000001;

  v->np = 0;
  df    = s->dt;
  np    = s->np;
  sptr  = s->data;
  fmax  = df*(np-1);
  for (i=b1; i<=b2; i++){
     bandlvl = 0.0;
     f2   = fl(i);
     done = 0;
     if (f2<fmax){
        while ((f2<fh(i))&&(f2<fmax)&&(!done)){
           f1=f2;
           k = (f1+eps)/df;
           f2 = df*(k+1);
           if (f2>fh(i)){ f2=fh(i); done=1; }
           if (f2>fmax) { f2=fmax;  done=1; }

           k    = (f1+eps)/df;
           df1  = f1 - (df*k);
           i1   = floor(f1/df);
           psd1 = (df1/df) 
                * (*(sptr+i1+1)- *(sptr+i1))+ *(sptr+i1);
    
           k    = (f2+eps)/df;
           df2  = f2 - (df*k);
           i2   = floor(f2/df);
           psd2 = (df2/df) 
                * (*(sptr+i2+1)- *(sptr+i2))+ *(sptr+i2);

           bandlvl = bandlvl + (.5 * (psd1+psd2)*(f2-f1));
           freq = fc(i);
        }
        bandlvl /= (fh(i)-fl(i));
        vctoraddone(v,freq,bandlvl);
     }
  }
  Result(dovector,v);
}

double reservoirPeak(double *rm,double *rc,long *im,double *xp,long ix,long n)
{ static double result;
  double r,rmin1,rmin2,r1,r2;
  long   i,j,imin1,imin2;
  int    ifcontinue;

  double Big = 1.e12;

  imin1  = imin2 = -1;
  j      = ix-2;
  r      = xp[ix];
  ifcontinue=1;
  while(ifcontinue && (j>=0)){ if(ifcontinue=(xp[j]<r)) j-=2; }
  if(j<0) j=0;
  rmin1  = Big;
  for(i=j; i<=(ix-1); i++){
     r=xp[i];
     if(r<=rmin1){ rmin1=r; imin1=i; }
  }

  j      = ix+2;
  r      = xp[ix];
  ifcontinue=1;
  while(ifcontinue && (j<n)){ if(ifcontinue=(xp[j]<=r)) j+=2; }
  if(j>(n-1)) j=(n-1);
  rmin2  = Big;
  for(i=(ix+1); i<=j; i++){
     r=xp[i];
     if(r<=rmin2){ rmin2=r; imin2=i; }
  }

  if(rmin1==Big){ rmin1=rmin2; imin1=imin2; }
  if(rmin2==Big){ rmin2=rmin1; imin2=imin1; }

  r1 = xp[ix]-rmin1;
  r2 = xp[ix]-rmin2;
  if(r1<r2){
     *rc = fabs(r1);
     *rm = (xp[ix]+rmin1)/2.0;
     *im = imin1;
  }
  else{
     *rc = fabs(r2);
     *rm = (xp[ix]+rmin2)/2.0;
     *im = imin2;
  }

  return(result);

}

double reservoirValley(double *rm,double *rc,long *im,double *xp,long ix,long n)
{ static double result;
  double r,rmax1,rmax2,r1,r2;
  long   i,j,imax1,imax2;
  int    ifcontinue;
  double Small = -1.e12;

  imax1  = imax2 = -1;
  j      = ix-2;
  r      = xp[ix];
  ifcontinue=1;
  while(ifcontinue && (j>=0)){ if(ifcontinue=(xp[j]>r)) j-=2; }
  if(j<0) j=0;
  rmax1  = Small;
  for(i=j; i<=(ix-1); i++){
     r=xp[i];
     if(r>=rmax1){ rmax1=r; imax1=i; }
  }

  j      = ix+2;
  r      = xp[ix];
  ifcontinue = 1;
  while(ifcontinue && (j<n)){ if(ifcontinue=(xp[j]>=r)) j+=2; }
  if(j>(n-1)) j=(n-1);
  rmax2  = Small;
  for(i=(ix+1); i<=j; i++){
     r=xp[i];
     if(r>=rmax2){ rmax2=r; imax2=i; }
  }

  if(rmax1==Small){ rmax1=rmax2; imax1=imax2; }
  if(rmax2==Small){ rmax2=rmax1; imax2=imax1; }

  r1 = xp[ix]-rmax1;
  r2 = xp[ix]-rmax2;
  if(r1>r2){
     *rc = fabs(r1);
     *rm = (xp[ix]+rmax1)/2.0;
     *im = imax1;
  }
  else{
     *rc = fabs(r2);
     *rm = (xp[ix]+rmax2)/2.0;
     *im = imax2;
  }

  return(result);

}

/*h#f*/ void vctorreservoir()
/*h# Rainflow analysis for fatigue studies using the reservoir method. */
{ VectorP ve;
  SignalP xs,xm,xp;
  double  *vxp,*vyp,*xxp,*xmp,*xpp;
  double  r1,r2,r,rm,rc;
  long    i,j,mx,nx,nv,im;
  int     ifpeak;

  if (AssertStack(4,dosignal,dosignal,dosignal,dovector,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL)) StackError("vector","reservoir");

  get(&ve); pop(); /*h#i(vector:ve)Input extrema points (time,max|min)*/
  get(&xs); pop(); /*h#i(signal:xs)Matching peak-peak stress range for each half-cycle*/
  get(&xm); pop(); /*h#i(signal:xm)Mean stress level for each half-cycle*/
  get(&xp); pop(); /*h#i(signal:xp)Matching pair index for each half-cycle*/

  if((xs->mp < ve->np)||(xm->mp < ve->np)){
    printm("Receiving signal (x or xm) in <reservoir> too small.");
    dostop();
    return;
  }

  vxp = ve->x;
  vyp = ve->y;
  xxp = xs->data;
  xmp = xm->data;
  xpp = xp->data;
  nv  = ve->np;

  if(vyp[0]>vyp[1]) ifpeak=1; else ifpeak=0;

  if(ifpeak){
     for(i=0; i<nv; i+=2){ reservoirPeak(  &rm,&rc,&im,vyp,i,nv); xxp[i] = rc; xmp[i] = rm; xpp[i] = (double)im; }
     for(i=1; i<nv; i+=2){ reservoirValley(&rm,&rc,&im,vyp,i,nv); xxp[i] = rc; xmp[i] = rm; xpp[i] = (double)im; }
  }
  else{
     for(i=1; i<nv; i+=2){ reservoirPeak(  &rm,&rc,&im,vyp,i,nv); xxp[i] = rc; xmp[i] = rm; xpp[i] = (double)im; }
     for(i=0; i<nv; i+=2){ reservoirValley(&rm,&rc,&im,vyp,i,nv); xxp[i] = rc; xmp[i] = rm; xpp[i] = (double)im; }
  }

  xm->np = xp->np = xs->np = nv;
  xm->t1 = xp->t1 = xs->t1 = 0.0;
  xm->dt = xp->dt = xs->dt = 1.0;

  Result(dosignal,xs); /*h#=(signal:xs)*/
}

void rainflowPeak(double *rm,double *rc,long *im,double *xp,double *cc,long *ci,long ix,long n)
{ double r,rn,rmin,rmax,r1,r2,rlimit;
  long   i,j,imin,imax;
  int    ifcontinue;

  double Clear = 3.14E+12;
  double Small = -1.e12;

  rmax       = Small;
  imin       = -1;
  j          = ix+1;
  rlimit     = -xp[ix];
  ifcontinue = 1;

  while(ifcontinue && (j<n)){
     if(ifcontinue=(xp[j]>=rlimit)&&(cc[j]==Clear)) j+=2;
  }
  if(j>(n-1)) j=(n-1);

  if(cc[j]!=Clear){ rmax = cc[j]; imax = ci[j]; }
  i    = ix+1;
  imin = i;
  rmin = xp[i];
  while((i<=j)&&(xp[i] >= rlimit)){
     r = xp[i];
     if(r<rmin){ cc[i]=rmin; ci[i]=imin; rmin=r; imin=i; }
     i += 2;
  }
  if(rmin<rmax){ rmin = rmax; imin = imax; }

  *rc = fabs(xp[ix]-rmin);
  *rm = (xp[ix]+rmin)/2.0;
  *im = imin;
}

void rainflowValley(double *rm,double *rc,long *im,double *xp,double *cc,long *ci,long ix,long n)
{ double r,rn,rmin,rmax,r1,r2,rlimit;
  long   i,j,imin,imax;
  int    ifcontinue;

  double Clear = 3.14E+12;
  double Big   = 1.e12;

  rmin       = Big;
  imax       = -1;
  j          = ix+1;
  rlimit     = -xp[ix];
  ifcontinue = 1;

  while(ifcontinue && (j<n)){
     if(ifcontinue=(xp[j]<=rlimit)&&(cc[j]==Clear)) j+=2;
  }
  if(j>(n-1)) j=(n-1);

  if(cc[j]!=Clear){ rmin = cc[j]; imin = ci[j]; }
  i    = ix+1;
  imax = i;
  rmax = xp[i];
  while((i<=j)&&(xp[i]<=rlimit)){
     r = xp[i];
     if(r>rmax){cc[i] = rmax; ci[i] = imax; rmax=r; imax=i;}
     i += 2;
  }
  if(rmax>rmin){ rmax = rmin; imax = imin; }

  *rc = fabs(rmax - xp[ix]);
  *rm = (xp[ix]+rmax)/2.0;
  *im = imax;
}

/*h#f*/ void vctorrainflow()
/*h# Rainflow analysis for fatigue studies. */
{ VectorP ve;
  SignalP xs,xm,xp;
  long    *ci,*ci1;
  double  *cc,*cc1;
  double  *vxp,*vyp,*xxp,*xmp,*xpp;
  double  r1,r2,r,rm,rc;
  long    i,j,mx,nx,nv,im;
  int     ifpeak;

  double Clear = 3.14E+12;

  if (AssertStack(4,dosignal,dosignal,dosignal,dovector,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL)) StackError("vector","rainflow");

  get(&ve); pop(); /*h#i(vector:ve)Input extrema points (time,max|min)*/
  get(&xs); pop(); /*h#i(signal:xs)Workspace to receive matching peak-peak stress range for each half-cycle*/
  get(&xm); pop(); /*h#i(signal:xm)Workspace to receive mean stress level for each half-cycle*/
  get(&xp); pop(); /*h#i(signal:xp)Workspace to receive matching pair index for each half-cycle*/

  if((xs->mp < ve->np)||(xm->mp < ve->np)){
    printm("Receiving signal (x or xm) in <rainflow> too small.");
    dostop();
    return;
  }

  vxp = ve->x;
  vyp = ve->y;
  xxp = xs->data;
  xmp = xm->data;
  xpp = xp->data;
  nv  = ve->np;

  cc = cc1 = (double*)malloc(nv*sizeof(double));
  ci = ci1 =   (long*)malloc(nv*sizeof(long));
  for(i=0; i<nv; i++){ *cc++ = Clear; *ci++ = -1; }
  cc = cc1;
  ci = ci1;

  if(vyp[0]>vyp[1]) ifpeak=1; else ifpeak=0;

  if(ifpeak){
     for(i=0; i<(nv-1); i+=2){ rainflowPeak(  &rm,&rc,&im,vyp,cc,ci,i,nv); xxp[i] = rc; xmp[i] = rm; xpp[i] = (double)im; }
     for(i=1; i<(nv-1); i+=2){ rainflowValley(&rm,&rc,&im,vyp,cc,ci,i,nv); xxp[i] = rc; xmp[i] = rm; xpp[i] = (double)im; }
  }
  else{
     for(i=1; i<(nv-1); i+=2){ rainflowPeak(  &rm,&rc,&im,vyp,cc,ci,i,nv); xxp[i] = rc; xmp[i] = rm; xpp[i] = (double)im; }
     for(i=0; i<(nv-1); i+=2){ rainflowValley(&rm,&rc,&im,vyp,cc,ci,i,nv); xxp[i] = rc; xmp[i] = rm; xpp[i] = (double)im; }
  }

  free(ci1);
  free(cc1);

  xm->np = xp->np = xs->np = nv-1;
  xm->t1 = xp->t1 = xs->t1 = 0.0;
  xm->dt = xp->dt = xs->dt = 1.0;

  Result(dosignal,xs); /*h#=(signal:xs)*/
}

/*h#f*/ void vctorput()
/*h# This command is waiting for further documentation.*/
{ VectorP v;
  double x,y;

  if (AssertStack(3,doreal,doreal,dovector,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL)) StackError("vector","put");

  get(&v); pop(); /*h#i(vector:v)*/
  get(&y); pop(); /*h#i(real:y)*/
  get(&x); pop(); /*h#i(real:x)*/

  vctoraddone(v,x,y);

  Result(dovector,v); /*h#=(vector:v)*/
}

/*h#f*/ void vctorremove()
/*h# Remove a point from a vector.*/
{ VectorP v;
  DoubleP data,dp;
  Long    i,np,pos;
  double  val;
  double  *vx,*vy,*vx1,*vy1;

  get(&v);   pop(); /*h#i(vector:v)*/
  get(&pos); pop(); /*h#i(int:pos)*/

  np = v->np;
  vx = v->x;
  vy = v->y;

  if(pos>=np){
     printf("Position not found in the vector in <remove>\n");
     dostop();
     return;
  }

  vx = v->x + pos; vx1 = vx+1;
  vy = v->y + pos; vy1 = vy+1;
  for(i=pos; i<np; i++){
    *vx++ = *vx1++;
    *vy++ = *vy1++;
  }
  (v->np)--;

  Result(dovector,v); /*h#=(vector:v)*/

}

/*###*/ void vctorreset()
{ VectorP v;
  
  get(&v);
  
  v->np  += (v->mp_r)-(v->mp);
  v->np   = max((v->np),(v->np_r));
  v->mp   = v->mp_r;
  v->x    = v->x_r;
  v->y    = v->y_r;
  v->np_r = 0;
}

/*h#f*/ void vctorresolve()
/*h# This command is waiting for further documentation.*/
{ VectorP v;
  DoubleP x,xi,xn,y,yi;
  double  size,xo,xd,xm,xdel,x1,x2;
  double  xmin,xmax,ymin,ymax,eps,xdel14,xdel34;
  double (*sx)(),(*sxi)();
  double  nop(),getlog();
  Long    nblocks,n,np,nr,imin,imax,i;

  if (AssertStack(5,doreal,doreal,doreal,doreal,dovector,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL)) StackError("vector","resolve");

  get(&v);    pop(); /*h#i(vector:v)*/
  get(&size); pop(); /*h#i(real:size)*/
  get(&xm);   pop(); /*h#i(real:xm)*/
  get(&xd);   pop(); /*h#i(real:xd)*/
  get(&xo);   pop(); /*h#i(real:xo)*/

  if (xd>0.0) { sx=nop;    sxi=nop; }
  else        { sx=getlog; sxi=exp; }
  x  = xi = v->x;
  y  = yi = v->y;
  np = v->np;
  xn = x+np;
  nblocks = size*dpi;
  xdel    = ((*sx)(xm)-(*sx)(xo))/nblocks;
  xdel14  = 0.25*xdel;
  xdel34  = 0.75*xdel;
  eps     = xdel*0.0001;
  nr      = 0;
  while((x<xn)&&(*x<xo)){ x++; y++; }
  for (i=0; i<nblocks; i++){
     n=0;
     x1 = (*sx)(xo)+(i*xdel);
     x2 = x1+xdel+eps;
     ymin = ymax = *y;
     xmin = xmax = *x;
     imin = imax = n;
     while((x<xn)&&((*sx)(*x)<=x2)){
        n++;
        if (*y>ymax) { xmax = *x; imax=n; ymax= *y; }
        if (*y<ymin) { xmin = *x; imin=n; ymin= *y; }
        x++;
        y++;
     }
     if (n>1){
        nr+=2;
        if (imin<imax){
           *xi++ = xmin;  *yi++ = ymin;
           *xi++ = xmax;  *yi++ = ymax; 
        }
        else{
           *xi++ = xmax;  *yi++ = ymax;
           *xi++ = xmin;  *yi++ = ymin;
        }
     }
     else if (n==1){
        nr++;
        *xi = *(x-1); xi++;
        *yi = *(y-1); yi++;
     }
  }
  v->np = nr;
  Result(dovector,v);
}

/*h#f*/ void vctorreverse()
/*h# This command is waiting for further documentation.*/
{ VectorP v;
  DoubleP v1x,v1y,v2x,v2y;
  double  ax,ay,bx,by;
  Long    i,np;
  
  get(&v); pop(); /*h#i(vector:v)*/
  
  np  = v->np;
  v1x = v->x;
  v2x = v->x + np - 1;
  v1y = v->y;
  v2y = v->y + np - 1;
  
  for (i=0; i<((np+1)/2); i++){
    ax     = *v1x;
    ay     = *v1y;
    bx     = *v2x;
    by     = *v2y;
    *v1x++ = bx;
    *v1y++ = by;
    *v2x-- = ax;
    *v2y-- = ay;
  }
  
  Result(dovector,v); /*h#=(vector:v)*/
}

/*h#f*/ void vctorshow()
/*h# Display the contents of a vector to the screen.*/
{ VectorP v;
  DoubleP xp,yp;
  double  t1;
  Long    i1,i2,i;
  char    st[KSTR];
  char    form[KSTR];

  get(&v); pop(); /*h#i(vector:v)*/

  xp = v->x;
  yp = v->y;
  if (test(0,doreal)){
     get(&t1);
     i=0;
     while((*(xp+i)<t1)&&(i<(v->np))) i++; 
     i1 = i;
  }
  else if (test(0,doint)){ get(&i1); pop(); }
  else i1=0;

  if (nfix>=0) sprintf(form,"%%ld %%.%ldlf %%.%ldlf\n", nfix, nfix);
  else         sprintf(form,"%%ld %%.%ldle %%.%ldle\n",-nfix,-nfix);

  if (i1<0) i1 = 0;
  i2 = (v->np);
  for (i=i1;i<i2;i++) { 
     sprintf(st,form,i,*(xp+i),*(yp+i));
     if (printm(st)) return;
  }
  Result(dovector,v); /*h#=(vector:v)*/
}

void hpsort(n,x,y)
ULong n;
double *x,*y;
{ ULong i,ir,j,l;
  double rx,ry;

  if(n<2) return;
  l = (n>>1)+1;
  ir = n;
  for(;;){
     if(l>1){
        l--;
        rx = x[l];
        ry = y[l];
     }
     else{
        rx    = x[ir];
        ry    = y[ir];
        x[ir] = x[1];
        y[ir] = y[1];
        if(--ir == 1){
           x[1] = rx;
           y[1] = ry;
           break;
        }
     }
     i = l;
     j = l+l;
     while(j <= ir){
        if((j < ir) && (x[j] < x[j+1])) j++;
        if(rx < x[j]){
           x[i] = x[j];
           y[i] = y[j];
           i    = j;
           j  <<= 1;
        }
        else j = ir + 1;
     }
     x[i] = rx;
     y[i] = ry;
  }
}

/*h#f*/ void vctorsort()
/*h# This command is waiting for further documentation.*/
{ VectorP v;
  DoubleP xdata,ydata;
  ULong    np;

  get(&v); pop(); /*h#i(vector:v)*/

  xdata = v->x;
  ydata = v->y;
  np    = v->np;

  hpsort(np,xdata-1,ydata-1);

  Result(dovector,v); /*h#=(vector:v)*/
}

/*h#f*/ void vctorspl()
/*h# This command is waiting for further documentation.*/
{ VectorP v;
  DoubleP vyp;
  Long np,i;

  get(&v);  pop(); /*h#i(vector:v)*/

  vyp = v->y;
  np  = v->np;
  for (i=0; i<np; i++) { *vyp = spl(*vyp); vyp++; }
  Result(dovector,v); /*h#=(vector:v)*/
}

/*h#f*/ void vctorspline()
/*h# This command is waiting for further documentation.*/
{ VectorP v0,v2;
  
  if (AssertStack(2,dovector,dovector,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL))
     StackError("vector","spline");

  get(&v2);  pop(); /*h#i(vector:v2)*/
  get(&v0);  pop(); /*h#i(vector:v0)*/

  spline(v0->x,v2->x,v0->np);
  spline(v0->y,v2->y,v0->np);

  v2->np = v0->np;

  Result(dovector,v2); /*h#=(vector:v2)*/
}

/*###*/ void splinexy(x,y,y2,n)
DoubleP x,y,y2;
Long n;
{ Long i,k;
  double p,qn,sig,un,*u;

  u = (double*)malloc(n*sizeof(double));

  y2[0] = u[0] = 0.0;

  for(i=1; i<(n-1); i++){
     sig = (x[i]-x[i-1])/(x[i+1]-x[i-1]);
     p   = sig*y2[i-1]+2.0;
     y2[i] = (sig-1.0)/p;
     u[i] = (y[i+1]-y[i])/(x[i+1]-x[i]) - (y[i]-y[i-1])/(x[i]-x[i-1]);
     u[i] = (6.0*u[i]/(x[i+1]-x[i-1])-sig*u[i-1])/p;
  }
  qn = un = 0.0;
  y2[n-1] = (un-qn*u[n-2])/(qn*y2[n-2]+1.0);
  for(k=n-2; k>=0; k--){
     y2[k] = y2[k]*y2[k+1]+u[k];
  }
  free(u);
}

/*h#f*/ void vctorsplinexy()
/*h# This command is waiting for further documentation.*/
{ VectorP v;
  SignalP x;
  double *xa,*ya,*yb;
  Long    na;
  
  if (AssertStack(2,dovector,dosignal,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL))
     StackError("vector","splinexy");

  get(&x); pop(); /*h#i(signal:x)*/
  get(&v); pop(); /*h#i(vector:v)*/

  xa = v->x;
  ya = v->y;
  yb = x->data;
  na = v->np;

  splinexy(xa,ya,yb,na);

  x->np  = na;

  Result(dosignal,x); /*h#=(signal:x)*/
}

/*h#f*/ void vctorsplint()
/*h# This command is waiting for further documentation.*/
{ VectorP va,vb,vc;
  Long klo,khi,k,na,nb,nc,i;
  double h,a,b;
  double A,B,C,x1,x2,y1,y2,yy1,yy2,x0;
  double *xa,*ya,*yb,*xc,*yc,x,y;
  
  Stack(2);
  AssertI(1,2,dovector,doreal);
  if(stkerror) StackError("vector","splint"); 

  get(&va);  pop(); /*h#ia2b2(vector:va)*/

  if(test(0,doreal)){ 
     get(&x); pop();  /*h#ia1(real:x)*/

     xa = va->x;
     ya = va->y;

     na = va->np;

     yb = (double*)malloc(na*sizeof(double));

     splinexy(xa,ya,yb,na);

     klo = 1;
     khi = va->np;
     while(khi-klo > 1){
        k = (khi+klo) >> 1;
        if(xa[k-1]>x) khi=k; 
        else klo=k;
     }
     h = xa[khi-1]-xa[klo-1];
     if(h==0.0){
        printm("Bad xa input to splint.");
        push(dovector,va);
        push(dovector,vb);
        Resultpr(doreal  ,x);
        dostop(); return;
     }
     a = (xa[khi-1]-x)/h;
     b = (x-xa[klo-1])/h;
     y = a*ya[klo-1]+b*ya[khi-1]+((a*a*a-a)*yb[klo-1]+(b*b*b-b)*yb[khi-1])*(h*h)/6.0;
     Resultpr(doreal,&y);
  }
  else{
     get(&vc);  pop(); /*h#ib1(vector:vc)*/

     xa = va->x;
     ya = va->y;
     xc = vc->x;
     yc = vc->y;

     nc = vc->np;
     na = va->np;

     yb = (double*)malloc(na*sizeof(double));

     splinexy(xa,ya,yb,na);

     for(i=0; i<nc; i++){
        x   = xc[i];
        klo = 1;
        khi = va->np;
        while(khi-klo > 1){
           k = (khi+klo) >> 1;
           if(xa[k-1]>x) khi=k; 
           else klo=k;
        }
        h = xa[khi-1]-xa[klo-1];
        if(h==0.0){
           printm("Bad xa input to splint.");
           push(dovector,va);
           push(dovector,vb);
           Resultp(dovector,vc);
           dostop(); return;
        }
        a     = (xa[khi-1]-x)/h;
        b     = (x-xa[klo-1])/h;
        yc[i] = a*ya[klo-1]+b*ya[khi-1]+((a*a*a-a)*yb[klo-1]+(b*b*b-b)*yb[khi-1])*(h*h)/6.0;

/*
        x1  = xa[klo-1];
        x2  = xa[khi-1];
        y1  = ya[klo-1];
        y2  = ya[khi-1];
        yy1 = yb[klo-1];
        yy2 = yb[khi-1];

        A   = (yy2-yy1)/(2*(x2-x1));
        B   = (yy1*x2-yy2*x1)/(x2-x1);
        C   = ((yy1+2*yy2)*x1*x1 - 2*(yy1-yy2)*x1*x2 - (yy2+2*yy1)*x2*x2 + 6*(y2-y1))/(6*(x2-x1));

        x0  = -B/(2*A);

        if((0.0 < x0)&&(x0<1.0)){
           if( (4*A*C-B*B)/(4*A) < 0.0){
              printf("Discovered negative slope in splint.\n");
           }
        }
*/
        
     }
     Result(dovector,vc); /*h#=(vector:vc)*/
  }
  free(yb);
}

/*h#f*/ void vctorsplint_mono()
/*h# This command is waiting for further documentation.*/
{ VectorP va,vb,vc;
  Long klo,khi,k,na,nb,nc,i;
  double h,a,b;
  double A,B,C,D,x1,x2,y1,y2,yy1,yy2,x0;
  double *xa,*ya,*yb,*xc,*yc,x,y;
  double slope1,slope2,slope3;
  int    ifneg,wasneg;
  
  Stack(2);
  AssertI(1,2,dovector,doreal);
  if(stkerror) StackError("vector","splint"); 

  get(&va);  pop(); /*h#ia2b2(vector:va)*/

  if(test(0,doreal)){
     get(&x); pop();  /*h#ia1(real:x)*/

     xa = va->x;
     ya = va->y;

     na = va->np;

     yb = (double*)malloc(na*sizeof(double));

     splinexy(xa,ya,yb,na);

     klo = 1;
     khi = va->np;
     while(khi-klo > 1){
        k = (khi+klo) >> 1;
        if(xa[k-1]>x) khi=k; 
        else klo=k;
     }
     h = xa[khi-1]-xa[klo-1];
     if(h==0.0){
        printm("Bad xa input to splint.");
        push(dovector,va);
        push(dovector,vb);
        Resultpr(doreal  ,x);
        dostop(); return;
     }
     a = (xa[khi-1]-x)/h;
     b = (x-xa[klo-1])/h;
     y = a*ya[klo-1]+b*ya[khi-1]+((a*a*a-a)*yb[klo-1]+(b*b*b-b)*yb[khi-1])*(h*h)/6.0;
     Resultpr(doreal,&y);
  }
  else{
     get(&vc);  pop(); /*h#ib1(vector:vc)*/

     xa = va->x;
     ya = va->y;
     xc = vc->x;
     yc = vc->y;

     nc = vc->np;
     na = va->np;

     yb = (double*)malloc(na*sizeof(double));

     splinexy(xa,ya,yb,na);

     for(i=0; i<(na-1); i++){
        klo = i;
        khi = i+1;

        x1  = xa[i  ];
        x2  = xa[i+1];
        y1  = ya[i  ];
        y2  = ya[i+1];
        yy1 = yb[i  ];
        yy2 = yb[i+1];

        wasneg = 0;
        do{
           A = yy1-yy2;
           B = 3*yy2*x1 - 3*yy1*x2;
           C =  6*y1    + 2*yy1*x2*x1    - 6*y2  + yy2*x2*x2 - yy1*x1*x1 - 2*yy2*x1*x1 + 2*yy1*x2*x2 - 2*yy2*x2*x1;
           D = -6*x2*y1 - 2*yy1*x2*x2*x1 + 6*y2*x1 + 2*yy2*x2*x1*x1 + yy1*x2*x1*x1 - yy2*x2*x2*x1;

           A /= -6*(x2-x1);
           B /= -6*(x2-x1);
           C /= -6*(x2-x1);
           D /= -6*(x2-x1);

           slope1 = (3*A*x1 + 2*B)*x1 + C;
           slope3 = (3*A*x2 + 2*B)*x2 + C;
           slope2 = (slope1+slope3)/2;

           ifneg = 0;
           if((slope1<0)||(slope3<0)){
              ifneg = 1;
           }
           else{
              x0  = -B/(3*A);
              if((x1<x0)&&(x0<x2)){
                 if( (slope2 = (C - ((B*B)/(3*A)))) < 0.0){
                    ifneg = 1;
                 }
              }
           }
           if(ifneg){
              yy1 *= .5;
              yy2 *= .5;
              wasneg = 1;
           }
           else{
              yb[i  ] = yy1;
              yb[i+1] = yy2;
           }
        }while(ifneg);
     }

     for(i=0; i<nc; i++){
        x   = xc[i];
        klo = 1;
        khi = va->np;
        while(khi-klo > 1){
           k = (khi+klo) >> 1;
           if(xa[k-1]>x) khi=k; 
           else klo=k;
        }

        x1  = xa[klo-1];
        x2  = xa[khi-1];
        y1  = ya[klo-1];
        y2  = ya[khi-1];
        yy1 = yb[klo-1];
        yy2 = yb[khi-1];

        h   = x2-x1;
        if(h==0.0){
           printm("Bad xa input to splint.");
           push(dovector,va);
           push(dovector,vb);
           Resultp(dovector,vc);
           dostop(); return;
           return;
        }

        a     = (x2-x)/h;
        b     = (x-x1)/h;
        yc[i] = a*y1 + b*y2 + (((a*a*a-a)*yy1 + (b*b*b-b)*yy2) * (h*h)/6.0);

     }
     Result(dovector,vc); /*h#=(vector:vc)*/
  }
  free(yb);
}

/*###*/ void vctorsplint_monox()
{ VectorP va,vb,vc;
  Long    klo,khi,k,na,nb,nc,i;
  double  h,a,b,c,d;
  double  A,B,C,D,x1,x2,x3,y1,y2,y3,y1p,y2p,yy1,yy2,x0;
  double *xa,*ya,*yb,*xc,*yc,x,y;
  double *yp;
  double  slope1,slope2,det;
  int     ifneg,wasneg;
  DoubleP Ap,Bp,Cp,Dp;
  
  Stack(2);
  AssertI(1,2,dovector,doreal);
  if(stkerror) StackError("vector","splint"); 

  get(&va);  pop();
  get(&vc);  pop();

  xa = va->x;
  ya = va->y;
  xc = vc->x;
  yc = vc->y;

  nc = vc->np;
  na = va->np;

  yp = (double*)malloc(na*sizeof(double));
  Ap = (double*)malloc(na*sizeof(double));
  Bp = (double*)malloc(na*sizeof(double));
  Cp = (double*)malloc(na*sizeof(double));
  Dp = (double*)malloc(na*sizeof(double));

  for(i=1; i<(na-2); i++){
     klo = i;
     khi = i+1;

     x1 = xa[i-1];
     x2 = xa[i  ];
     x3 = xa[i+1];

     y1 = ya[i-1];
     y2 = ya[i  ];
     y3 = ya[i+1];

     yp[i] = (((y2-y1)/(x2-x1))+((y3-y2)/(x3-x2)))/2;
  }
  
  x1 = xa[0];  x2 = xa[1];
  y1 = ya[0];  y2 = ya[1];
  yp[0] = 2*((y2-y1)/(x2-x1)) - yp[1];

  x1 = xa[na-2];  x2 = xa[na-1];
  y1 = ya[na-2];  y2 = ya[na-1];
  yp[na-1] = 2*((y2-y1)/(x2-x1)) - yp[na-2];

  for(i=0; i<(na-1); i++){
     x1  = xa[i];  x2  = xa[i+1];
     y1  = ya[i];  y2  = ya[i+1];
     y1p = yp[i];  y2p = yp[i+1];
     det = (x1*x1 + x2*x2 - 2*x1*x2)*(x2-x1);

     Ap[i] = (x2-x1)*(y1p+y2p) - 2*(y2-y1);
     Bp[i] = -x2*x2*(2*y1p+y2p) + x2*((y1p-y2p)*x1+3*(y2-y1)) + x1*x1*(y1p+2*y2p) + 3*x1*(y2-y1);
     Cp[i] = x2*x2*x2*y1p + x2*x2*x1*(y1p+2*y2p) + x2*(x1*x1*(-2*y1p-y2p)+6*x1*(y1-y2)) - x1*x1*x1*y2p;
     Dp[i] = x2*x2*x2*(y1-x1*y1p) + x2*x2*(x1*x1*(y1p-y2p)-3*x1*y1) + x2*(x1*x1*x1*y2p+3*x1*x1*y2) - x1*x1*x1*y2;

     Ap[i] /= det;
     Bp[i] /= det;
     Cp[i] /= det;
     Dp[i] /= det;
  }

  x1 = xa[0];
  x2 = xa[na-1];

  for(i=0; i<nc; i++){
     if(x<x1){
        a = (ya[1]-ya[0])/(xa[1]-xa[0]);
        yc[i] = x1 - a*(x1-x);
     }
     else if(x>x2){
        a = (ya[na-1]-ya[na-2])/(xa[na-1]-xa[na-2]);
        yc[i] = x2 + a*(x-x2);
     }
     else{
        x   = xc[i];
        klo = 1;
        khi = va->np;
        while(khi-klo > 1){
           k = (khi+klo) >> 1;
           if(xa[k-1]>x) khi=k; 
           else klo=k;
        }
   
        a   = Ap[klo-1];
        b   = Bp[klo-1];
        c   = Cp[klo-1];
        d   = Dp[klo-1];

        yc[i] = ((a*x+b)*x+c)*x+d;
     }
  }
  Result(dovector,vc);

  free(Dp);
  free(Cp);
  free(Bp);
  free(Ap);
  free(yp);
}

/*h#f*/ void vctorsqrt()
/*h# This command is waiting for further documentation.*/
{ VectorP v;
  DoubleP vyp;
  Long np,i;

  get(&v);  pop(); /*h#i(vector:v)*/

  vyp = v->y;
  np  = v->np;
  for (i=0; i<np; i++){
     if (*vyp>0.) *vyp = sqrt(*vyp);
     else         *vyp = 0.;
     vyp++;
  }
  Result(dovector,v); /*h#=(vector:v)*/
}

/*h#f*/ void vctorsub()
/*h# This command is waiting for further documentation.*/
{ VectorP a,b;
  Long i,anp,bnp,np;
  DoubleP ayp,byp;
  double  r;

  if (AssertItem(1,2,doreal,dovector)) StackError("vector","-");

  get(&a); pop(); /*h#ia2b2(vector:a)*/

  anp = a->np;
  ayp = a->y;
  if (test(0,dovector)){
     get(&b); pop(); /*h#ia1(vector:b)*/
     bnp = b->np;
     byp = b->y;
     if (anp>bnp) np=bnp; else np=anp;
     vctorCompatible(b,a,np);
     for (i=0; i<np; i++) { *ayp = (*byp++)-(*ayp); ayp++; }
     a->np = np;
     Result(dovector,a); /*h#oa1(vector:a)*/
  }
  else if (cnvreal(0,&r)){ /*h#ib1(real:r)*/
     pop();
     for (i=0; i<anp; i++)  *ayp++ -= r;
     Result(dovector,a);   /*h#ob1(vector:a)*/
  }
}

/*###*/ void vctorsubset()
{ VectorP v;
  DoubleP vx;
  Long   i1,i2,np,np1;
  double ta,tb;

  get(&v); pop();
  
  if (v->np_r==0){
    v->np_r = v->np;
  }

  swap();
  vx = NULL;
  np = v->np;
  if (!AssertStack(1,doreal,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL)){
     i1 = 0;
     vx = v->x;
     get(&ta); pop();
     while((ta > *vx)&&(i1<(np-1))){ vx++; i1++; }
  }
  else if(!AssertStack(1,doint,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL)){
     get(&i1); pop();
  }

  if (!AssertStack(1,doreal,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL)){
     if(vx != NULL){
        i2 = i1; 
     }
     else{
        vx = v->x;
        i2 = 0;
     }
     get(&tb); pop();
     while((tb > *vx)&&(i2<(np-1))){ vx++; i2++; }
     if(i2<i1) i2 = i1;
     np = i2-i1+1; 
  }
  else if(!AssertStack(1,doint,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL)){
     get(&np); pop();
  }

  v->np  = np;
  v->mp -= i1;
  v->x  += i1;
  v->y  += i1;

  Result(dovector,v);
}

/*h#f*/ void vctorsum()
/*h# This command is waiting for further documentation.*/
{ VectorP  v;
  double  *y,sum;
  Long     i,mp,np;

  get(&v); pop(); /*h#i(vector:v)*/

  np = v->np;
  y  = v->y;

  sum = 0.0;
  for(i=0; i<np; i++){
     sum += *y++;
  }

  Resultpr(doreal,&sum); /*h#o(real:sum)*/

}

/*h#f*/ void vctorswapxy()
/*h# This command is waiting for further documentation.*/
{ VectorP  v;
  double  *x,*y,t;
  Long     i,mp,np;

  get(&v); pop(); /*h#i(vector:v)*/

  np = v->np;
  x  = v->x;
  y  = v->y;

  for(i=0; i<np; i++){
     t  = *x;
     *x = *y;
     *y = t;
     x++;
     y++;
  }

  Result(dovector,v); /*h#=(vector:v)*/

}

/*h#f*/ void vctortmax()
/*h# This command is waiting for further documentation.*/
{ VectorP v;
  DoubleP xp,yp;
  double  ymax,tmax;
  Long    np,i;

  get(&v); pop(); /*h#i(vector:v)*/

  np = v->np;
  yp = v->y;
  xp = v->x;
  ymax = -BIG;
  tmax = -BIG;
  for (i=0; i<np; i++){
     if (*yp>ymax) { ymax = *yp; tmax = *xp; }
     yp++; xp++;
  }
  push(doreal,&tmax);     /*h#o(real:time)*/
  Resultpr(doreal,&ymax); /*h#o(real:ymax)*/
}

/*h#f*/ void vctortmin()
/*h# This command is waiting for further documentation.*/
{ VectorP v;
  DoubleP xp,yp;
  double  ymin,tmin;
  Long    np,i;

  get(&v); pop(); /*h#i(vector:v)*/

  np = v->np;
  yp = v->y;
  xp = v->x;
  ymin = BIG;
  tmin = BIG;
  for (i=0; i<np; i++){
     if (*yp<ymin) { ymin = *yp; tmin = *xp; }
     yp++; xp++;
  }
  push(doreal,&tmin);     /*h#o(real:time)*/
  Resultpr(doreal,&ymin); /*h#o(real:ymin)*/
}

/*h#f*/ void vctortruncate()
/*h# This command is waiting for further documentation.*/
{ VectorP v1,v2;
  Long i1,np;
  DoubleP xp1,yp1,xp2,yp2;

  Stack(2); AssertS(dovector,dovector);
  if(stkerror) StackError("vector","truncate"); 

  get(&v2); pop(); /*h#i(vector:v2)*/
  get(&v1); pop(); /*h#i(vector:v1)*/

  xp1 = v1->x;
  yp1 = v1->y;
  xp2 = v2->x;
  yp2 = v2->y;
  np  = v1->np;

  if (getvi1i2(v1,&i1,&np,v1->mp)){ /*h#i(real|int:t1|i1)Starting time -or- index*/
                                    /*h#i(real|int:t2|i2)Ending time -or- length*/
     v2->np = min(np,v2->mp);
     if (i1>=0){
         memcpy(xp2,xp1+i1,np*sizeof(*xp1));
         memcpy(yp2,yp1+i1,np*sizeof(*yp1));
     }
  }
  Result(dovector,v2); /*h#=(vector:v2)*/
}

/*h#f*/ void vctorxmax()
/*h# This command is waiting for further documentation.*/
{ VectorP v;
  DoubleP xp;
  double  xmax;
  Long    np,i;

  get(&v); pop(); /*h#i(vector:v)*/

  np   = v->np;
  xp   = v->x;
  xmax = -BIG;
  
  for (i=0; i<np; i++){
     if (*xp>xmax) xmax = *xp;
     xp++;
  }
  Resultpr(doreal,&xmax); /*h#o(real:xmax)*/
}

/*h#f*/ void vctorxmin()
/*h# This command is waiting for further documentation.*/
{ VectorP v;
  DoubleP xp;
  double  xmin;
  Long    np,i;

  get(&v); pop(); /*h#i(vector:v)*/

  np   = v->np;
  xp   = v->x;
  xmin = BIG;
  
  for (i=0; i<np; i++){
     if (*xp<xmin) xmin = *xp;
     xp++;
  }
  Resultpr(doreal,&xmin); /*h#o(real:xmin)*/
}

/*h#f*/ void vfunctionx()
/*h# This command is waiting for further documentation.*/
{ VectorP v;
  MessageP c;
  ppointer d;
  DoubleP vxp,vyp;
  Long np,i;

  if (AssertStack(2,doxary,dovector,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL)) StackError("vector","functionx");

  get(&v);  pop(); /*h#i(vector:v)*/

  vxp = v->x;
  vyp = v->y;
  np  = v->np;
  c = (MessageP)(*spc(sp)); /*h#i(xlist:func)*/
  d = spd(sp); pop();
  for (i=0; i<np; i++){
     push(doreal,vxp++);
     (c->exc)(c,d,NULL);
     get(vyp++); pop();
  }
  Result(dovector,v); /*h#=(vector:v)*/
}

/*h#f*/ void vfunctionxy()
/*h# This command is waiting for further documentation.*/
{ VectorP v;
  MessageP c;
  ppointer d;
  DoubleP vxp,vyp;
  Long np,i;

  if (AssertStack(2,doxary,dovector,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL)) StackError("vector","functionxy");

  get(&v);  pop(); /*h#i(vector:v)*/

  vxp = v->x;
  vyp = v->y;
  np  = v->np;
  c = (MessageP)(*spc(sp)); /*h#i(xlist:func)*/
  d = spd(sp); pop();
  for (i=0; i<np; i++){
     push(doreal,vxp);
     push(doreal,vyp);
     (c->exc)(c,d,NULL);
     get(vyp++); pop();
     get(vxp++); pop();
  }
  Result(dovector,v); /*h#=(vector:v)*/
}

/*h#f*/ void vfunctiony()
/*h# This command is waiting for further documentation.*/
{ VectorP v[10];
  MessageP c;
  ppointer d;
  DoubleP vyp[10],data;
  Long N,np[10],i,j;
  int  nv;

  if (AssertStack(1,dovector,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL)) StackError("vector","functiony");

  nv = 0;
  N  = 0;
  while(!AssertStack(1,dovector,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL)){
     get(&(v[nv]));  pop();          /*h#i(vector:v)*/
     vyp[nv] = (v[nv])->y;
     np[nv]  = (v[nv])->np;
     if(np[nv] > N) N = np[nv];
     nv++;
  }

  if(AssertStack(1,doxary,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL)) StackError("vector","functiony");

  data = v[0]->y;
  c = (MessageP)(*spc(sp));  /*h#i(xlist:func)*/
  d = spd(sp); pop();
  for (i=0; i<N; i++){
     for(j=0; j<nv; j++){
        push(doreal,vyp[j]);
        vyp[j]++;
     }
     (c->exc)(c,d,NULL);
     get(data++); pop();
  }
  v[0]->np = N;
  Result(dovector,v[0]); /*h#=(vector:v)*/
}

/*h#f*/ void vctoracclength()
/*h# This command is waiting for further documentation.*/
{ VectorP v;
  DoubleP xp,yp;
  Long i,np;
  double sum,x1,y1,x2,y2,dx,dy;

  get(&v); pop(); /*h#i(vector:v)*/

  np = v->np;
  xp = v->x;
  yp = v->y;
  sum  = 0.0;

  x2 = *xp; *xp++ = 0.0;
  y2 = *yp; *yp++ = 0.0;

  for (i=1; i<np; i++) {
     x1 = x2;
     y1 = y2;
     x2 = *xp;
     y2 = *yp;
     dx = x2-x1;
     dy = y2-y1;
     sum += sqrt(dx*dx+dy*dy);
     *xp++ = (double)i;
     *yp++ = sum;
  }
  Result(dovector,v); /*h#=(vector:v)*/
}
