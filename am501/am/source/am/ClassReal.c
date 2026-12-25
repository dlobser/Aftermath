/***************************************
 Copyright 2015, by Greg Lobser as an
 unpublished work. All rights reserved.
 ***************************************/

#include <stdio.h>
#include <stdlib.h>
// #include <malloc.h>
#include <memory.h>
#include <math.h>
#include "errormsg.h"
#include "global.h"
#include "ClassRealP.h"
#include "ClassRoot.h"
#include "must.h"

DictP    dictreal;
MessageP doreal;

#define MAXIT 100
#define EPS   3.0e-7
#define FPMIN 1.0e-30

void ClassRealInit()
{ doreal    = (MessageP)malloc(sizeof(*doreal));

  doreal->get    = getreal;
  doreal->put    = putreal;
  doreal->prn    = prnreal;
  doreal->id     = idreal;
  doreal->exc    = excreal;
  doreal->ctx    = ctxreal;
  doreal->cmp    = cmpreal;

  dictreal    = dcobj1(NULL,NULL,NULL);

  dcinstall("*"           ,doexec,mulr         ,dictreal);
  dcinstall("**"          ,doexec,power        ,dictreal);
  dcinstall("+"           ,doexec,addr         ,dictreal);
  dcinstall("-"           ,doexec,subr         ,dictreal);
  dcinstall("/"           ,doexec,divr         ,dictreal);
  dcinstall("abs"         ,doexec,realabs      ,dictreal);
  dcinstall("acos"        ,doexec,realacos     ,dictreal);
  dcinstall("amax"        ,doexec,amax         ,dictreal);
  dcinstall("amin"        ,doexec,amin         ,dictreal);
  dcinstall("asin"        ,doexec,realasin     ,dictreal);
  dcinstall("atan"        ,doexec,realatan     ,dictreal);
  dcinstall("atan2"       ,doexec,realatan2    ,dictreal);
  dcinstall("band"        ,doexec,centerband   ,dictreal);
  dcinstall("betai"       ,doexec,betai        ,dictreal);
  dcinstall("cos"         ,doexec,realcos      ,dictreal);
  dcinstall("erf"         ,doexec,doerf        ,dictreal);
  dcinstall("erfc"        ,doexec,doerfc       ,dictreal);
  dcinstall("exp"         ,doexec,realexp      ,dictreal);
  dcinstall("exp10"       ,doexec,realexp10    ,dictreal);
  dcinstall("gammap"      ,doexec,gammap       ,dictreal);
  dcinstall("gammaq"      ,doexec,gammaq       ,dictreal);
  dcinstall("gammln"      ,doexec,gammln       ,dictreal);
  dcinstall("hms"         ,doexec,dohms        ,dictreal);
  dcinstall("ln"          ,doexec,realln       ,dictreal);
  dcinstall("log"         ,doexec,reallog      ,dictreal);
  dcinstall("max"         ,doexec,realmax      ,dictreal);
  dcinstall("min"         ,doexec,realmin      ,dictreal);
  dcinstall("mod"         ,doexec,realmod      ,dictreal);
  dcinstall("neg"         ,doexec,realneg      ,dictreal);
  dcinstall("nint"        ,doexec,nearestint   ,dictreal);
  dcinstall("sin"         ,doexec,realsin      ,dictreal);
  dcinstall("spl"         ,doexec,Spl          ,dictreal);
  dcinstall("splinv"      ,doexec,splinv       ,dictreal);
  dcinstall("sqrt"        ,doexec,sqrtr        ,dictreal);
  dcinstall("swab8"       ,doexec,doswab8      ,dictreal);
  dcinstall("tan"         ,doexec,realtan      ,dictreal);
}

/********** Real Methods **********/

void getreal(d)
DoubleP d;
{ memcpy(d,spd(sp),sizeof(*d)); }

void putreal(d)
DoubleP *d;
{ sp++;
  memcpy((stk+sp),*d,sizeof(**d)); 
  *d = NULL; 
  sp++; 
}

CharP prnreal()
{ static char s[40],form[20];
  double r;
  getreal(&r);
  if (nfix>=0) sprintf(form,"%%.%ldlf", nfix);
  else         sprintf(form,"%%.%ldle",-nfix);
  sprintf(s,form,r);
  return(s);
}

