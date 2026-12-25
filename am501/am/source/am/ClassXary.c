/***************************************
 Copyright 2015, by Greg Lobser as an
 unpublished work. All rights reserved.
 ***************************************/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
// #include <malloc.h>
#include <math.h>
#include "errormsg.h"
#include "global.h"
#include "ClassXaryP.h"
#include "ClassList.h"
#include "ClassRoot.h"
#include "ClassVector.h"
#include "fitexy.h"

DictP    dictxary;
MessageP doxary;

void ClassXaryInit()
{ doxary = (MessageP)malloc(sizeof(*doxary));

  doxary->get    = getxary;
  doxary->put    = putxary;
  doxary->prn    = prnxary;
  doxary->id     = idxary;
  doxary->exc    = excxary;
  doxary->ctx    = ctxxary;
  doxary->cmp    = cmpxary;

  dictxary = dcobj1(NULL,NULL,NULL);

  dcinstall("derive"    ,doexec,doderive       ,dictxary);
  dcinstall("for"       ,doexec,dofor          ,dictxary);
  dcinstall("forall"    ,doexec,doforall       ,dictxary);
  dcinstall("if"        ,doexec,doif           ,dictxary);
  dcinstall("ifelse"    ,doexec,doifelse       ,dictxary);
  dcinstall("integrate" ,doexec,dointg_romberg ,dictxary);
  dcinstall("repeat"    ,doexec,dorepeat       ,dictxary);
  dcinstall("solve"     ,doexec,dozero_root    ,dictxary);
  dcinstall("until"     ,doexec,dountil        ,dictxary);
  dcinstall("while"     ,doexec,dowhile        ,dictxary);

}

/********** Class Methods **********/

void getxary(d)
ppointer *d;
{ *d = (ppointer)(spd(sp)); }

void putxary()
{ }

/*
CharP prnxary()
{ return("{...}"); }
*/

CharP prnxary()
{ static char card[KSTR];
  ListP     L;
  Long      sps;
  MessageP  c;
  ppointer *d;

  get(&L);

  strcpy(card,"{ ");
  while((strlen(card)<60)&&(L!=NULL)){
     if (L->c!=NULL){
        if(L->c == dooary)      strcat(card,"[_] ");
        else if(L->c == doxary) strcat(card,"{_} ");
        else{
           sps  = sp;
           sp   = 19000;       /* 1000 from the end of the stack*/
           push(L->c,L->d);
           strcat(card,prn());
           strcat(card," ");
           sp     = sps;
        }
        L = L->n;
     }
     else L = NULL;
  }
  if(strlen(card)>60){ card[60] = '\0'; strcat(card," ... "); }
  strcat(card,"}");
  return(card);
}

CharP idxary()
{ return("xlist"); }

void excxary(c,d,thisobj)
MessageP c;
ListP    d;
DictP    thisobj;
{ MessageP cc;
  ppointer dd;
  Long test1;

  if (d->c == NULL) return;

  fencepush();
  cc = c;
  test1=1;
  while(test1){
     cc = d->c;
     if (cc==(MessageP)(doexname)){
        cxpush(thisobj);   
        exc(d->d,NULL);
		if (!notstopped) return;
        cxpop();   
     }
     else if (cc==doxary){
        cxpush(thisobj);   
        dd = (ppointer)d->d; 
        push(doxary,dd);
        cxpop();   
     }
     else{
        cxpush(thisobj);   
        (cc->exc)(cc,d->d,NULL); 
		if (!notstopped) return;
        cxpop();   
     }
     if (d->n==NULL) test1=0; else d = d->n;
     if(ifreturn>0) ifreturn--;
     if(ifreturn>0) test1 = 0;
  }
  fencepop(); 
}

DictP ctxxary()
{ return(dictxary); }

Long  cmpxary()
{ Long t1,t2;
  LongP i1,i2;
  t1 = (spd(sp)==spd(spi(1,sp)));
  i1 = (LongP)(spc(sp));
  i2 = (LongP)(spc(spi(1,sp)));
  t2 = (*i1 == *i2);
  pop(); pop();
  if (t1&&t2) return(0); else return(1);
}

/********** Local Functions **********/
/********** Installed Functions **********/

