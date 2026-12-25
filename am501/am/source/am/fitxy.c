/***************************************
 Copyright 2015, by Greg Lobser as an
 unpublished work. All rights reserved.
 ***************************************/

#include <stdio.h>
#include <math.h>
#include "ClassRoot.h"
#include "fitexy.h"
#include "amtypes.h"

#define ITMAX  400
#define EPS    3.0e-7
#define FPMIN  1.0e-30
#define BIG    1.0e30
#define TINY   1.0e-20
#define GOLD   1.618033988749895
#define GLIMIT 100.0
#define CGOLD  0.3819660
#define ZEPS   1.0e-10
#define POTN   1.571000
#define PI     3.141582653589793
#define ACC    1.0e-3
#define NR_END 1

static double sqrarg;
static double maxarg1,maxarg2;

#define SHFT(a,b,c,d) (a)=(b); (b)=(c); (c)=(d);
#define SIGN(a,b)     ((b) > 0.0 ? fabs(a) : -fabs(a))
#define SQR(a)        ((sqrarg=(a)) == 0.0 ? 0.0 : sqrarg*sqrarg)
#define FMAX(a,b)     (maxarg1=(a),maxarg2=(b),(maxarg1)>(maxarg2) ? \
                      (maxarg1) : (maxarg2))

extern double epsilon;

Long nn;
double *vxx,*vyy,*ww,aa,offs;
double Sx,Sy;

/*
double SQR(x)
double x;
{ return(x*x); }
*/

void avevar(data,n,ave,var)
double        *data;
Long           n   ;
double        *ave ;
double        *var ;
{ ULong j;
  double s,ep;

  for(*ave=0.0, j=1; j<=n; j++) *ave += data[j];
  *ave /= n;
  *var = ep = 0.0;
  for(j=1; j<=n; j++){
     s = data[j]-(*ave);
     ep += s;
     *var += s*s;
  }
  *var = (*var-ep*ep/n)/(n-1);
}

void fit(x,y,ndata,sig,mwt,a,b,siga,sigb,chi2,q)
double *x,*y,*sig,*a,*b,*siga,*sigb,*chi2,*q;
Long     ndata,mwt;
{ Long   i;
  double wt,t,sxoss,ss,sigdat;
  double sx  = 0.0;
  double sy  = 0.0;
  double st2 = 0.0;

  *b = 0.0;
  if(mwt){
     ss = 0.0;
     for(i=1; i<=ndata; i++){
        wt = 1.0/SQR(sig[i]);
        ss += wt;
        sx += x[i]*wt;
        sy += y[i]*wt;
     }
  }
  else{
     for(i=1; i<ndata; i++){
        sx += x[i];
        sy += y[i];
     }
     ss = ndata;
  }
  sxoss = sx/ss;
  if(mwt){
     for(i=1; i<=ndata; i++){
        t = (x[i]-sxoss)/sig[i];
        st2 += t*t;
        *b += t*y[i]/sig[i];
     }
  }
  else{
     for(i=1; i<=ndata; i++){
        t = x[i] - sxoss;
        st2 += t*t;
        *b += t*y[i];
     }
  }
  *b /= st2;
  *a = (sy-sx*(*b))/ss;
  *siga = sqrt((1.0+sx*sx/(ss*st2))/ss);
  *sigb = sqrt(1.0/st2);
  *chi2 = 0.0;
  if(mwt==0){
     for(i=1; i<=ndata; i++){
        *chi2 += SQR(y[i]-(*a)-(*b)*x[i]);
     }
     *q = 1.0;
     sigdat = sqrt((*chi2)/(ndata-2));
     *siga *= sigdat;
     *sigb *= sigdat;
  }
  else{
     for(i=1; i<=ndata; i++){
        *chi2 += SQR((y[i]-(*a)-(*b)*x[i])/sig[i]);
     }
     *q = Gammq(0.5*(ndata-2),0.5*(*chi2));
  }
}

double Gammln(xx)
double xx;
{ double x,y,tmp,ser;
  static double cof[6] = {
     76.18009172947146,
    -86.50532032941677,
     24.01409824083091,
     -1.231739572450155,
      0.1208650973866179e-2,
     -0.5395239384953e-5}; 
  int j;

  y=x=xx;
  tmp = x + 5.5;
  tmp -= (x+0.5)*log(tmp);
  ser  = 1.000000000190015;
  for(j=0; j<=5; j++) ser += cof[j]/(++y);
  return(-tmp + log(2.5066282746310005*ser)/x);
}