CharP idreal()
{ return("real"); }

void excreal(c,d)
MessageP c;
ppointer *d;
{ LongP i1,i2;
  if (storing){
     if(addstoring){
        push(c,d);
        addr();
     }
     if(substoring){
        push(c,d);
        swap();
        subr();
     }
     if(mulstoring){
        push(c,d);
        mulr();
     }
     if(divstoring){
        push(c,d);
        swap();
        divr();
     }

     i1 = (LongP)(*(stk+sp-1));
     i2 = (LongP) c;
     if (i1==i2){
        memcpy(d,spd(sp),sizereal);
        pop();
     }
     else wrongtype("real")
     if(rstoring) push(c,d);
  }
  else push(c,d);
  clearStoring();
}

DictP ctxreal()
{ return(dictreal); }

Long  cmpreal()
{ double x,y;
  get(&y); pop();
  get(&x); pop();
  if (fabs(x-y)<epsilon) return(0);
  else if (x<y)          return(-1);
  else                   return(1);
}

/********** Local Functions **********/

/*###*/ double betacf(a,b,x)
double a,b,x;
{ Long m,m2;
  double aa,c,d,del,h,qab,qam,qap;

  qab = a+b;
  qap = a + 1.0;
  qam = a - 1.0;
  c   = 1.0;
  d   = 1.0 - (qab*x)/qap;

  if(fabs(d)<FPMIN) d = FPMIN;

  d = 1.0/d;
  h = d;

  for(m=1; m<=MAXIT; m++){
     m2 = 2*m;
     aa = m*(b-m)*x/((qam+m2)*(a+m2));
     d  = 1.0 + aa*d;
     if(fabs(d)<FPMIN) d = FPMIN;
     c = 1.0 + aa/c;
     if(fabs(c)<FPMIN) c = FPMIN;
     d = 1.0/d;
     h *= d*c;
     aa = -(a+m)*(qab+m)*x/((a+m2)*(qap+m2));
     d = 1.0 + aa*d;
     if(fabs(d)<FPMIN) d = FPMIN;
     c = 1.0+aa/c;
     if(fabs(c)<FPMIN) c = FPMIN;
     d = 1.0/d;
     del = d*c;
     h *= del;
     if(fabs(del-1.0)<EPS) break;
   }
  if(m>MAXIT){
     printm("a or b too big, or MAXIT too small in betacf");
     dostop();
  }
  return(h);
}

/*###*/ double dobetai(a,b,x)
double a,b,x;
{ double bt,r;
  if((x<0.0)||(x>1.0)){
     printm("Invalid arguments in routine betai");
     dostop(); return(0.0);
  }
  if((x==0.0)||(x==1.0)) bt = 0.0;
  else{
     r  = dogammln(a+b)-dogammln(a)-dogammln(b)+(a*log(x))+(b*log(1.0-x));
     bt = exp(r);
  }

  if(x<((a+1.0)/(a+b+2.0))) return(bt*betacf(a,b,x)/a);
  else                      return(1.0-bt*betacf(b,a,1.0-x)/b);
}

/*h#f*/void betai()
/*h# Incomplete beta function. For more discussion, see "Numerical
  h# Recipes in C", 3rd ed., section 6.4*/
{ double a,b,x,y;

  get(&x); pop(); /*h#i(real:x)*/
  get(&b); pop(); /*h#i(real:b)*/
  get(&a); pop(); /*h#i(real:a)*/

  y = dobetai(a,b,x);
  Resultpr(doreal,&y); /*h#o(real:y)*/
}

/*###*/ double dogammln(xx)
double xx;
{ double x,tmp,ser;
  static double cof[6] = { 76.18009173,
                          -86.50532033,
                           24.01409822,
                          -1.231739516,
                           0.120858003e-02,
                          -0.536382e-05};
  int j;

  x = xx-1.0;
  tmp = x+5.5;
  tmp -= (x+0.5)*log(tmp);
  ser = 1.0;
  for(j=0; j<=5; j++){
     x += 1.0;
     ser += cof[j]/x;
  }
  return(-tmp+log(2.50662827465*ser));
}