/*h#f*/ void dofor()
/*h# "For" loop. The index of the loop starts at i1 and steps forward,
  h# incrementing by i2, until i3 is exceeded. The function "f" must be
  h# defined to accept the integer index value on the stack. The increment
  h# value, i2, can be either positive or negative to specify increasing or
  h# decreasing index values. If i3 is exceeded at the outset, or if i2 is
  h# equal to zero, then the loop will not be executed. For example,
  h# 
  h#      1 1 100 { cnvr sqrt } for
  h# 
  h# will leave the square root of the numbers from 1 through 100 on the
  h# stack in increasing order.*/

{ Long i,i1,i2,i3;
  MessageP c;
  ppointer d,r;

  if (AssertStack(4,doint,doint,doint,doxary)) StackError("xlist","for");

  c = (MessageP)(*spc(sp));
  d = spd(sp);                     /*h#i(xlist:f)*/
  pop();
  get(&i3); pop();                 /*h#i(int:i3)Index limit*/
  get(&i2); pop();                 /*h#i(int:i2)Increment*/
  get(&i1); pop();                 /*h#i(int:i1)Initial index value*/

  if((i1<=i3)&&(i2>0)){
     for (i=i1; i<=i3; i+=i2){
        push(doint,&i);
        (c->exc)(c,d,NULL);
        if (!notstopped) return;
     }
  }
  else if((i1>=i3)&&(i2<0)){
     for (i=i1; i>=i3; i+=i2){
        push(doint,&i);
        (c->exc)(c,d,NULL);
        if (!notstopped) return;
     }
  }
}

/*h#f*/ void doforall()
/*h# Execute the function "f" for each element of the object list "L". 
  h# For example,
  h# 
  h#      [ 2 "three" 4.0 ] { cnvs view } forall
  h# 
  h# will display
  h# 
  h#      2
  h#      three
  h#      4.0000
  h# 
  h# on the screen. One application of this command that has been found to
  h# be very useful is to define f to do everything required for a complete
  h# job, resulting in a one page plot. Each item in L is itself a list
  h# which contains several values to be provided to f.*/

{ MessageP c,cc;
  ListP    L;
  ppointer d,r,*a;

  if (AssertStack(2,dooary,doxary)) StackError("root","forall");

  c = (MessageP)(*spc(sp));
  d = (ppointer) *(stk+sp-2);    /*h#i(xlist:f)*/
  if (d==NULL){
     r = spd(sp); 
     get(&L); pop();             /*h#i(list:L)Object list*/
     cc = L->c;
     if (cc!=NULL) do{
        cc = L->c;
        if (cc!=doxary) (cc->exc)(cc,L->d); else push(cc,L);
        (c->exc)(c,r,NULL);
        L = L->n;
     } while(L!=NULL && notstopped);
     free(r); 
  }
  else{
     d = spd(sp);
     pop();
     get(&L); pop();
     if (L->c!=NULL) do {
        cc = L->c;

        if (cc!=doxary) (cc->exc)(cc,L->d); else (cc->exc)(cc,L->d,NULL);
        (c->exc)(c,d,NULL);
        L = L->n;
     } while(L!=NULL && notstopped);
  }
}

/*h#f*/ void doif()
/*h# Conditional execution of a function. If b is "true" then f is
  h# executed, otherwise it is skipped. "b" is generally produced by
  h# some test that produces a boolean value. For example,
  h# 
  h#      val Max gt { val --> Max }if
  h# 
  h# might be used to update a variable "Max", containing a maximum
  h# value, if it has been exceeded.*/
{ Long t;
  MessageP c;
  ppointer d;

  chk(1,doboolean,"if",1,"Missing boolean");


  if (AssertStack(2,doboolean,doxary)) StackError("xlist","if");

  c = (MessageP)(*spc(sp)); d = spd(sp); pop();  /*h#i(xlist:f)*/
  get(&t); pop();                                /*h#i(boolean:b)*/

  if (t!=0) (c->exc)(c,d,NULL);
}

/*h#f*/ void doifelse()
/*h# Conditional execution of a function. If b is "true" then f1 is
  h# executed, otherwise f2 is executed. "b" is generally produced by some
  h# test that produces a boolean value. For example, if "val" has been
  h# defined as a real variable, then
  h# 
  h#      val 0. ge { "Non-negative" view }{ "Negative" view }ifelse
  h# 
  h# displays whether val is negative or nonnegative on the screen.*/