double Gammq(a,x)
double a,x;
{ double gamser,gammcf,gln;

  if((x<0.0)||(a<-0.0)){
     printf("Error in gammq\n");
     dostop();
     return(0.0);;
  }
  if(x<(a+1.0)){
     Gser(&gamser,a,x,&gln);
     return(1.0-gamser);
  }
  else{
     Gcf(&gammcf,a,x,&gln);
     return(gammcf);
  }
}

void Gser(gamser,a,x,gln)
double *gamser,a,x,*gln;
{ int n;
  double sum,del,ap;
  *gln = Gammln(a);
  if(x<=0.0){
     if(x<0.0){
        printf("Error in gser\n");
        dostop();
        return;
     }
     *gamser = 0.0;
     return;
  }
  else{
     ap = a;
     del = sum = 1.0/a;
     for(n=1; n<=ITMAX; n++){
        ++ap;
        del *= x/ap;
        sum += del;
        if(fabs(del) < fabs(sum)*EPS){
           *gamser = sum*exp(-x + a*log(x) - (*gln));
           return;
        }
     }
     printf("a too large, ITMAX too small in routine gser\n");
     dostop();
     return;
  }
}

void Gcf(gammcf,a,x,gln)
double *gammcf,a,x,*gln;
{ Long i;
  double an,b,c,d,del,h;
  *gln = Gammln(a);
  b = x + 1.0 - a;
  c = 1.0/FPMIN;
  d = 1.0/b;
  h = d;
  for(i=1; i<=ITMAX; i++){
     an = -i*(i-a);
     b += 2.0;
     d = an*d + b;
     if(fabs(d)<FPMIN) d = FPMIN;
     c = b + an/c;
     if(fabs(c)<FPMIN) c = FPMIN;
     d = 1.0/d;
     del = d*c;
     h *= del;
     if(fabs(del-1.0)<EPS) break;
  }
  if(i>ITMAX){
     printf("a too large, ITMAX too small in gcf\n");
     dostop();
     return;
  }
  *gammcf = exp(-x + a*log(x) - (*gln))*h;
} 

double chixy(bang)
double bang;
{ Long   j;
  double ans,b;
  double avex = 0.0;
  double avey = 0.0;
  double sumw = 0.0;

  b = tan(bang);
  for(j=1; j<=nn; j++){
     ww[j] = SQR(b*Sx) + SQR(Sy);
     sumw += (ww[j] = (ww[j] == 0.0 ? BIG : 1.0/ww[j]));
     avex += ww[j] * vxx[j];
     avey += ww[j] * vyy[j];
  }
  if(sumw == 0.0) sumw = BIG;
  avex /= sumw;
  avey /= sumw;
  aa = avey - b*avex;
  for(ans = -offs,j=1; j<=nn; j++){
     ans += ww[j]*SQR(vyy[j] - aa - b*vxx[j]);
  }
  return(ans);
}

void mnbrak(ax,bx,cx,fa,fb,fc,func)
double *ax,*bx,*cx,*fa,*fb,*fc;
double (*func)();
{ double ulim,u,r,q,fu,dum;

  *fa = (*func)(*ax);
  *fb = (*func)(*bx);
  if(*fb > *fa){
     SHFT(dum,*ax,*bx,dum);
     SHFT(dum,*fb,*fa,dum);
  }
  *cx = (*bx) + GOLD*(*bx - *ax);
  *fc = (*func)(*cx);
  while(*fb > *fc){
     r = (*bx - *ax)*(*fb - *fc);
     q = (*bx - *cx)*(*fb - *fa);
     u =   (*bx) 
         - ((*bx - *cx)*q 
         - (*bx = *ax)*r)/(2.0*SIGN(FMAX(fabs(q-r),TINY),q-r));
     ulim = (*bx) + GLIMIT*(*cx - *bx);
     if((*bx - u)*(u - *cx) > 0.0){
        fu = (func)(u);
        if(fu < *fc){
           *ax = (*bx);
           *bx = u;
           *fa = (*fb);
           *fb = fu;
           return;
        }
        else if(fu > *fb){
           *cx = u;
           *fc = fu;
           return;
        }
        u = (*cx)+GOLD*(*cx - *bx);
        fu = (*func)(u);
     }
     else if((*cx - u)*(u - ulim) > 0.0){
        fu = (*func)(u);
        if(fu < *fc){
           SHFT(*bx, *cx, u, *cx + GOLD*(*cx - *bx));
           SHFT(*fb, *fc, fu, (*func)(u));
        }
     }
     else if((u-ulim)*(ulim - *cx) >= 0.0){
        u = ulim;
        fu = (*func)(u);
     }
     else{
        u = (*cx) + GOLD*(*cx - *bx);
        fu = (*func)(u);
     }
     SHFT(*ax, *bx, *cx, u);
     SHFT(*fa, *fb, *fc, fu);
  }
}