/*###*/ double dogammp(a,x)
double a,x;
{ double gamser,gammcf,gln;
 
  if ((x<0.0)||(a<=0.0)){
     printm("Invalid arguments in routine gammp");
     dostop(); return(0.0);
  }
  if (x<(a+1.0)){
     gser(&gamser,a,x,&gln);
     return(gamser);
  }
  else{
     dogcf(&gammcf,a,x,&gln);
     return(1.0-gammcf);
  }
}

/*###*/ double dogammq(a,x)
double a,x;
{ double gamser,gammcf,gln;

  if ((x<0.0)||(a<=0.0)){
     printm("Invalid arguments in routine gammq");
     dostop(); return(0.0);
  }
  if (x<(a+1.0)){
     gser(&gamser,a,x,&gln);
     return(1.0-gamser);
  }
  else{
     dogcf(&gammcf,a,x,&gln);
     return(gammcf);
  }
}

/********** Installed Functions **********/

/*h#f*/ void addr()
/*h# Add two real numbers.*/

{ double x,y,z;

  if (AssertStack(2,doreal,doreal,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL)) StackError("real","+");

  get(&y); pop();  /*h#i(real:y)*/
  get(&x); pop();  /*h#i(real:x)*/

  z = x+y;
  Resultpr(doreal,&z); /*h#o(real:z)The result*/
} 

/*h#f*/ void amax()
/*h# Return the number which has the largest absolute value. The number
  h# itself is not modified, but is returned positive or negative.*/

{ double x,y,z;

  if (AssertStack(2,doreal,doreal,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL)) StackError("real","amax");

  get(&x); pop();             /*h#i(real:x)*/
  get(&y); pop();             /*h#i(real:y)*/

  if (fabs(x)>fabs(y)) z = x;
  else                 z = y;

  Resultpr(doreal,&z);            /*h#o(real:z)The result*/
}

/*h#f*/ void amin()
/*h# Return the number which has the smallest absolute value. The number
  h# itself is not modified, but is returned positive or negative.*/

{ double x,y,z;

  if (AssertStack(2,doreal,doreal,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL)) StackError("real","amin");

  get(&y); pop();             /*h#i(real:y)*/
  get(&x); pop();             /*h#i(real:x)*/

  if (fabs(x)<fabs(y)) z = x;
  else                 z = y;

  Resultpr(doreal,&z);            /*h#o(real:z)The result*/
}

/*h#f*/ void centerband()
/*h# Calculate the band number whose center frequency is closest to f. This
  h# depends on the number contained in the variable bpo. (e.g. are there 3
  h# bands per octave, 6 bands per octave, or ?).*/

{ double f;
  Long   bnd;

  get(&f); pop(); /*h#i(real:f)Desired frequency.*/

  bnd = nint((nbands*Log2(f/bandfref))+bandbref);

  Resultpi(doint,&bnd); /*h#o(int:bnd)Band number*/
}

/*h#f*/ void divr()
/*h# Divide two real numbers: z = x/y */

{ double x,y,z;

  if (AssertStack(2,doreal,doreal,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL)) StackError("real","/");

  get(&y); pop();  /*h#i(real:y)*/
  get(&x); pop();  /*h#i(real:x)*/

  z = x/y;
  Resultpr(doreal,&z); /*h#o(real:z)The result*/
} 

/*h#f */ void doerf()
/*h# The "error function" of x, where
  h# erf(x) = (2/\sqrt{pi}) \int_0^x {exp(-t^2)dt}. It is a special case
  h# of the incomplete Gamma function. */
{ double x,y;

  get(&x); pop(); /*h#i(real:x)*/

  y = erf(x);
  Resultpr(doreal,&y); /*h#o(real:y) */
}

/*h#f*/ void doerfc()
/*h# Complementary error function. It is equal to erfc(x) = 1-erf(x), but
  h# is calculated by a different method that avoids cancellation for
  h# large x. */
{ double x,y;

  get(&x); pop();  /*h#i(real:x)*/

  y = erfc(x);
  Resultpr(doreal,&y); /*h#o(real:y)*/
}

