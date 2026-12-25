/***************************************
 Copyright 2015, by Greg Lobser as an
 unpublished work. All rights reserved.
 ***************************************/

#include <stdio.h>
#include <stdlib.h>
// #include <malloc.h>
#include <math.h>
#include <ctype.h>
#include "errormsg.h"
#include "global.h"
#include "ClassP.h"
#include "ClassRoot.h"
#include "ClassInt.h"
#include "ClassSignal.h"
#include "ClassVector.h"
#include "ClassOMatrix.h"
#include "tsP.h"

void tsInit()
{ 
  dcinstall("autocor"             ,doexec,sgnlautocor        ,dictsignal );
  dcinstall("autocor_oneside"     ,doexec,sgnlautocor_oneside,dictsignal );
  dcinstall("ars_acfsize"         ,doexec,arsacfsize         ,dictsignal );
  dcinstall("ars_coefficients"    ,doexec,arscoefficients    ,dictsignal );
  dcinstall("ars_edit"            ,doexec,arsedit            ,dictsignal );
  dcinstall("ars_forecast"        ,doexec,arsforecast        ,dictsignal );
  dcinstall("ars_rejects"         ,doexec,arsrejects         ,dictvector );
  dcinstall("ars_set"             ,doexec,arsset             ,dictsignal );
  dcinstall("ars_trigger"         ,doexec,arstrigger         ,dictsignal );
  dcinstall("ars_residualtrigger" ,doexec,arsresidualtrigger ,dictsignal );
  dcinstall("dotcirc"             ,doexec,dotcirc            ,dictsignal );
  dcinstall("traverse_contour"    ,doexec,traversecontour    ,dictomatrix); /*HELP*/
  dcinstall("edge"                ,doexec,getedge            ,dictint    ); /*HELP*/
  dcinstall("find_edge"           ,doexec,findedge           ,dictomatrix); /*HELP*/
  dcinstall("cdf_unique"          ,doexec,cdfunique          ,dictvector ); /*HELP*/
  dcinstall("bezier_monotone"     ,doexec,beziermonotone     ,dictvector ); /*HELP*/
  dcinstall("bezier"              ,doexec,bezier             ,dictvector ); /*HELP*/

}

/********** Functions **********/

/*h#f*/ void sgnlautocor_oneside()
/*h# Calculate the sample auto-correlation of a signal with a given lag.
  h# Values which exceed a one-sided "trigger" level are skipped over and ignored
  h# in the calculation. The signal is assumed to have a zero mean.*/
{ SignalP x,c;
  DoubleP xd,cd;
  double  sumxx,sumyy,sumx,sumy,sumxy;
  double  mean,var,sum,sum2,rx,ry;
  double  trigger;
  Long    i,n,nc,np,lag,type;
  int     ifpos,ifouthi,ifoutlo;
  
  if (AssertStack(4,doint,doreal,dosignal,dosignal)) StackError("signal","autocor_oneside");

  get(&c);       pop(); /*h#i(signal:rho)Will receive the correlations.*/
  get(&x);       pop(); /*h#i(signal:x)The raw data*/
  get(&trigger); pop(); /*h#i(real:trigger)One-sided trigger level (positive or negative)*/
  get(&nc);      pop(); /*h#i(int:nc)Number of correlations (0..nc)*/
  
  xd  = x->data;
  cd  = c->data;

  type = x->type;
  n    = x->np;

  if((nc+3)>(c->mp)) nc = c->mp - 3;

  if (type!=0){
    printa("This signal must be in the time domain signals to calculate correlation.");
    push(dosignal,c);
    push(dosignal,x);
    push(doreal,&trigger);
    Resultpi(doint,&nc);
    dostop(); return;
  }

  if(trigger>=0.0) ifpos=1; else ifpos=0;

  np    = 0;
  sum   = 0.0;
  sum2  = 0.0;
  if(ifpos){
     for(i=0; i<n; i++){
        rx = *(xd+i);
        ifouthi = (rx>trigger);
        if(!ifouthi){
           sum2 += rx*rx;
           sum  += rx;
           np++;
        }
        ifoutlo = (rx< -trigger);
        if(ifoutlo){
           sum2 += rx*rx;
           sum  -= rx;
           np++;
        }
     }
  }
  else{
     for(i=0; i<n; i++){
        rx = *(xd+i);
        ifoutlo = (rx<trigger);
        if(!ifoutlo){
           sum2 += rx*rx;
           sum  += rx;
           np++;
        }
        ifouthi = (rx> -trigger);
        if(ifouthi){
           sum2 += rx*rx;
           sum  -= rx;
           np++;
        }
     }
  }

  mean = sum/np;
  var  = ((sum2/np)-(mean*mean))*np/(np-1);
  if(ifpos){
     for(lag=0; lag<=nc; lag++){
        sumxx = sumyy = sumxy = 0.0;
        for(i=0; i<(n-lag); i++){
           rx = *(xd+i);
           ry = *(xd+i+lag);
           ifouthi = (rx>trigger)||(ry>trigger);
           if(!ifouthi){
              rx     -= mean;
              ry     -= mean;
              sumxx += (rx*rx);
              sumyy += (ry*ry);
              sumxy += (rx*ry);

              rx = *(xd+i);
              ry = *(xd+i+lag);
              ifoutlo = (rx< -trigger)||(ry< -trigger);
              if(ifoutlo){
                 rx     -= mean;
                 ry     -= mean;
                 sumxx += (rx*rx);
                 sumyy += (ry*ry);
                 sumxy += (rx*ry);
              }
           }
        }
        cd[lag+2] = sumxy/sqrt(sumxx*sumyy);
     }
  }
  else{
     for(lag=0; lag<=nc; lag++){
        sumxx = sumyy = sumxy = 0.0;
        for(i=0; i<(n-lag); i++){
           rx = *(xd+i);
           ry = *(xd+i+lag);
           ifoutlo = (rx<trigger)||(ry<trigger);
           if(!ifoutlo){
              rx     -= mean;
              ry     -= mean;
              sumxx += (rx*rx);
              sumyy += (ry*ry);
              sumxy += (rx*ry);

              rx = *(xd+i);
              ry = *(xd+i+lag);
              ifouthi = (rx> -trigger)||(ry> -trigger);
              if(ifouthi){
                 rx     -= mean;
                 ry     -= mean;
                 sumxx += (rx*rx);
                 sumyy += (ry*ry);
                 sumxy += (rx*ry);
              }
           }
        }
        cd[lag+2] = sumxy/sqrt(sumxx*sumyy);
     }
  }

  cd[0] = mean;
  cd[1] = var;
  cd[2] = 1.0;

  c->np = nc+3;
  c->dt = 1.0;
  c->t1 = 0.0;

  Result(dosignal,c);   /*h#=(signal:rho)Auto-correlations*/

}