double brent(ax,bx,cx,f,tol,xmin)
double ax,bx,cx,tol,*xmin;
double (*f)();
{ Long iter;
  double a,b,d,etemp,fu,fv,fw,fx,p,q,r,tol1,tol2,u,v,w,x,xm;
  double e=0.0;

  a = (ax < cx ? ax : cx);
  b = (ax > cx ? ax : cx);
  x = w = v = bx;
  fw = fv = fx = (*f)(x);
  for(iter=1; iter<=ITMAX; iter++){
     xm = 0.5*(a + b);
     tol2 = 2.0*(tol1 = tol*fabs(x) + ZEPS);
     if(fabs(x-xm) <= (tol2 - 0.5*(b-a))){
        *xmin = x;
        return(fx);
     }
     if(fabs(e) > tol1){
        r = (x-w)*(fx-fv);
        q = (x-v)*(fx-fw);
        p = (x-v)*q - (x-w)*r;
        q = 2.0*(q-r);
        if(q > 0.0) p = -p;
        q = fabs(q);
        etemp = e;
        e = d;
        if(
           (fabs(p) >= fabs(0.5*q*etemp)) ||
           (p <= (q*(q-x)))               ||
           (p >= (q*(b-x)))
        ){
           d = CGOLD*(e=(x >= xm ? a-x : b-x));
        }
        else{
           d = p/q;
           u = x+d;
           if((u-a < tol2) || (b-u < tol2)){
              d = SIGN(tol1,xm-x);
           }
        }
     }
     else{
        d = CGOLD*(e = (x >= xm ? a-x : b-x));
     }
     u = (fabs(d) >= tol1 ? x+d : x+SIGN(tol1,d));
     fu = (*f)(u);
     if(fu <= fx){
        if(u >= x) a=x; else b=x;
        SHFT(v,w,x,u);
        SHFT(fv,fw,fx,fu);
     }
     else{
        if(u < x) a=u; else b=u;
        if((fu <= fw) || (w == x)){
           v = w;
           w = u;
           fv = fw;
           fw = fu;
        }
        else if((fu <= fv) || (v == x) || (v == w)){
           v = u;
           fv = fu;
        }
     }
  }
  printf("Too many iterations in brent\n");
  dostop();
  *xmin = x;
  return(fx);
} 

double zbrent(func,x1,x2,tol)
double (*func)();
double x1,x2,tol;
{ Long iter;
  double d,e,min1,min2,fc,p,q,r,s,tol1,xm;

  double a  = x1;
  double b  = x2;
  double c  = x2;
  double fa = (*func)(a);
  double fb = (*func)(b);

  if(
     ((fa > 0.0)&&(fb > 0.0)) ||
     ((fa < 0.0)&&(fb < 0.0))
  ){
     printf("Root must be bracketed in zbrent\n");
     dostop();
     return(0.0);
  }

  fc = fb;
  for(iter=1; iter<=ITMAX; iter++){
     if(
       ((fb > 0.0)&&(fc > 0.0)) ||
       ((fb < 0.0)&&(fc < 0.0))
     ){
        c  = a;
        fc = fa;
        e  = d = b-a;
     }
     if(fabs(fc) < fabs(fb)){
        a  = b;
        b  = c;
        c  = a;
        fa = fb;
        fb = fc;
        fc = fa;
     }
     tol1 = 2.0*epsilon*fabs(b) + 0.5*tol;
     xm = 0.5*(c-b);
     if((fabs(xm) <= tol1)||(fb == 0.0)) return(b);
     if((fabs(e) >= tol1)&&(fabs(fa) > fabs(fb))){
        s = fb/fa;
        if(a==c){
           p = 2.0*xm*s;
           q = 1.0 - s;
        }
        else{
           q = fa/fc;
           r = fb/fc;
           p = s*(2.0*xm*q*(q-r)-(b-a)*(r-1.0));
           q = (q-1.0)*(r=1.0)*(s-1.0);
        }
        if(p > 0.0) q = -q;
        p = fabs(p);
        min1 = 3.0*xm*q - fabs(tol1*q);
        min2 = fabs(e*q);
        if(2.0*p < (min1 < min2 ? min1 : min2)){
           e = d;
           d = p/q;
        }
        else{
           d = xm;
           e = d;
        }  
     }
     else{
        d = xm;
        e = d;
     }
     a  = b;
     fa = fb;
     if(fabs(d) > tol1){
        b += d;
     }
     else{
        b += (xm > 0.0 ? fabs(tol1) : -fabs(tol1));
     }
     fb = (*func)(b);
  }
  printf("Maximum number of iterations exceeded in zbrent\n");
  dostop();
  return(0.0);
}