#define EPS    3.0e-7
#define FPMIN  1.0e-30
void dogcf(gammcf,a,x,gln)
double a,x;
DoubleP gammcf,gln;
{ Long i;
  double an,b,c,d,del,h;

  *gln = dogammln(a);
  b = x + 1.0-a;
  c = 1.0/FPMIN;
  d = 1.0/b;
  h = d;
  for(i=1; i<ITMAX; i++){
    an  = -i * (i-a);
    b  += 2.0;
    d   = an*d + b;
    if(fabs(d)<FPMIN) d = FPMIN;
    c = b + an/c;
    if(fabs(c)<FPMIN) c = FPMIN;
    d = 1.0/d;
    del = d*c;
    h  *= del;
    if(fabs(del-1.0)<EPS) break;
  }
  if(i>ITMAX){
    printm("a too large, ITMAX too small in routine gcf");
    dostop(); return;
  }
  *gammcf = exp(-x+a*log(x)-(*gln))*h;
}

/*###*//* void dogcf(gammcf,a,x,gln)
double a,x;
DoubleP gammcf,gln;
{ Long n;
  double gold=0.0,g,fac=1.0,b1=1.0;
  double b0=0.0, anf,ana,an,a1,a0=1.0;

  *gln=dogammln(a);
  a1=x;
  for(n=1; n<=ITMAX; n++){
     an=(double)n;
     ana=an-a;
     a0=(a1+a0*ana)*fac;
     b0=(b1+b0*ana)*fac;
     anf=an*fac;
     a1=x*a0+anf*a1;
     b1=x*b0+anf*b1;
     if(a1){
        fac=1./a1;
        g=b1*fac;
        if (fabs((g-gold)/g)<EPS){
           *gammcf=exp(-x+a*log(x)-(*gln))*g;
           return;
        }
        gold=g;
     }
  }
  printm("a too large, ITMAX too small in routine gcf");
  dostop(); return;
}
*/

/*h#f*/ void doswab8()
/*h# Swap bytes of an 8-byte double floating point number.*/
{ double r;

  get(&r); pop(); /*h#i(real:r)The input real number.*/

  swab8(&r);

  Resultpr(doreal,&r); /*h#o(real:r)Result*/
}

/*h#f*/ void dohms()
/*h# Convert from hours, minutes, and seconds to seconds. There is also
  h# a function by the same name that converts from seconds to hours,
  h# minutes, and seconds.
  h#
  h# Example: "9:30:15.123" hms  (returns 34215.1230)
  h#          34215.1230    hms  (returns "9:30:15.123") */
{ int    h,m;
  double s;
  char   t[KSTR];

  get(&s); pop();                 /*h#i(real:rtime)*/

  h = floor(s/3600.);
  m = floor((s-(h*3600.))/60.);
  s -= h*3600.;
  s -= m*60.;

  sprintf(t,"%02d:%02d:%06.3f",h,m,s);

  Resultps(dostr,t);                 /*h#o(string:atime)*/
}

/*h#f*/ void gammaq()
/*h# Incomplete gamma function, from section 6.2 of "Numerical Recipes
  h# in C", 3rd ed. */
{ double a,x,y;

  if (AssertStack(2,doreal,doreal,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL)) StackError("real","gammaq");

  get(&x); pop();    /*h#i(real:x)*/
  get(&a); pop();    /*h#i(real:a)*/

  y = dogammq(a,x);
  Resultpr(doreal,&y);   /*h#o(real:y)*/
}

/*h#f*/ void gammap()
/*h# Incomplete gamma function, from section 6.2 of "Numerical Recipes
  h# in C", 3rd ed. */
{ double a,x,y;

  if (AssertStack(2,doreal,doreal,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL)) StackError("real","gammap");

  get(&x); pop();   /*h#i(real:x)*/
  get(&a); pop();   /*h#i(real:a)*/
  y = dogammp(a,x);
  Resultpr(doreal,&y);  /*h#o(real:y)*/
}

/*h#f*/ void gammln()
/*h# Natural logarithm of the gamma function. The gamma function can get
  h# large very quickly (e.g. gamma(n+1) = n!). This gives a more numerically
  h# stable way of using this function.*/
{ double x,y;

  get(&x); pop();   /*h#i(real:x)*/

  y = dogammln(x);
  Resultpr(doreal,&y);  /*h#o(real:y)*/
}