/*h#f*/ void sgnlautocor()
/*h# Calculate the sample auto-correlation of a signal with a given lag.
  h# Values which exceed a "trigger" level are skipped over and ignored
  h# in the calculation. The mean is returned in rho[0], and the variance
  h# is returned in rho[1].*/
{ SignalP x,xe,c;
  DoubleP xd,xed,cd;
  double  sumxx,sumyy,sumx,sumy,sumxy;
  double  mean,var,sum,sum2,rx,ry;
  Long    i,n,nc,np,lag,type;
  
  if (AssertStack(4,doint,dosignal,dosignal,dosignal)) StackError("signal","autocor");

  get(&c);  pop(); /*h#i(signal:rho)Will receive the correlations.*/
  get(&x);  pop(); /*h#i(signal:x)The raw data*/
  get(&xe); pop(); /*h#i(signal:xe)Same size as x: if xe[i]!=0 then skip the point*/
  get(&nc); pop(); /*h#i(int:nc)Number of correlations (0..nc)*/
  
  xd  = x->data;
  xed = xe->data;
  cd  = c->data;

  type = x->type;
  n    = x->np;

  if((nc+3)>(c->mp)) nc = c->mp - 3;

  if (type!=0){
    printa("This signal must be in the time domain signals to calculate correlation.");
    push(dosignal,c);
    push(dosignal,x);
    push(dosignal,xe);
    Resultpi(doint,&nc);
    dostop(); return;
  }

  np    = 0;
  sum   = 0.0;
  sum2  = 0.0;
  for(i=0; i<n; i++){
     if(xed[i]==0.0){
        rx = *(xd+i);
        sum2 += rx*rx;
        sum  += rx;
        np++;
     }
  }
  mean = sum/np;
  var  = ((sum2/np)-(mean*mean))*np/(np-1);
  for(lag=0; lag<=nc; lag++){
     sumxx = sumyy = sumxy = 0.0;
     for(i=0; i<(n-lag); i++){
       if((xed[i]==0.0)&&(xed[i+lag]==0.0)){
          rx = *(xd+i);
          ry = *(xd+i+lag);
          rx     -= mean;
          ry     -= mean;
          sumxx += (rx*rx);
          sumyy += (ry*ry);
          sumxy += (rx*ry);
       }
     }
     cd[lag+2] = sumxy/sqrt(sumxx*sumyy);
  }

  cd[0] = mean;
  cd[1] = var;
  cd[2] = 1.0;

  c->np = nc+3;
  c->dt = 1.0;
  c->t1 = 0.0;

  Result(dosignal,c);   /*h#=(signal:rho)Auto-correlations*/

}

/*h#f*/ void arsacfsize()

/*h# Determine the minimum size acf that must be calculated for a given
  h# model size and a set of edits (xe)*/

{ SignalP xe;
  double  *xed;
  Long    iedit,j,ju,jl,count,n,size,nm;

  if (AssertStack(2,doint,dosignal)) StackError("signal","ars_acfsize");

  get(&xe); pop(); /*h#i(signal:xe)Same size as x: set xe[i]=1 for editing*/
  get(&nm); pop(); /*h#i(int:nm)Model size = # points each side of t*/

  n   = xe->np;
  xed = xe->data;

  size = 2*nm;
  for(iedit=nm; iedit<(n-nm); iedit++){
     ju     = 1;
     count  = 0;
     while(((iedit+ju)<n)&&(count<nm)) if(xed[iedit+(ju++)]==0.0) count++; ju--;

     count =  0;
     jl    = -1;
     while(((iedit+jl)>=0)&&(count<nm)) if(xed[iedit+(jl--)]==0.0) count++; jl++;

     j = ju-jl;
     if(j>size) size = j;
  }

  Resultpi(doint,&size); /*h#o(int:size)Required size*/

}

/*h#f*/ void arscoefficients()
/*h# Calculate replacement values for unselected points in a signal using a
  h# symmetric (past and future values) autoregressive model. The
  h# autocorrelations will have been calculated beforehand.*/

{ SignalP x,coef,rho,xe,rmodel;
  OMatrixP R,r;
  Long    nm;
  double  *xd,*coefd,*rhod,*xed,*Rd,*rd,*rmodeld;
  Long    i,j,k,im,n,nc,nc1,iedit;
  double  mu,var,muvar,sum;
  int     *model,nmodel,count;
  int     ifmissing;

  if (AssertStack(5,dosignal,dosignal,dosignal,dosignal,dosignal))
      StackError("signal","ars_coefficients");

  get(&coef);   pop(); /*h#i(signal:y)*/
  get(&x);      pop(); /*h#i(signal:x)Raw data*/
  get(&xe);     pop(); /*h#i(signal:xe)Same size as x: if xe[i]!=0 then edit the point*/
  get(&rho);    pop(); /*h#i(signal:rho)Auto-correlations (with "autocor")*/
  get(&rmodel); pop(); /*h#i(signal:model)Relative indices of model*/

  coefd   = coef  ->data;
  xd      = x     ->data;
  rhod    = rho   ->data;
  xed     = xe    ->data;
  rmodeld = rmodel ->data;
  nm      = rmodel ->np;

  n = x->np;
  if(n!=(xe->np)){
     printm("xe and x must be of the same length in \"ars_coefficients\".");
     dostop();
     return;
  }

  mu    = rhod[0];
  var   = rhod[1];
  muvar = mu/var;
  rhod += 2;

  nc     = nm+1;

  R      = omatobject(nc*nc);
  r      = omatobject(nc);
  model  = (int*)malloc(nm*sizeof(int));

  Rd    = R->data;
  rd    = r->data;

  /*----- Construct model indices -----*/

  for(i=0; i<nm; i++) model[i] = nint(rmodeld[i]);
  nc1 = nm+1;

  /*----- Build correlation matrices -----*/

  *omptr(Rd,0,0,nc1) = 1./var;
  *omptr(rd,0,0,nc1) = muvar;
  for(i=1; i<nc1; i++) *omptr(Rd,i,0,nc1) = muvar;
  for(j=1; j<nc1; j++) *omptr(Rd,0,j,nc1) = muvar;
  for(i=1; i<nc1; i++){
     for(j=1; j<nc1; j++){
        k = abs(model[i-1]-model[j-1]);
        *omptr(Rd,i,j,nc1) = rhod[k];
     }
     k = abs(model[i-1]);
     *omptr(rd,i,0,nc1) = rhod[k];
  }

  /*----- Solve for the AR coefficients and edit -----*/

  R->nr = nc1;
  R->nc = nc1;
  r->nr = nc1;
  r->nc = 1;
  push(doomatrix,R);
  push(doomatrix,r);
  omtrxsolve();

  for(i=0; i<nc1; i++) coefd[i] = rd[i];;
  coef->np = nc1;
  Result(dosignal,coef); /* h#=(signal:coef)Coefficients for the AR model*/

  free(model);
  free(r->data);
  free(r);
  free(R->data);
  free(R);

}