{ Long t;
  MessageP c1,c2;
  ppointer d1,d2;

  if (AssertStack(3,doboolean,doxary,doxary)) StackError("xlist","ifelse");

  c1 = (struct message *)(*spc(sp)); d1 = spd(sp); pop(); /*h#i(xlist:f2)*/
  c2 = (struct message *)(*spc(sp)); d2 = spd(sp); pop(); /*h#i(xlist:f1)*/
  get(&t);                                         pop(); /*h#i(boolean:b)*/

  if (t==0) (c1->exc)(c1,d1,NULL); else (c2->exc)(c2,d2,NULL);
}

/*h#f*/ void dorepeat()
/*h# Repeated execution of a function. Execute the function "f" for "n"
  h# times.*/

{ Long     i,t;
  MessageP c;
  ppointer d,r;

  if (AssertStack(2,doint,doxary)) StackError("xlist","repeat");

  c = (MessageP)(*spc(sp));
  d = (ppointer) *(stk+sp-2);   /*h#i(xlist:f)*/
  if (d==NULL){
     r = spd(sp);
     get(&t); pop();            /*h#i(int:n)*/
     for (i=0; i<t; i++){
        (c->exc)(c,r,NULL);
        if(!notstopped) return;
     }
     free(r); 
  }
  else{
     d = spd(sp);
     pop();
     get(&t);
     pop();
     for (i=0; i<t; i++){
        (c->exc)(c,d,NULL);
        if(!notstopped) return;
     }
  }
}

/*h#f*/ void dountil()
/*h# Indefinite "until" loop. Repeatedly execute f1 and f2 until f2 returns
  h# a "true" value. Both f1 and f2 can perform whatever tasks you want,
  h# but f2 must return either a true or a false value on the stack. This
  h# loop will always be executed at least once. For example,
  h# 
  h#         1 1 { dup rot + dup cnvs view } { dup 1000 gt } until
  h# 
  h# will display the Fibanacci sequence up through and just past 1000:
  h# 
  h#         2 3 5 8 13 21 34 55 89 144 233 377 610 987 1597
  h# 
  h# vertically on the screen.*/

{ MessageP c1,c2;
  ppointer d1,d2;
  Long t;

  if (AssertStack(2,doxary,doxary)) StackError("xlist","until");

  c2 = (MessageP)(*spc(sp));
  d2 = spd(sp);                   /*h#i(xlist:f2)*/
  pop();
  c1 = (MessageP)(*spc(sp));      /*h#i(xlist:f1)*/
  d1 = spd(sp);
  pop();

  do{
     t=0;
     (c1->exc)(c1,d1,NULL);
     if (notstopped){
        (c2->exc)(c2,d2,NULL);
        if (notstopped){
           if (AssertStack(1,doboolean)) StackError("xlist","until");
           get(&t); pop();
        }
     }
  }while(!t && notstopped);
}

/*h#f*/ void dowhile()
/*h# Indefinite "while" loop. Repeatedly execute f1 and f2 while f1 returns
  h# a "true" value. Both f1 and f2 can perform whatever tasks you want, but
  h# f1 must return either a true or a false value on the stack. If f1 returns
  h# a false the first time through, then f2 never gets executed. For example,
  h# 
  h#      1 1 { dup 1000 le } { dup rot + dup cnvs view } while
  h# 
  h# will display the Fibanacci sequence up through and just past 1000:
  h# 
  h#      2 3 5 8 13 21 34 55 89 144 233 377 610 987 1597
  h# 
  h# vertically on the screen.*/
{ MessageP c1,c2;
  ppointer d1,d2;
  Long t;

  if (AssertStack(2,doxary,doxary)) StackError("xlist","while");

  c2 = (MessageP)(*spc(sp));
  d2 = spd(sp);                  /*h#i(xlist:f2)*/
  pop();
  c1 = (MessageP)(*spc(sp));     /*h#i(xlist:f1*/
  d1 = spd(sp);
  pop();

  do{
     t=0;
     (c1->exc)(c1,d1,NULL);
     if(notstopped){
        if (AssertStack(1,doboolean)) StackError("xlist","while");
        get(&t); pop();
        if (t) (c2->exc)(c2,d2,NULL);
     }
  }while(t&&notstopped);
}