/*###*/ void gser(gamser,a,x,gln)
double a,x;
DoubleP gamser,gln;
{ int n;
  double sum,del,ap;
  
  *gln = dogammln(a);
  if (x<=0.0){
    if (x<0.0){
       printm("x less than 0 in routine gser");
       dostop(); return;
    }
  } else{
    ap=a;
    del = sum = 1.0/a;
    for(n=1; n<=ITMAX; n++){
       ap  += 1.0;
       del *= x/ap;
       sum += del;
       if (fabs(del)<(fabs(sum)*EPS)){
          *gamser=sum*exp(-x+a*log(x)-(*gln));
          return;
       }
    }
    printm("a too large, ITMAX too small in routine gser");
    dostop(); return;
  }
} 

/*h#f*/ void mulr()
/*h# Multiply two real numbers.*/

{ double x,y,z;

  if (AssertStack(2,doreal,doreal,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL)) StackError("real","*");

  get(&y); pop(); /*h#i(real:y)*/
  get(&x); pop(); /*h#i(real:x)*/

  z = x*y;
  Resultpr(doreal,&z); /*h#o(real:z)The result*/
} 

/*h#f*/ void power()
/*h# Raise a real number to a real power. Specifically, this function is
  h# implemented with
  h#
  h#                       z = exp(y*log(x))
  h#
  h# So, for example, "-2. 3. **" does not return "-8." as expected, but
  h# will result in an error because the log of a negative number does not
  h# exist. In general, this function works fine. But when it doesn't, you
  h# need to come back to this formula.*/

{ double x,y,z;

  if (AssertStack(2,doreal,doreal,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL)) StackError("real","**");

  get(&y); pop();    /*h#i(real:y)The exponent        */
  get(&x); pop();    /*h#i(real:x)Number being raised */

  z = exp(y*log(x));
  Resultpr(doreal,&z);   /*h#o(real:z)The result          */
}

/*h#f*/ void realabs()
/*h# Absolute value*/

{ double r,a;

  get(&r); pop();   /*h#i(real:r)*/

  a = fabs(r);
  Resultpr(doreal,&a);  /*h#o(real:a)The result*/
}

/*h#f*/ void realacos()
/*h# Inverse cosine function.*/

{ double r,a;

  get(&r);                      /*h#i(real:r)Real number between -1 and 1*/

  if ((r >= -1.)&&(r <= 1.)){
     pop();
     a = acos(r);
     Resultpr(doreal,&a);           /*h#o(real:a)Angle in radians.*/
  }
}

/*h#f*/ void realasin()
/*h# Inverse sine function*/

{ double r,a;

  get(&r);                      /*h#i(real:r)Real number between -1 and 1*/

  if ((r >= -1.)&&(r <= 1.)){
     pop();
     a = asin(r);
     Resultpr(doreal,&a);           /*h#o(real:a)Angle in radians.*/
  }
}

/*h#f*/ void realatan()
/*h# Inverse tangent function*/

{ double r,a;

  get(&r); pop();               /*h#i(real:r)*/

  a = atan(r);
  Resultpr(doreal,&a);              /*h#o(real:a)Angle in radians*/
}

/*h#f*/ void realatan2()
/*h# Inverse tangent function with two arguments*/
{ double rx,ry,r;

  get(&rx); pop();   /*h#i(real:rx) Denominator*/
  get(&ry); pop();   /*h#i(real:ry) Numerator*/

  if     ( rx >  0.0 ) r = atan(ry/rx);
  else if( rx <  0.0 ){
    if   ( ry >= 0.0 ) r = atan(ry/rx) + pi;
    else               r = atan(ry/rx) - pi;
  }
  else if  ( rx == 0.0){
    if     ( ry >  0.0 ) r =  pi/2.0;
    else if( ry <  0.0 ) r = -pi/2.0;
    else                 r =     0.0;
  }  
  Resultpr(doreal,&r);              /*h#o(real:r)Angle in radians in the range -pi to +pi */
}


/*h#f*/ void realcos()
/*h# Cosine function*/
{ double a,r;

  get(&a); pop(); /*h#i(real:a)Angle in radians*/

  r = cos(a);
  Resultpr(doreal,&r); /*h#o(real:r)Cosine of "a"*/
}