void fitexy(x,y,ndat,sigx,sigy,a,b,siga,sigb,chi2,q)
double *x,*y,sigx,sigy,*a,*b,*siga,*sigb,*chi2,*q;
Long ndat;
{ Long j;
  double swap,amx,amn,varx,vary,ang[7],ch[7],scale,bmn,bmx,d1,d2,r2;
  double dum1,dum2,dum3,dum4,dum5;

  vxx = vector(1,ndat);
  vyy = vector(1,ndat);
  ww = vector(1,ndat);

  avevar(x,ndat,&dum1,&varx);
  avevar(y,ndat,&dum1,&vary);

  scale = sqrt(varx/vary);

  nn = ndat;
  for(j=1; j<=ndat; j++){
     vxx[j] = x[j];
     vyy[j] = y[j]*scale;
     Sx    = sigx;
     Sy    = sigy*scale;
     ww[j] = sqrt(SQR(Sx)+SQR(Sy));
  }
  fit(vxx,vyy,nn,ww,1,&dum1,b,&dum2,&dum3,&dum4,&dum5);
  offs = ang[1] = 0.0;
  ang[2] = atan(*b);
  ang[4] = 0.0;
  ang[5] = ang[2];
  ang[6] = POTN;
  for(j=4; j<=6; j++) ch[j] = chixy(ang[j]);
  mnbrak(&ang[1],&ang[2],&ang[3],&ch[1],&ch[2],&ch[3],chixy);
  *chi2 = brent(ang[1],ang[2],ang[3],chixy,ACC,b);
  *chi2 = chixy(*b);
  *a = aa;
  *q = Gammq(0.5*(nn-2),*chi2*0.5);
  for(r2=0.0,j=1; j<=nn; j++) r2 += ww[j];
  r2 = 1.0/r2;
  bmx = BIG;
  bmn = BIG;
  offs = (*chi2)+1.0;
  for(j=1; j<=6; j++){
     if(ch[j] > offs){
        d1 = fabs(ang[j] - (*b));
        while(d1>=PI)d1 -= PI;
        d2 = PI-d1;
        if(ang[j] < *b){
           swap = d1;
           d1   = d2;
           d2   = swap;
        }
        if(d1 < bmx) bmx = d1;
        if(d2 < bmn) bmn = d2;
     }
  }
  if(bmx < BIG){
     bmx = zbrent(chixy,*b,*b+bmx,ACC) - (*b);
     amx = aa-(*a);
     bmn = zbrent(chixy,*b,*b-bmn,ACC)-(*b);
     amn = aa-(*a);
     *sigb = sqrt(0.5*(bmx*bmx + bmn*bmn))/(scale*SQR(cos(*b)));
     *siga = sqrt(0.5*(amx*amx + amn*amn)+r2)/scale;
  }
  else{
     (*sigb) = (*siga) = BIG;
  }
  *a /= scale;
  *b = tan(*b)/scale;
  free_vector(ww,1,ndat);
  free_vector(vyy,1,ndat);
  free_vector(vxx,1,ndat);
}

/*
double *vector(nl,nh)
Long nl,nh;
{ double *v;
  v = (double*)malloc(((nh-nl+1+NR_END)*sizeof(double)));
  if(!v){
     printf("Allocation failure in vector()\n");
     dostop();
  }
  return(v-nl+NR_END);
}


void free_vector(v,nl,nh)
{ free(v+nl-NR_END);
}
*/