/***** integrate *****/

void polint(xa,ya,n,x,y,dy)
double xa[],ya[];
Long   n;
double x,*y,*dy;
{ Long i,m,ns=1;
  double den,dif,dift,ho,hp,w;
  double *c,*d;

  dif = fabs(x-xa[1]);
  c   = (double*)malloc((n+1)*sizeof(double));
  d   = (double*)malloc((n+1)*sizeof(double));

  for(i=1; i<=n; i++){
     if((dift=fabs(x-xa[i]))<dif){
        ns = i;
        dif = dift;
     }
     c[i] = ya[i];
     d[i] = ya[i];
  }
  *y = ya[ns--];
  for(m=1; m<n; m++){
     for(i=1; i<=n-m; i++){
        ho = xa[i] - x;
        hp = xa[i+m]-x;
        w  = c[i+1]-d[i];
        if((den=ho-hp)==0.0){
           printf("Error in routine polint\n");
           dostop();
           return;
        }
        den = w/den;
        d[i] = hp*den;
        c[i] = ho*den;
     }
     *y += (*dy = (2*ns < (n-m) ? c[ns+1] : d[ns--]));
  }
  free(d);
  free(c);
}

double fun(x,c,d)
double   x;
MessageP c;
ppointer d;
{ static double r;

  push(doreal,&x);
  (c->exc)(c,d,NULL);
  get(&r); pop();
  return(r);
}

double trapzd(c,d,a,b,n)
MessageP c;
ppointer d;
double   a,b;
Long     n;
{ double x,tnm,sum,del;
  static double s;
  Long   it,j;

  if(n==1){
     return(s=0.5*(b-a)*(fun(a,c,d)+fun(b,c,d)));
  }
  else{
     for(it=1,j=1; j<n-1; j++) it <<= 1;
     tnm = it;
     del = (b-a)/tnm;
     x   = a + 0.5*del;
     for(sum=0.0,j=1; j<=it; j++,x+=del) sum += fun(x,c,d);
     s = 0.5*(s+(b-a)*sum/tnm);
     return(s);
  }
}

#define JMAX  20
#define JMAXP (JMAX+1)
#define K     5

/*h#f*/void dointg_romberg()
/*h# Integration of a function from x1 to x2. This is an implementation of
  h# Romberg's method from section 4.3 of "Numerical Recipes in C, 2nd Ed."
  h# The following example defines a function to cube a number and then
  h# evaluates the integral of this function from 0.0 to 2.0:
  h#
  h# 
  h#           { dup dup * * } :cube
  h# 
  h#           0.0 2.0 <cube integrate
  h# 
  h# and the result is 4.0.*/
{ MessageP c1;
  ppointer d1;
  Long     i,np;
  int      done;
  double   acc,accold,xa,xb,fa,fb,xai,xbi,f0,f1,f2,h2,r;

  DoubleP  fx[100];
  int      level,nlev;
  Long     i0,i1,i2,j0,j1,j2;
  char     st[KSTR];

  double   ss,dss,abs_ss,abs_dss;
  double   s[JMAXP+1],h[JMAXP+1];
  Long     j;

  if (AssertStack(3,doreal,doreal,doxary)) StackError("xlist","integrate");

  c1 = (MessageP)(*spc(sp));
  d1 = spd(sp);
  pop();                 /*h#i(xlist:f)The function*/

  get(&xbi); pop();      /*h#i(real:x2)Right end of the integration interval*/
  get(&xai); pop();      /*h#i(real:x1)Left end of the integration interval*/

  h[1] = 1.0;
  for(j=1; j<=JMAX; j++){
     s[j] = trapzd(c1,d1,xai,xbi,j);
     if(j>=K){
        polint(&h[j-K],&s[j-K],K,0.0,&ss,&dss);
        abs_ss  = fabs(ss);
        abs_dss = fabs(dss);
        if(abs_ss<epsilon) abs_ss = 1.0;
        if(abs_dss <= epsilon*abs_ss){ Resultpr(doreal,&ss); return; }
     }
     s[j+1] = s[j];
     h[j+1] = 0.25*h[j];
  }
  printf("Too many steps in integrate_romberg\n");
  dostop();
  return;
}