/*h#f*/ void realexp()
/*h# Exponential of x (e^x) */
{ double x,y;

  get(&x); pop();   /*h#i(real:x)*/

  y = exp(x);
  Resultpr(doreal,&y);  /*h#o(real:y)*/
}

/*h#f*/ void realexp10()
/*h# Raise 10 to a power: y = 10^x */
{ double x,y;

  get(&x); pop(); /*h#i(real:x)*/

  y = exp(x*ex10);
  Resultpr(doreal,&y); /*h#o(real:y)*/
}

/*h#f*/ void realln()
/*h# Natural logarithm of x. */
{ double x,y;

  get(&x);                        /*h#i(real:x)*/

  if (x>0.){
     pop();
     y = log(x);
     Resultpr(doreal,&y);
  }
  else StackError("real","ln");   /*h#o(real:y)*/
}

/*h#f*/ void reallog()
/*h# Base 10 logarithm of x. */
{ double x,y;

  get(&x);                        /*h#i(real:x)*/

  if (x>0.){
     pop();
     y = log10(x);
     Resultpr(doreal,&y);
  }
  else StackError("real","log");  /*h#o(real:y)*/
}

/*h#f*/ void realmax()
/*h# Return the maximum of two numbers.*/
{ double x,y;

  if (AssertStack(2,doreal,doreal,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL)) StackError("real","max");

  get(&x); pop();            /*h#i(real:x)*/
  get(&y); pop();            /*h#i(real:y)*/

  if (x>y) Resultpr(doreal,&x);
  else     Resultpr(doreal,&y);  /*h#o(real:m)Maximum of x and y*/
}

/*h#f*/ void realmin()
/*h# Return the minimum of two numbers.*/
{ double x,y;

  if (AssertStack(2,doreal,doreal,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL)) StackError("real","min");

  get(&x); pop();            /*h#i(real:x)*/
  get(&y); pop();            /*h#i(real:y)*/

  if (x<y) Resultpr(doreal,&x);
  else     Resultpr(doreal,&y);  /*h#o(real:m)Minimum of x and y*/
}

/*h#f*/ void realmod()
/*h# Return the remainder of y/x.*/
{ double x,y,z,rem;
  long   n;
  int    ifreal,ifint;
  double eps = 1.e-4;

  if (AssertItem(0,1,doreal))       StackError("real","mod");
  if (AssertItem(1,2,doreal,doint)) StackError("real","mod");

  ifreal = test(1,doreal);
  ifint  = test(1,doint);

  get(&x); pop();            /*h#ia2b2(real:x)Denominator*/

       if(ifreal){ get(&y);      pop(); } /*h#ia1(real:y)Numerator*/
  else if(ifint ){ get(&n); y=n; pop(); } /*h#ib1(int:n)Numerator. Then set y=n*/

  n   = (long)((y/x)+eps);
  rem = y - (double)n*x;

  Resultpr(doreal,&rem); /*h#oa1b1(real:rem) Remainder from y/x*/
}

/*h#f*/ void realneg()
/*h# Negative function - change the sign of a real number.*/
{ double r;
  
  get(&r); pop(); /*h#i(real:r)*/

  r   = -r;

  Resultpi(doreal,&r); /*h#o(real:-r)Return -r*/
}

/*h#f*/ void realsin()
/*h# Sine function*/
{ double a,r;

  get(&a); pop();   /*h#i(real:a)Angle in radians*/

  r = sin(a);
  Resultpr(doreal,&r);  /*h#o(real:r)Sine of a*/
}

/*h#f*/ void realtan()
/*h# Tangent function*/
{ double a,r;

  get(&a); pop();

  r = tan(a);       /*h#i(real:a)Angle in radians*/
  Resultpr(doreal,&r);  /*h#o(real:r)Tangent of a*/
}
/*h#f*/ void subr()
/*h# Subtract two real numbers: z = x-y */

{ double x,y,z;

  if (AssertStack(2,doreal,doreal,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL)) StackError("real","-");

  get(&y); pop();  /*h#i(real:y)*/
  get(&x); pop();  /*h#i(real:x)*/

  z = x-y;
  Resultpr(doreal,&z); /*h#o(real:z)The result*/
} 