/*h#f*/ void arsedit()
/*h# Calculate replacement values for selected points in a signal using a
  h# symmetric (past and future values) autoregressive model. The
  h# autocorrelations will have been calculated beforehand.*/

{ SignalP x,rho,xe;
  OMatrixP R,r;
  Long    nm;
  double  *xd,*rhod,*xed,*Rd,*rd;
  Long    i,j,k,im,n,nc,iedit;
  double  mu,var,muvar,sum;
  int     *model,nmodel,count;

  if (AssertStack(4,doint,dosignal,dosignal,dosignal)) StackError("signal","ars_edit");

  get(&x);   pop(); /*h#i(signal:x)Raw data*/
  get(&xe);  pop(); /*h#i(signal:xe)Same size as x: if xe[i]!=0 then edit the point*/
  get(&rho); pop(); /*h#i(signal:rho)Auto-correlations (with "autocor")*/
  get(&nm);  pop(); /*h#i(int:nm)# coefficients each side of t0 in the model*/

  xd   = x->data;
  rhod = rho->data;
  xed  = xe->data;

  n = x->np;
  if(n!=(xe->np)){
     printm("xe and x must be of the same length in \"ars_edit\".");
     dostop();
     return;
  }

  nc    = (2*nm)+1;
  mu    = rhod[0];
  var   = rhod[1];
  muvar = mu/var;
  rhod += 2;

  R     = omatobject(nc*nc);
  r     = omatobject(nc);
  model = (int*)malloc(2*nm*sizeof(int));

  Rd    = R->data;
  rd    = r->data;

  for(iedit=0; iedit<n; iedit++){
     if(xed[iedit]!=0.0){

        /*----- Construct model indices -----*/

        j      = 1;
        count  = 0;
        nmodel = 0;
        while(((iedit+j)<n)&&(count<nm)){
           if(xed[iedit+j]==0.0){model[nmodel++]=j; count++;}
           j++;
        }
        count =  0;
        j     = -1;
        while(((iedit+j)>=0)&&(count<nm)){
           if(xed[iedit+j]==0.0){model[nmodel++] = j; count++;}
           j--;
        }

       /*----- Build correlation matrices -----*/

       *omptr(Rd,0,0,nc) = 1./var;
       *omptr(rd,0,0,nc) = muvar;
       for(i=1; i<nc; i++) *omptr(Rd,i,0,nc) = muvar;
       for(j=1; j<nc; j++) *omptr(Rd,0,j,nc) = muvar;
       for(i=1; i<nc; i++){
          for(j=1; j<nc; j++){
             k = abs(model[i-1]-model[j-1]);
             *omptr(Rd,i,j,nc) = rhod[k];
          }
          k = abs(model[i-1]);
          *omptr(rd,i,0,nc) = rhod[k];
       }

       /*----- Solve for the AR coefficients and edit -----*/

       R->nr = nc;
       R->nc = nc;
       r->nr = nc;
       r->nc = 1;
       push(doomatrix,R);
       push(doomatrix,r);
       omtrxsolve();
       sum = rd[0];
       for(i=1; i<=nmodel; i++){
          sum += rd[i] * xd[iedit+model[i-1]];
       }

       xd[iedit] = sum;

    }
  }
  free(model);
  free(r->data);
  free(r);
  free(R->data);
  free(R);

  Result(dosignal,x);  /*h#=(signal:x)Edited data*/
}

/*h#f*/ void arsforecast()
/*h# Calculate replacement values for unselected points in a signal using a
  h# symmetric (past and future values) autoregressive model. The
  h# autocorrelations will have been calculated beforehand.*/