/***** derive *****/

#define CON  1.4
#define CON2 (CON*CON)
/* #define BIG  1.0e30 */
#define NTAB 10
#define SAFE 2.0

/*h#f*/ void doderive()
/*h# Evaluate the derivative of a function "f(x)" at a given value of
  h# "x". A function is any executable that takes a single real number as
  h# input and returns a single real number as output.  The following
  h# example defines a function to cube a number and then evaluates the
  h# derivative of this function at 2.0:
  h# 
  h#           { dup dup * * } :cube
  h# 
  h#           2.0 <cube derive
  h# 
  h# and the result is 12.0.*/

{ MessageP c1;
  ppointer d1;
  double   x;
  int      i,j;
  double   errt,fac,hh,h,**a,ans;
  double   r,r1,r2,err;

  if (AssertStack(2,doreal,doxary)) StackError("xlist","derive");

  c1 = (MessageP)(*spc(sp));
  d1 = spd(sp);
  pop();               /*h#i(xlist:f)*/

  get(&x); pop();      /*h#i(real:x)*/

/*
  get(&h); pop();
*/

  h = 1.0;

  if(h==0.0){
    printf("h must be nonzero in derive.\n");
    dostop();
    return;
  }

  a = (DoubleP*)malloc((NTAB+1)*sizeof(double*));
  for(i=1; i<=NTAB; i++) a[i] = (DoubleP)malloc((NTAB+1)*sizeof(double));

  hh = h;
  r1 = fun(x+hh,c1,d1);
  r2 = fun(x-hh,c1,d1);
  a[1][1] = (r1-r2)/(2.0*hh);
  err = BIG;

  for(i=2; i<=NTAB; i++){
     hh /= CON;
     r1 = fun(x+hh,c1,d1);
     r2 = fun(x-hh,c1,d1);
     a[1][i] = (r1-r2)/(2.0*hh);
     fac = CON2;
     for(j=2; j<=i; j++){
        a[j][i] = (a[j-1][i]*fac-a[j-1][i-1])/(fac-1.0);
        fac = CON2*fac;
        errt = fabs(a[j][i]-a[j-1][i]);
        r    = fabs(a[j][i]-a[j-1][i-1]);
        if(r>errt) errt = r;
        if(errt<=err){
           err = errt;
           ans = a[j][i];
        }
     }
     if(fabs(a[i][i]-a[i-1][i-1])>= SAFE*err) break;
  }

  for(i=1; i<=NTAB; i++) free(a[i]);
  free(a);
/*
  push(doreal,&err);
*/
  Resultpr(doreal,&ans); /*h#o(real:d)*/
}

/***** Find the zero roots of a function *****/

MessageP zero_c;
ppointer zero_d;
double   zero_y;

double zero_func(x)
double x;
{ double y;

  push(doreal,&x);
  (zero_c->exc)(zero_c,zero_d,NULL)  ;
  get(&y); pop();
  y -= zero_y;
  return(y);
}

/*h#f*/ void dozero_root()

/*h# Find the "y" root of a real-valued function within a given interval
  h# (x1,x2) using Brent's method. See section 9.3 of "Numerical Recipes in
  h# C" for details. Tolerance of the solution is determined by the
  h# Aftermath function "epsilon". Only values of the function, not
  h# derivatives, are required.*/

{ MessageP c1;
  ppointer d1;
  double   x1,x2,y,z;
  int      i,j;

  if (AssertStack(3,doreal,doreal,doxary)) StackError("xlist","zero_root");

  zero_c = (MessageP)(*spc(sp));
  zero_d = spd(sp);
  pop();                    /*h#i(xlist:func)Function to be solved*/

  get(&zero_y); pop();      /*h#i(real:y)Find x so that func(x)=y*/
  get(&x2);     pop();      /*h#i(real:x1)Left end of interval*/
  get(&x1);     pop();      /*h#i(real:x2)Right end of interval*/

  z = zbrent(zero_func,x1,x2,epsilon);

  Resultpr(doreal,&z);          /*h#o(real:x)Solution*/
}