{ SignalP x,y,rho,xe;
  OMatrixP R,r,r1;
  Long    nm;
  double  *xd,*yd,*rhod,*xed,*Rd,*rd,*r1d;
  Long    i,j,k,im,n,nc,nc1,iedit;
  double  mu,var,muvar,sum;
  int     *model,*model1,nmodel,nmodel1,count;
  int     ifmissing;

  if (AssertStack(5,doint,dosignal,dosignal,dosignal,dosignal))
      StackError("signal","ars_forecast");

  get(&y);    pop(); /*h#i(signal:y)*/
  get(&x);    pop(); /*h#i(signal:x)Raw data*/
  get(&xe);   pop(); /*h#i(signal:xe)Same size as x: if xe[i]!=0 then edit the point*/
  get(&rho);  pop(); /*h#i(signal:rho)Auto-correlations (with "autocor")*/
  get(&nm);   pop(); /*h#i(int:nm)# coefficients each side of t0 in the model*/

  yd   = y->data;
  xd   = x->data;
  rhod = rho->data;
  xed  = xe->data;

  n = x->np;
  if(n!=(xe->np)){
     printm("xe and x must be of the same length in \"ars_forecast\".");
     dostop();
     return;
  }
  if((y->mp)<(x->np)){
     printm("y is too small in \"ars_forecast\".");
     dostop();
     return;
  }

  nc    = (2*nm)+1;
  mu    = rhod[0];
  var   = rhod[1];
  muvar = mu/var;
  rhod += 2;

  R      = omatobject(nc*nc);
  r      = omatobject(nc);
  r1     = omatobject(nc);
  model  = (int*)malloc(2*nm*sizeof(int));
  model1 = (int*)malloc(2*nm*sizeof(int));

  Rd    = R->data;
  rd    = r->data;
  r1d   = r1->data;

  /*----- Calculate coefficients for the  "normal" model (no missing data) -----*/

  nmodel1 = 0;
  for(i=1; i<=nm; i++) model1[nmodel1++] =  i;
  for(i=1; i<=nm; i++) model1[nmodel1++] = -i;

  *omptr(Rd,0,0,nc)  = 1./var;
  *omptr(r1d,0,0,nc) = muvar;
  for(i=1; i<nc; i++) *omptr(Rd,i,0,nc) = muvar;
  for(j=1; j<nc; j++) *omptr(Rd,0,j,nc) = muvar;
  for(i=1; i<nc; i++){
     for(j=1; j<nc; j++){
        k = abs(model1[i-1]-model1[j-1]);
        *omptr(Rd,i,j,nc) = rhod[k];
     }
     k = abs(model1[i-1]);
     *omptr(r1d,i,0,nc) = rhod[k];
  }

  R->nr  = nc;
  R->nc  = nc;
  r1->nr = nc;
  r1->nc = 1;
  push(doomatrix,R);
  push(doomatrix,r1);
  omtrxsolve();

  /*  for(i=0; i<nc; i++) printf(" %l.6f",r1d[i]); printf("\n"); */

  /*--------------------*/

  for(iedit=0; iedit<n; iedit++){
     ifmissing=0;
     if(iedit< nm     ) ifmissing=1;
     if(iedit>(n-nm-1)) ifmissing=1;
     if(!ifmissing){
        for(i=0; i<(2*nm); i++) if(xed[iedit+model1[i]]!=0.0) ifmissing=1;
     }

     if(ifmissing){

        /*----- Construct model indices -----*/

        j      = 1;
        count  = 0;
        nmodel = 0;
        while(((iedit+j)<n)&&(count<nm)){
           if(xed[iedit+j]==0.0){model[nmodel++]=j; count++;}
           j++;
        }
        count =  0;
        j     = -1;
        while(((iedit+j)>=0)&&(count<nm)){
           if(xed[iedit+j]==0.0){model[nmodel++] = j; count++;}
           j--;
        }
        nc1 = nmodel+1;

        /*----- Build correlation matrices -----*/

        *omptr(Rd,0,0,nc1) = 1./var;
        *omptr(rd,0,0,nc1) = muvar;
        for(i=1; i<nc1; i++) *omptr(Rd,i,0,nc1) = muvar;
        for(j=1; j<nc1; j++) *omptr(Rd,0,j,nc1) = muvar;
        for(i=1; i<nc1; i++){
           for(j=1; j<nc1; j++){
              k = abs(model[i-1]-model[j-1]);
              *omptr(Rd,i,j,nc1) = rhod[k];
           }
           k = abs(model[i-1]);
           *omptr(rd,i,0,nc1) = rhod[k];
        }

        /*----- Solve for the AR coefficients and edit -----*/

        R->nr = nc1;
        R->nc = nc1;
        r->nr = nc1;
        r->nc = 1;
        push(doomatrix,R);
        push(doomatrix,r);
        omtrxsolve();
        sum = rd[0];
        for(i=1; i<=nmodel; i++){
           sum += rd[i] * xd[iedit+model[i-1]];
        }

        yd[iedit] = sum;

     }
     else{
        sum = r1d[0];
        for(i=1; i<=nmodel1; i++){
           sum += r1d[i] * xd[iedit+model1[i-1]];
        }
        yd[iedit] = sum;
     }
  }

  free(model1);
  free(model);
  free(r1->data);
  free(r1);
  free(r->data);
  free(r);
  free(R->data);
  free(R);

  y->np = x->np;
  y->t1 = x->t1;
  y->dt = x->dt;
  Result(dosignal,y);
}

/*h#f*/ void arsrejects()
/*h# Extract the points from x which have been edited, as indicated by xe
  h# and append them to the "rejects" vector. Only those points indicated
  h# by the largest value in xe are extracted. This allows editing to be
  h# done in stages.*/

{ SignalP x,xe;
  VectorP rejects;
  double  *xd,*xed,*rx,*ry;
  double  t1,dt,xnew,ynew,maxe;
  Long    i,n,nr,mr;

  if (AssertStack(3,dosignal,dosignal,dovector)) StackError("signal","ars_rejects");

  get(&rejects); pop(); /*h#i(vector:rejects)Vector to receive the rejected data*/
  get(&x);       pop(); /*h#i(signal:x)Raw data*/
  get(&xe);      pop(); /*h#i(signal:xe)Same size as x: xe[i]=1 indicates editing*/

  xd   = x->data;
  xed  = xe->data;
  rx   = rejects->x;
  ry   = rejects->y;

  n    = x->np;
  t1   = x->t1;
  dt   = x->dt;
  nr   = rejects->np;
  mr   = rejects->mp;

  if(n!=(xe->np)){
     printm("xe and x must be of the same length in \"ars_edit\".");
     dostop();
     return;
  }

  maxe = 0.5;
  for(i=0; i<n; i++){
     if(xed[i]>maxe) maxe = xed[i];
  }

  for(i=0; i<n; i++){
     if(xed[i]==maxe){
        xnew = t1 + (i*dt);
        ynew = xd[i];
        rx[nr] = xnew;
        ry[nr] = ynew;
        nr++;
        rejects->np = nr;
        if(nr==mr) Result(dovector,rejects);
     }
  }

  Result(dovector,rejects); /* h#=(vector:rejects)The rejected raw data*/

}

/*h#f*/ void arsset()
/*h# Set a signal to a specified (typ. zero) value only at points
  h# designated by an editing signal (xe).*/

{ SignalP x,xe;
  double  *xd,*xed,hi,lo;
  Long    i,j,k,n;
  Long    i1,np,npold;
  double  val,t1;

  if (AssertStack(3,doreal,dosignal,dosignal)) StackError("signal","ars_set");

  get(&x);   pop(); /*h#i(signal:x)Raw data*/
  get(&xe);  pop(); /*h#i(signal:xe)Same size as x: set xe[i]=1 for editing*/
  get(&val); pop(); /*h#i(real:val)Value to place in x*/

  np = npold = x->np;

  xd   = x->data;
  xed  = xe->data;
  n    = x->np;

  if(n!=(xe->np)){
     printm("xe and x must be of the same length in \"ars_edit\".");
     dostop();
     return;
  }

  for(i=0; i<n; i++){
     if(xed[i]!=0.0) xd[i] = val;
  }

  Result(dosignal,x); /* h#=(signal:x)Modified signal*/

}

/*h#f*/ void arsresidualtrigger()
/*h# Locate points that fall outside the bounds of the "hi" and "lo" levels
  h# in a signal containing residuals. Points are picked out by searching
  h# for the maximum (pos or neg) level in a signal, checking it with the
  h# hi and lo bounds, and then zeroing out a set number of adjacent
  h# points, depending on the size of the model that generated the
  h# residuals.  The corresponding locations in "xe" are then set to
  h# "val". This "editing" signal is then used by other editing
  h# functions. Other locations in "xe" are left unchanged.*/

{ SignalP xr,xe,x;
  double  *xrd,*xed,*xd,hi,lo;
  Long    i,j,k,n,nc;
  Long    i1,i2,np,npold;
  double  r,t1,val,Max;
  int     *shadow,imax,zero,done,count;

  if (AssertStack(7,doreal,doint,doreal,doreal,dosignal,dosignal,dosignal))
  StackError("signal","ars_residualtrigger");

  get(&xe);  pop(); /*h#i(signal:xe)Same size as x: set xe[i]=1 for editing*/
  get(&xr);  pop(); /*h#i(signal:xr)residuals*/
  get(&x);   pop(); /*h#i(signal:x)raw data*/
  get(&hi);  pop(); /*h#i(real:hi)Upper cutoff*/
  get(&lo);  pop(); /*h#i(real:lo)Lower cutoff*/
  get(&nc);  pop(); /*h#i(int:nm)Number of points in model - nc points on either side.*/
  get(&val); pop(); /*h#i(real:val)Value to insert into xe*/

  np = npold = xr->np;

  xrd  = xr->data;
  xed  = xe->data;
  xd   = x->data;

  n = xr->np;
  if(n!=(xe->np)){
     if(xe->mp < xr->np){
        printm("xe is too small in \"ars_residualtrigger\".");
        dostop();
        return;
     }
     xe->np = n;
     for(i=0; i<n; i++) xed[i] = 0.0;
  }

  if((x->np)!=(xe->np)){
     printm("x and xe must be the same size in ars_residualtrigger.");
     dostop();
     return;
  }

  i1 = 0;
  t1 = xr->t1;
  if(geti1i2(&i1,&np,&t1,xr->dt,xr->mp)){
     if(i1>=npold){
        printm("Can not locate starting point in x in \"ars_residualtrigger\".");
        dostop();
        return;
     }
     if(i1+np > npold) np = npold - i1;
  }
  i2 = i1 + np; 

  shadow = (int*)malloc(np*sizeof(int));
  for(i=0; i<np; i++) shadow[i] = 0;

  do{
     done = 1;
     Max  = 0.0;
     imax = i1;
     for(i=i1; i<i2; i++){
        if(fabs(xrd[i])>Max){
           Max = fabs(xrd[i]);
           imax = i;
        }
     }

     if(Max>hi){
        done=0;
        shadow[imax-i1] = 1;
        xrd[imax] = 0.0;

        r=xd[imax]; j=1; 
        while(((imax+j)<np)&&(xd[imax+j]==r)){ shadow[imax-i1+j]=1; xrd[imax+j]=0.0; j++; }
        j = -1;
        while(((imax+j)<np)&&(xd[imax+j]==r)){ shadow[imax-i1+j]=1; xrd[imax+j]=0.0; j--; }
       
        i=imax+1; count=0;
        while((i<i2)&&(count<nc)){
           if(xed[i]==0.0){
              xrd[i] = 0.0;
              count++;
           }
           i++;
        }

        i=imax-1; count=0;
        while((i>=i1)&&(count<nc)){
           if(xed[i]==0.0){
              xrd[i] = 0.0;
              count++;
           }
           i--;
        }
     }

  }while(!done);

  for(i=i1; i<i2; i++){
     if(shadow[i-i1]!=0) xed[i] = val;
  }
  free(shadow);

  Result(dosignal,xe);
}

/*h#f*/ void arstrigger()
/*h# Locate points that fall outside the bounds of the "hi" and "lo"
  h# levels.  Then set the corresponding locations in "xe" to one. This
  h# "editing" signal is then used by other editing functions. Other
  h# locations in "xe" are left unchanged.*/

{ SignalP x,xe;
  double  *xd,*xed,hi,lo;
  Long    i,j,k,n;
  Long    i1,np,npold;
  double  r,t1,val;

  if (AssertStack(5,doreal,doreal,doreal,dosignal,dosignal)) StackError("signal","ars_trigger");

  get(&xe);  pop(); /*h#i(signal:xe)Same size as x: set xe[i]=1 for editing*/
  get(&x);   pop(); /*h#i(signal:x)Raw data*/
  get(&hi);  pop(); /*h#i(real:hi)Upper cutoff*/
  get(&lo);  pop(); /*h#i(real:lo)Lower cutoff*/
  get(&val); pop(); /*h#i(real:val)Value to insert into xe*/

  np = npold = x->np;

  xd   = x->data;
  xed  = xe->data;

  n = x->np;
  if(n!=(xe->np)){
     if(xe->mp < x->np){
        printm("xe is too small in \"ars_edit\".");
        dostop();
        return;
     }
     xe->np = n;
     for(i=0; i<n; i++) xed[i] = 0.0;
  }

  i1 = 0;
  t1 = x->t1;
  if(geti1i2(&i1,&np,&t1,x->dt,x->mp)){
     if(i1>=npold){
        printm("Can not locate starting point in x in \"ars_trigger\".");
        dostop();
        return;
     }
     if(i1+np > npold) np = npold - i1;
  } 
  for(i=i1; i<(i1+np); i++){
     r = xd[i];
     if((r<lo)||(r>hi)) xed[i] = val;
  }
  Result(dosignal,xe);
}



/*h#f*/ void dotcirc()
/*h# Dot product of two signals as one is rotated around.*/

{ SignalP x,y,z;
  double  *xd,*yd,*zd,sum;
  Long    i,j,ii,jj,nx,ny,nz;

  if (AssertStack(3,dosignal,dosignal,dosignal)) StackError("signal","dotcirc");

  get(&z);   pop(); /*h#i(signal:z)Workspace to receive the result*/
  get(&y);   pop(); /*h#i(signal:y)Raw data*/
  get(&x);   pop(); /*h#i(signal:x)Raw data*/

  xd = x->data;
  yd = y->data;
  zd = z->data;

  nx = x->np;
  ny = y->np;

  for(i=0; i<ny; i++){
     sum = 0.0;
     ii  = (i+ny-nx+1)%ny;
     jj  = 0;
     for(j=0; j<nx; j++){
        sum += xd[jj]*yd[ii];
        ii = (ii+1)%ny;
        jj = (jj+1)%nx;
     }
     zd[i] = sum;
  }
  z->t1 = y->t1;
  z->dt = y->dt;
  z->np = y->np;

  Result(dosignal,z); /*h#=(signal:z)Result*/
}

/* -----------------------------------------------------
   Routines for plotting contours
   ----------------------------------------------------- */

void edgeid(iedge,i1,j1,i2,j2,s1,l1,nsr,nsc)
Long iedge,nsr,nsc,*i1,*j1,*i2,*j2,*s1,*l1;
{ Long i,j;

  if(iedge>(2*(nsr+nsc))){
     i = (iedge - 1 - (2*(nsr+nsc))) / nsc;
     j = (iedge - 1 - (2*(nsr+nsc))) % nsc;

     *i1 = i+1;  *i2 = *i1;
     *j1 = j;    *j2 = *j1+1;
     *l1 = 3;    *s1 = (i*nsc)+j+1;
  }
  else if(iedge<=nsc){
     *i1 = 0;        *i2 = 0;
     *j1 = iedge-1;  *j2 = iedge;
     *l1 = 1;        *s1 = iedge;
  }
  else if(iedge<=(2*nsc)){
     *i1 = nsr;          *i2 = nsr;
     *j1 = iedge-1-nsc;  *j2 = *j1 + 1;
     *l1 = 3;            *s1 = (nsr-1)*nsc + *j2;
  }
  else if(iedge<=((2*nsc)+nsr)){
     *i1 = iedge-1-(2*nsc); *i2 = *i1 + 1;
     *j1 = 0;               *j2 = 0;
     *l1 = 4;               *s1 = (*i1)*nsc + 1;
  }
  else if(iedge<=(2*(nsr+nsc))){
     *i1 = iedge-1-(2*nsc)-nsr;  *i2 = *i1+1;
     *j1 = nsc;                  *j2 = nsc;
     *l1 = 2;                    *s1 = ((*i1)+1)*nsc;
  }

}

Long getedge1(s1,l1,nsr,nsc)
Long s1,l1,nsr,nsc;
{ Long i,j,id;

  i = (s1-1)/nsc;
  j = (s1-1)%nsc;

  if(l1==1){
     if(s1<=nsc){
        id = j+1;
     }
     else{
        id = ((i-1)*nsc)+j + (2*(nsr+nsc)) + 1;
     }
  }
  else if(l1==2){
     if(j==(nsc-1)){
        id = (2*nsc)+nsr+i+1;
     }
     else{
        id = 0;
     }
  }
  else if(l1==3){
     if(i==(nsr-1)){
        id = j+nsc+1;
     }
     else{
        id = (i*nsc) + j + (2*(nsr+nsc)) + 1;
     }
  }
  else if(l1==4){
     if(j==0){
        id = 2*nsc + i + 1;
     }
     else{
        id = 0;
     }
  }
  return(id);
}

/*h#f*/ void getedge()
/*h# This command is waiting for further documentation.*/
{ Long s1,l1,nsr,nsc;
  Long i,j;
  Long id;

  Stack(4); AssertS(doint,doint,doint,doint);
  if(stkerror) StackError("matrix","edge"); 

  get(&nsc); pop(); /*h#i(int:nsc)*/
  get(&nsr); pop(); /*h#i(int:nsr)*/
  get(&l1);  pop(); /*h#i(int:l1)*/
  get(&s1);  pop(); /*h#i(int:s1)*/

  id = getedge1(s1,l1,nsr,nsc);

  Resultpi(doint,&id); /*h#o(int:id)*/
}

/*h#f*/ void findedge()
/*h# This command is waiting for further documentation.*/
{ OMatrixP M;
  SignalP edges,x,y;
  DoubleP Mp,Ep,xp,yp;
  double  level,x1,x2,y1,y2,z1,z2,xx,yy;
  Long    ssearch;
  Long    Mr,Mc,En,nsr,nsc,n,n1,ned;
  Long    i,j;
  Long    i1,j1,i2,j2,b;
  Long    found;
  Long    s1,l1;

  Stack(6); AssertS(doint,doreal,dosignal,dosignal,dosignal,doomatrix);
  if(stkerror) StackError("matrix","find_edge"); 

  get(&M);       pop(); /*h#i(matrix:M)*/
  get(&y);       pop(); /*h#i(signal:y)*/
  get(&x);       pop(); /*h#i(signal:x)*/
  get(&edges);   pop(); /*h#i(signal:edges)*/
  get(&level);   pop(); /*h#i(real:level)*/
  get(&ssearch); pop(); /*h#i(int:ssearch)*/

  xp  = x->data;
  yp  = y->data;
  Mp  = M->data;
  Mr  = M->nr;
  Mc  = M->nc;
  nsr = Mr-1;
  nsc = Mc-1;

  Ep = edges->data;
  n  = nsc*(nsr+1) + 2*nsr;
  n1 = n+1;

  if(edges->np != n1){
     if(edges->mp < (n+1)){
        push(doint,&n1);
        push(dosignal,edges);
        storing = 1;
        getmp();
     }
     edges->np = n1;
     push(dosignal,edges);
     sgnlzero();
  }

  while(ssearch <= n){
     if(Ep[ssearch]<1.0){
        Ep[ssearch] = 2.0;
        edgeid(ssearch,&i1,&j1,&i2,&j2,&s1,&l1,Mr-1,Mc-1);
        z1 = *omptr(Mp,i1,j1,Mr);
        z2 = *omptr(Mp,i2,j2,Mr);
        if(((z1<=level)&&(level<z2))||((z2<=level)&&(level<z1))){
           found = 1;
           x1    = xp[j1];  y1 = yp[i1];
           x2    = xp[j2];  y2 = yp[i2];
           xx    = ((level-z1)/(z2-z1))*(x2-x1) + x1;
           yy    = ((level-z1)/(z2-z1))*(y2-y1) + y1;

           push(doint,&s1);
           push(doint,&l1);
           push(doreal,&xx);
           push(doreal,&yy);
           push(doint,&ssearch);
           push(doboolean,&found);

           return;
        }
     }
     ssearch++;
  }
  found = 0;
  Resultpb(doboolean,&found); /*h#o(boolean:found)*/

}

void nextside(xp,yp,mp,mr,mc,x,y,level,square,line)
DoubleP  xp,yp,mp;
double   *x,*y,level;
Long     square,*line,mc;
{ double  z1,z2,z3,z4;
  double  x1,x2,y1,y2,a1,a2;
  Long    i1,i2,i3,i4;
  Long    j1,j2,j3,j4;
  Long    id,nsr,nsc,Mc;
  Long    s2,l2;

  s2 =  square;
  l2 = *line;

  nsr = mr - 1;
  nsc = mc - 1;

  i1 = (s2-1)/nsc; i2 = i1;   i3 = i1+1; i4 = i3;
  j1 = (s2-1)%nsc; j2 = j1+1; j3 = j2;   j4 = j1;

  z1 = *omptr(mp,i1,j1,mr);
  z2 = *omptr(mp,i2,j2,mr);
  z3 = *omptr(mp,i3,j3,mr);
  z4 = *omptr(mp,i4,j4,mr);

  if(l2==1){
     if(((z1<=level)&&(level<z3))||((z3<=level)&&(level<z1))){
        if(((z1<=level)&&(level<z4))||((z4<=level)&&(level<z1)))
           l2 = 4; else l2 = 3;
     } else l2 = 2;
  }
  else if(l2==2){
     if(((z1<=level)&&(level<z3))||((z3<=level)&&(level<z1))){
        if(((z1<=level)&&(level<z4))||((z4<=level)&&(level<z1)))
           l2 = 4; else l2 = 3;
     } else l2 = 1;
  }
  else if(l2==3){
     if(((z1<=level)&&(level<z3))||((z3<=level)&&(level<z1))){
        if(((z1<=level)&&(level<z2))||((z2<=level)&&(level<z1)))
           l2 = 1; else l2 = 2;
     } else l2 = 4;
  }
  else{
     if(((z1<=level)&&(level<z3))||((z3<=level)&&(level<z1))){
        if(((z1<=level)&&(level<z2))||((z2<=level)&&(level<z1)))
           l2 = 1; else l2 = 2;
     } else l2 = 3;
  }

  if(l2==1){
     x1 = xp[j1]; y1 = yp[i1]; x2 = xp[j2]; y2 = yp[i2]; a1 = z1; a2 = z2;
  }
  else if(l2==2){
     x1 = xp[j2]; y1 = yp[i2]; x2 = xp[j3]; y2 = yp[i3]; a1 = z2; a2 = z3;
  }
  else if(l2==3){
     x1 = xp[j3]; y1 = yp[i3]; x2 = xp[j4]; y2 = yp[i4]; a1 = z3; a2 = z4;
  }
  else{
     x1 = xp[j4]; y1 = yp[i4]; x2 = xp[j1]; y2 = yp[i1]; a1 = z4; a2 = z1;
  }

  *line = l2;
  *x    = ((level-a1)/(a2-a1))*(x2-x1) + x1;
  *y    = ((level-a1)/(a2-a1))*(y2-y1) + y1;
  
}

void nextsquare(s2,l2,nsr,nsc)
Long *s2,*l2;
Long nsr,nsc;
{ Long i,j;
  Long s,l;

  s = *s2;
  l = *l2;
  i = (s-1)/nsc;
  j = (s-1)%nsc;

  if((l)==1){
     if(i==0){ *s2 = 0; }
     else{ *s2 = (i-1)*nsc + j + 1;  *l2 = 3; }
  }
  else if(l==2){
     if(j==(nsc-1)){ *s2 = 0; }
     else{ *s2 = i*nsc + j + 2; *l2 = 4; }
  }
  else if(l==3){
     if(i==(nsr-1)){ *s2 = 0; }
     else{ *s2 = (i+1)*nsc + j + 1; *l2 = 1; }
  }
  else{
     if(j==0){ *s2 = 0; }
     else{ *s2 = i*nsc + j; *l2 = 2; }
  }
}

/*h#f*/ void traversecontour()
/*h# This command is waiting for further documentation.*/
{ OMatrixP xyc;
  SignalP xcor,ycor,edges;
  VectorP con;
  DoubleP xp,yp,mp,conx,cony,ep;
  Long    s1,s2,l1,l2,id;
  Long    i1,j1,i2,j2,nsr,nsc,mr,mc,conn;
  double  x,y,level;

  get(&xyc);   pop(); /*h#i(matrix:xyc)  */
  get(&ycor);  pop(); /*h#i(signal:ycor) */
  get(&xcor);  pop(); /*h#i(signal:xcor) */
  get(&con);   pop(); /*h#i(vector:con)  */
  get(&edges); pop(); /*h#i(signal:edges)*/
  get(&level); pop(); /*h#i(real:level)  */
  get(&l1);    pop(); /*h#i(int:l1)      */
  get(&s1);    pop(); /*h#i(int:s1)      */

  s2 = s1;
  l2 = l1;

  conn = con->np;
  conx = con->x;
  cony = con->y;
  xp   = xcor->data;
  yp   = ycor->data;
  ep   = edges->data;
  mp   = xyc->data;
  mr   = xyc->nr;
  mc   = xyc->nc;


  nsr  = mr-1;
  nsc  = mc-1;

  do{
     nextside(xp,yp,mp,mr,mc,&x,&y,level,s2,&l2);
     id = getedge1(s2,l2,nsr,nsc);
     ep[id] = 2.0;
     conx[conn] = x;
     cony[conn] = y;
     conn++;
     con->np = conn;
     nextsquare(&s2,&l2,nsr,nsc);
  }
  while(!((s2==0)||(s1==s2))&&(conn<(con->mp - 1)));

}

/* -----------------------------------------------------
   Routines for working with Bezier curves
   ----------------------------------------------------- */

/*h#f*/ void cdfunique()
/*h# This command is waiting for further documentation.*/
{ VectorP vin;
  DoubleP x,y,vxf,vyf,vx,vy,vxp,vyp;
  Long    n,i,nx;
  double  x1,y1,x2,y2;

  get(&vin); pop(); /*h#i(vector:vin)*/

  x = vin->x;
  y = vin->y;
  n = vin->np;

  vxf = vx = vxp = (DoubleP)malloc(n*sizeof(double));
  vyf = vy = vyp = (DoubleP)malloc(n*sizeof(double));

  i  = 1;
  nx  = 0;
  x1 = x[0]; 
  y1 = y[0];

  while(i<n){
     while(x[i]==x1) i++; 
     *vxp++ = x1;
     *vyp++ = (y[i-1]+y1)/2;
     nx++;
     x1 = x[i];
     y1 = y[i];
  }

  for(i=0; i<nx; i++){
     *x++ = *vx++;
     *y++ = *vy++;
  }
  vin->np = nx;

  free(vyf);
  free(vxf);

  Result(dovector,vin); /*h#=(vector:vin)*/

}
  
/*h#f*/ void beziermonotone()
/*h# This command is waiting for further documentation.*/
{ VectorP vin;
  DoubleP x,y,xs,ys,xi1,yi1,xi2,yi2,a;
  DoubleP xf,yf,xt,yt;
  Long    n,m,i,j;

  get(&vin); pop(); /*h#i(vector:vin)*/

  x = vin->x;
  y = vin->y;
  n = vin->np;

  xs  = (DoubleP)malloc(n*sizeof(double));
  ys  = (DoubleP)malloc(n*sizeof(double));
  xi1 = (DoubleP)malloc(n*sizeof(double));
  yi1 = (DoubleP)malloc(n*sizeof(double));
  xi2 = (DoubleP)malloc(n*sizeof(double));
  yi2 = (DoubleP)malloc(n*sizeof(double));
  a   = (DoubleP)malloc(n*sizeof(double));

  xf=x; xt=xs; for(i=0; i<n; i++) *xt++ = *xf++;
  yf=y; yt=ys; for(i=0; i<n; i++) *yt++ = *yf++;

  m = 3*(n-1) + 1;

  push(doint,&m);
  push(dovector,&vin);
  storing=1;
  getmp();

  for(i=1; i<(n-1); i++){
     a[i] = (   atan((xs[i+1]-xs[i  ])/(ys[i+1]-ys[i  ]))
              + atan((xs[i  ]-xs[i-1])/(ys[i  ]-ys[i-1])) )/2;
  }
  a[0]   = 2*atan((xs[  1]-xs[  0])/(ys[  1]-ys[  0]))-a[  1];
  a[n-1] = 2*atan((xs[n-1]-xs[n-2])/(ys[n-1]-ys[n-2]))-a[n-2];


  for(i=0; i<n; i++){
     if(a[i]<0.0)    a[i] = 0.0;
     if(a[i]>(pi/2)) a[i] = pi/2;
  }
  for(i=0; i<n; i++) a[i] = tan(a[i]);

  for(i=0; i<(n-1); i++){
     yi1[i] = yi2[i] = (xs[i+1]-xs[i]+ys[i]*a[i]-ys[i+1]*a[i+1])/(a[i]-a[i+1]);
     xi1[i] = xi2[i] = xs[i]+a[i]*(yi1[i]-ys[i]);
  }

  for(i=0; i<(n-1); i++){
     if(   (xi1[i]<xs[i  ]) 
        || (xi1[i]>xs[i+1])
        || (yi1[i]<ys[i  ])
        || (yi1[i]>ys[i+1])){

        xi1[i] = xi2[i] = (xs[i]+xs[i+1])/2;
        yi1[i] = ys[i  ] + (xi1[i]-xs[i])/a[i];
        yi2[i] = ys[i+1] - (xs[i+1]-xi1[i])/a[i+1];
     }
  }

  j=0;
  for(i=0; i<(n-1); i++){
     x[j  ] = xs[i];
     x[j+1] = xs[i  ] + .5*(xi1[i  ]-xs[i]);
     x[j+2] = xs[i+1] - .5*(xs[i+1]-xi2[i]);
     
     y[j  ] = ys[i];
     y[j+1] = ys[i  ] + .5*(yi1[i  ]-ys[i]);
     y[j+2] = ys[i+1] - .5*(ys[i+1]-yi2[i]);

     j += 3;
  }
  x[j] = xs[n-1];
  y[j] = ys[n-1];

  vin->np = 3*(n-1)+1;

  free(a);
  free(yi2);
  free(xi2);
  free(yi1);
  free(xi1);
  free(ys);
  free(xs);

  Result(dovector,vin); /*h#=(vector:vin)*/
}

/*h#f*/ void bezier()
/*h# This command is waiting for further documentation.*/
{ VectorP vin,vout;
  DoubleP vinx,viny,voutx,vouty;
  Long    i,n,vinn,voutn;
  double  xmin,xmax;
  double  len,x1,y1,x2,y2;

  get(&vout); pop(); /*h#i(vector:vout)*/
  get(&vin);  pop(); /*h#i(vector:vin)*/
  get(&n);    pop(); /*h#i(int:n)*/
  get(&xmax); pop(); /*h#i(real:xmax)*/
  get(&xmin); pop(); /*h#i(real:xmin)*/

  vinx  = vin->x;
  viny  = vin->y;
  vinn  = vin->np;
  voutx = vout->x;
  vouty = vout->y;
  voutn = vout->np;
  
  len = 0.0;
  for(i=0; i<(vinn-1); i++){
    x1 = vinx[i  ];
    x2 = vinx[i+1];
    y1 = viny[i  ];
    y2 = viny[i+1];
    len += sqrt((x2-x1)*(x2-x1) + (y2-y1)*(y2-y1));
  }

}
