/***************************************
 Copyright 2015, by Greg Lobser as an
 unpublished work. All rights reserved.
 ***************************************/

#include <stdio.h>
#include <stdlib.h>
// #include <malloc.h>
#include <memory.h>
#include <math.h>
#include <time.h>
#include <errno.h>
#include "errormsg.h"
#include "global.h"
#include "ClassIntP.h"
#include "ClassString.h"
#include "ClassOMatrix.h"
#include "ClassRoot.h"
#include "must.h"
#include "amtypes.h"

DictP    dictint;
MessageP doint;

void ClassIntInit()
{ doint    = (MessageP)malloc(sizeof(*doint));

  doint->get    = getint;
  doint->put    = putint;
  doint->prn    = prnint;
  doint->id     = idint;
  doint->exc    = excint;
  doint->ctx    = ctxint;
  doint->cmp    = cmpint;

  dictint     = dcobj1(NULL,NULL,NULL);

  dcinstall("*"              ,doexec,muli            ,dictint);
  dcinstall("+"              ,doexec,addi            ,dictint);
  dcinstall("-"              ,doexec,subi            ,dictint);
  dcinstall("/"              ,doexec,divi            ,dictint);
  dcinstall("abs"            ,doexec,intabs          ,dictint);
  dcinstall("and"            ,doexec,doandbyte       ,dictint);
  dcinstall("ascii"          ,doexec,intascii        ,dictint);
  dcinstall("bandfc"         ,doexec,centerfreq      ,dictint);
  dcinstall("bandfl"         ,doexec,lowerfreq       ,dictint);
  dcinstall("bandfu"         ,doexec,upperfreq       ,dictint);
  dcinstall("ceiling2"       ,doexec,ceiling2        ,dictint);
  dcinstall("combinations"   ,doexec,combinations    ,dictint);
  dcinstall("decbin"         ,doexec,decbin          ,dictint);
  dcinstall("dechex"         ,doexec,dechex          ,dictint);
  dcinstall("efind"          ,doexec,doefind         ,dictint);
  dcinstall("factorial"      ,doexec,factorial       ,dictint);
  dcinstall("fix"            ,doexec,fix             ,dictint);
  dcinstall("flag"           ,doexec,doflag          ,dictint);
  dcinstall("floor2"         ,doexec,floor2          ,dictint);
  dcinstall("gmtime"         ,doexec,dogmtime        ,dictint);
  dcinstall("gray"           ,doexec,dogray          ,dictint);
  dcinstall("invgray"        ,doexec,doinvgray       ,dictint);
  dcinstall("justify"        ,doexec,stringjustify   ,dictint);
  dcinstall("logscale"       ,doexec,vctorlogscale   ,dictint);
  dcinstall("max"            ,doexec,intmax          ,dictint);
  dcinstall("min"            ,doexec,intmin          ,dictint);
  dcinstall("mod"            ,doexec,domod           ,dictint);
  dcinstall("neg"            ,doexec,donegint        ,dictint);
  dcinstall("not"            ,doexec,donotbyte       ,dictint);
  dcinstall("nreverse"       ,doexec,nreverse        ,dictint );
  dcinstall("or"             ,doexec,doorbyte        ,dictint);
  dcinstall("orderstatistics",doexec,orderstatistics ,dictint);
  dcinstall("pause"          ,doexec,dopause         ,dictint);
  dcinstall("pausemicro"     ,doexec,dopausemicro    ,dictint);
  dcinstall("permutations"   ,doexec,permutations    ,dictint);
  dcinstall("pick"           ,doexec,pick            ,dictint);
  dcinstall("pow2"           ,doexec,Pow2            ,dictint);
  dcinstall("roll"           ,doexec,roll            ,dictint);
  dcinstall("sci"            ,doexec,sci             ,dictint);
  dcinstall("shift"          ,doexec,doshiftbyte     ,dictint);
  dcinstall("strjustify"     ,doexec,stringstrjustify,dictint);
  dcinstall("swab2"          ,doexec,doswab2         ,dictint);
  dcinstall("swab4"          ,doexec,doswab4         ,dictint);
  dcinstall("tab"            ,doexec,stringtab       ,dictint);
  dcinstall("xor"            ,doexec,doxorbyte       ,dictint);
}

/********** Long Methods **********/

void getint(LongP d)
{ memcpy(d,spd(sp),sizeof(*d)); }

void putint(LongP *d)
{ sp++;
  memcpy((stk+sp),*d,sizeof(*d));
  *d = NULL; 
}

CharP prnint()
{ static char s[40];
  Long k;
  getint(&k);
  sprintf(s,"%ld",k); 
  return(s);
}

CharP idint()
{ return("int"); }

void excint(MessageP c, ppointer *d)
{ LongP i1,i2;
  if (storing){
     if(addstoring){
        push(c,d);
        addi();
     }
     if(substoring){
        push(c,d);
        swap();
        subi();
     }
     if(mulstoring){
        push(c,d);
        muli();
     }
     if(divstoring){
        push(c,d);
        swap();
        divi();
     }

     i1 = (Long *)(*(stk+sp-1));
     i2 = (Long *) c;
     if (i1==i2){
        memcpy(d,spd(sp),sizeof(*d));
        pop();
     }
     else wrongtype("integer")
     if(rstoring) push(c,d);
  }
  else push(c,d);
  clearStoring();
}

DictP ctxint()
{ return(dictint); }

Long  cmpint()
{ Long x,y;
  get(&y); pop();
  get(&x); pop();
  if (x<y)       return(-1);
  else if (x==y) return(0);
  else           return(1);
}

/********** Local Functions **********/
/********** Installed Functions **********/

/*h#f*/ void nreverse()
/*h# Reverse the order of the top n items on the stack. */
{ spointer spx,spy,spt;
  Long      sizex,sizey,i,n;

  get(&n); pop(); /*h#i(int:n)Stack location to move*/

  if (stksize()<n) StackError("root","nrev");

  for(i=1; i<n; i++){
     spx   = spr(spi(i-1,sp));
     spy   = spr(spi(i,sp));
     spt   = (spointer)(stk+sp+1);
     sizex = spt-spx;
     sizey = spx-spy;
     memcpy(spt,spy,sizey*sizeof(spx));
     memcpy(spy,spx,sizex*sizeof(spx));
     memcpy(spy+sizex,spt,sizey*sizeof(spx));  /*h#o(any:value)*/
  }

}

/*h#f*/ void addi()
/*h# Add two integers.*/
{ Long x,y,z;

  if (AssertStack(2,doint,doint,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL)) StackError("int","+");

  get(&y); pop(); /*h#i (int:y)*/
  get(&x); pop(); /*h#i (int:x)*/

  z = x+y;
  Resultpi(doint,&z); /*h#o (int:z)result*/
} 

/*h#f*/ void factorial()
/*h# For a given n return the product of 1 through n.*/
{ Long   i,n;
  double r;

  get(&n); pop(); /*h#i(int:n)*/

  r = 1.0;
  for(i=1; i<=n; i++){
     r *= (double)i;
  }

  Resultpr(doreal,&r); /*h#o(real:r)*/
}

/*h#f*/ void ceiling2()
/*h# Return the smallest integer that is an even power of 2
  h# greater than or equal to m. */
{ Long k,m,n;

  get(&m); pop(); /*h#i(int:m)*/

  n = 0;
  k = 1;
  while((k<m)&&(n<30)) { n += 1; k = 1<<n; }

  Resultpi(doint,&k); /*h#o(int:k)*/
}

/*h#f*/ void centerfreq()
/*h# Return the center frequency of a proportional width band.
  h# This depends on the number of bands per octave, which is
  h# determined by the command "bpo" */
{ double f;
  Long bnd;

  get(&bnd); pop();                          /*h#i(int:bnd)Band number*/

  f = bandfref*Exp2((bnd-bandbref)/nbands);

  Resultpr(doreal,&f);                           /*h#o(real:f)Center frequency*/
}

/*###*/ double docombinations(n,k)
{ Long   i,m;
  double prod;

  prod = 1.0;
  m    = k;
  for(i=0; i<k; i++){
     prod *= n;
     prod /= m;
     n--;
     m--;
  }
  return(prod);
}


/*h#f*/void combinations()

/*h# Return the number of combinations of k objects out a total set of n
  h# objects. The order of the objects is irrelevant.
  h#
  h#                               n!
  h# Calculate "n choose k" =  ---------
  h#                            k!(n-k)!  */

{ Long   i,m,n,k;
  double c;

  Stack(2);    AssertS(doint,doint);
  if(stkerror) StackError("int","combinations");

  get(&k); pop();               /*h#i(int:k)Size of the subset    */
  get(&n); pop();               /*h#i(int:n)Size of the total set */

  c = docombinations(n,k);

  Resultpr(doreal,&c);              /*h#o(real:c)Number of combinations */
}

/*h#f*/void dogmtime()
/*h# The Unix gmtime function. Convert from a long integer which*/
/*h# is the number of seconds apparently since 00:00:00 Jan 1, 1970 to an*/
/*h# ascii representation of that time.*/
{ long tim;
  char atime[KSTR];

  get(&tim); pop(); /*h#i(int:tim)Time in seconds since 5pm Dec 31, 1969*/

  strcpy(atime,asctime(gmtime(&tim)));

  atime[strlen(atime)-1]=0;

  Resultps(dostr,atime); /*h#o(string:s)Ascii representation of the time.*/
}

/*h#f*/void decbin()
/*-----------------------------------*/
/*h# Convert from decimal to binary.*/
/*-----------------------------------*/
{ CharP sp;
  long i,j,nbits;
  long ii;
  char s[KSTR];

  get(&ii); pop();  /*h#i(int:ii) decimal value */

  nbits = (8*sizeof(i))-1;
  i  = ii;
  sp = s;
  strcpy(s,"");
  j = 1;
    j <<= nbits-1;
  while( (!(i&j))&&(j>=0)){
     if(j<=0) j = -1;
     j >>= 1;
  }
  while(j>0) {
     if (i&j) *sp++ = '1'; else *sp++ = '0';
     j >>= 1;
  }
  *sp = '\0';

  Resultps(dostr,s);    /*h#o(string:s) binary value */
}

/*h#f*/void dechex()
/*---------------------------------------*/
/*h# Convert from decimal to hexadecimal.*/
/*---------------------------------------*/
{ CharP sp;
  ULong i,j;
  long ii;
  char s[KSTR];

  get(&ii); pop();  /*h#i(int:ii) decimal value */

  sprintf(s,"%lx",ii);

  Resultps(dostr,s);    /*h#o(string:s) hexadecimal value */
}

/*h#f*/ void divi()
/*h# Integer division. The result is truncated and any remainder discarded.*/

{ Long x,y,z;

  if (AssertStack(2,doint,doint,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL)) StackError("int","/");

  get(&y); pop(); /*h#i(int:y)Denominator*/
  get(&x); pop(); /*h#i(int:x)Numberator*/

  z = x/y;

  Resultpi(doint,&z); /*h#o(int:z)The result*/
} 

/*h#f*/ void intascii()
/*h# Return the ascii string for a given ascii code.*/
{ Long i;
  char s[KSTR];
  unsigned char b;

  get(&i); pop(); /*h#i(string:s)*/

  b = (unsigned char)(i&255);
  s[0]=b;
  s[1]=0;

  Resultps(dostr,s); /*h#o(string:s)*/
}

/*h#f*/void doandbyte()
/*-----------------------------------*/
/*h# Bit by bit "and" of two integers*/
/*-----------------------------------*/
{ Long t,x,y;

  if (AssertStack(2,doint,doint,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL)) StackError("int","and");

  get(&y); pop(); /*h#i (int:y)*/
  get(&x); pop(); /*h#i (int:x)*/

  t = x&y;

  Resultpi(doint,&t); /*h#o(int:t)result*/
}

/*h#f*/ void doefind()
/*h# Find a matrix in an 'e' matrix file by index. Return the
  h# matrix name, matrix dimensions, and float/double.
  h#
  h# Example:  "x.dat" 10 efind */
{ Long    i,nr,nc,n,zero,imatrix;
  char    mname[KSTR],S[KSTR];
  double  xo,dx;
  FILE   *fp;
  char    Fname[KSTR+1],Mname[KSTR+1],Mfind[KSTR+1],Magic[KSTR+1];
  Long    position,position1,position2,ksize;
  int     wsize;
  int     found;

  get(&imatrix); pop(); /*h#i(int:imatrix)*/
  get(Fname);    pop(); /*h#i(string:Fname)*/

  zero = 0;

  fp    = fopen(Fname,"rb");

  fseek(fp,0,0);
  Fgets(Magic,KSTR,fp);
  if(strcmp(Magic,"ESC")){
     sprintf(S,"This matrix file is not an aftermath 'e' matrix file."); printm(S);
     dostop();
     return;
  }

  i=0;
  Fread(&position,sizeof(Long),1,fp);
  while(position&&(i<imatrix)){
     Fgets(Mname,KSTR,fp);
     Fread(&ksize,sizeof(Long),1,fp);
     Fread(&wsize,sizeof(int ),1,fp);
     Fread(&nr   ,sizeof(Long),1,fp);
     Fread(&nc   ,sizeof(Long),1,fp);

     fseek(fp,position,0);
     Fread(&position,sizeof(Long),1,fp);
     i++;
  }

/*
  fseek(fp,position,0);
  Fread(&position,sizeof(Long),1,fp);
*/

  if(i==imatrix){
     Fgets(Mname,KSTR,fp);
     Fread(&ksize,sizeof(Long),1,fp);
     Fread(&wsize,sizeof(int),1,fp);
     Fread(&nr   ,sizeof(Long),1,fp);
     Fread(&nc   ,sizeof(Long),1,fp);

     Resultpi(dostr,Mname);  /*h#o(string:Mname)*/
     Resultpi(doint,&nr);    /*h#o(int:nr)*/
     Resultpi(doint,&nc);    /*h#o(int:nc)*/
     Resultpi(doint,&wsize); /*h#o(int:wsize)*/
  }

  fclose(fp);
}

/*h#f*/void doflag()
/*--------------------------------------------------------------*/
/*h# Access bits within an integer flag variable. A variable can
  h# hold up to 32 bits.                                         */
/*--------------------------------------------------------------*/
{ ULong n,f,position;
  Long t;

  if (AssertStack(2,doint,doint,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL)) StackError("int","flag");

  get(&f); pop(); /*h#i(int:f)Flag variables storing the bits.*/
  get(&n); pop(); /*h#i(int:n)Position within the flag variable.*/

  if(n>31){
     printm("Flag positions are available only from 0 to 31.");
     dostop(); return;
  }

  position = 1 << n;

  if(f&position) t = 1; else t = 0;

  Resultpi(doboolean,&t); /*h#o(boolean:t)True if bit=1, False if bit=0*/
}

/*h#f*/  void dogray()
/*--------------------------------------------------------------*/
/*h# Return the "Gray" code corresponding to a number. This is an alternative
  h# way of binary encoding. With this method of encoding, a minimal number
  h# of bits change as you count.
  h#
  h# Example: 15 gray decbin  (returns "1000")
  h#          16 gray decbin  (returns "11000")                  */
/*--------------------------------------------------------------*/
{ Long n;

  get(&n); pop(); /*h#i(int:b)Normally encoded number*/

  n = n^(n>>1);

  Resultpi(doint,&n); /*h#o(int:g)Gray coded number*/
}

/*h#f*/ void doinvgray()
/*h# Given a "gray" coded number, return the binary coded number.*/
{ Long n,ish,idiv,ans;

  get(&n); pop();   /*h#i(int:g)*/

  ish = 1;
  ans = n;
  for(;;){
     ans ^= (idiv=ans >> ish);
     if(idiv<=1 || ish==16){

        Resultpi(doint,&ans);      /*h#o(int:b)*/
        return;
     }
     ish <<= 1;
  }
}

/*h#f*/ void domod()
/*h# Modulo function - remainder after integer division.*/
{ Long   i1,i2,i3,n;
  int    ifreal,ifint;
  double x,y,rem;
  double eps = 1.e-4;
  
  if (AssertItem(0,1,doint))        StackError("int","mod");
  if (AssertItem(1,2,doreal,doint)) StackError("int","mod");

  ifreal = test(1,doreal);
  ifint  = test(1,doint);

  get(&i2); pop(); /*h#ia2b2(int:i2)Denominator*/

       if(ifreal){ get(&y);                pop(); } /*h#ia1(real:y)Numerator*/
  else if(ifint ){ get(&i1); y=(double)i1; pop(); } /*h#ib1(int:i1)Numerator. Then set y=n*/

  x   = (double)i2;
  n   = (long)((y/x)+eps);
  rem = y - (double)n*x;

  i3 = (long)(rem+eps);

  i3 = i1%i2;

  Resultpi(doint,&i3); /*h#oa1b1(int:i3)Integer remainder after y/i2*/
}

/*h#f*/ void donegint()
/*h# Negative function - change the sign of an integer.*/
{ Long   n;
  
  get(&n); pop(); /*h#i(int:n)*/

  n   = -n;

  Resultpi(doint,&n); /*h#o(int:-n)Return -n*/
}

/*h#f*/ void donotbyte()
/*h# Bit by bit, change 0 to 1, and 1 to 0, of an integer*/
{ Long t,x;

  get(&x); pop(); /*h#i(int:x)*/

  t = ~x;

  Resultpi(doint,&t); /*h#o(int:t)Result*/
}

/*h#f*/ void doorbyte()
/*h# Bit by bit "or" of two integers.*/
{ Long t,x,y;

  if (AssertStack(2,doint,doint,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL)) StackError("int","or");

  get(&y); pop(); /*h#i(int:y)*/
  get(&x); pop(); /*h#i(int:x)*/

  t = x|y;

  Resultpi(doint,&t); /*h#o(int:t)Result*/
}

/*h#f*/ void doshiftbyte()
/*h# Shift bits left or right in an integer*/
{ Long t,x,n;

  if (AssertStack(2,doint,doint,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL)) StackError("int","shift");

  get(&n); pop(); /*h#i(int:n)Number of places to shift (negative to shift left).*/
  get(&x); pop(); /*h#i(int:x)Integer whose bits are being shifted.*/

  if(n>32){
     printm("Attempting to shift too far.");
     dostop(); return;
  }

  if(n>0){
     t = x>>n;
  }
  else{
     t = x<<(-n);
  }

  Resultpi(doint,&t); /*h#o(int:t)Result*/
}

/*h#f*/ void doswab2()
/*h# Swap bytes of a 2-byte integer.*/
{ long      n;
  short int b2;

  get(&n); pop(); /*h#i(int:n)The input integer must be within +/- 32767.*/

  b2 = (short int)n;
  swab2(&b2);
  n  = (long)b2; 

  Resultpi(doint,&n); /*h#o(int:n)Result*/
}

/*h#f*/ void doswab4()
/*h# Swap bytes of a 4-byte integer.*/
{ long n;

  get(&n); pop(); /*h#i(int:n)The input integer must be within +/- 2147483647.*/

  swab4(&n);

  Resultpi(doint,&n); /*h#o(int:n)Result*/
}

/*h#f*/ void doxorbyte()
/*h# Bit by bit "exclusive or" of two integers.*/
{ Long t,x,y;

  if (AssertStack(2,doint,doint,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL)) StackError("int","xor");

  get(&y); pop(); /*h#i(int:y)*/
  get(&x); pop(); /*h#i(int:x)*/

  t = x^y;
  Resultpi(doint,&t); /*h#o(int:t)Result*/
}

/*h#f*/ void floor2()
/*h# Return the largest integer that is an even power of 2
  h# less than or equal to m. */
{ Long k,m,n;

  get(&m); pop(); /*h#i(int:m)*/

  n = 0;
  k = 1;
  while((k<=m)&&(n<30)) { n += 1; k = 1<<n; }
  k >>= 1;
  Resultpi(doint,&k); /*h#o(int:k)*/
}

/*h#f*/ void fix()
/*h# Set the number of digits for displaying real numbers. A positive
  h# value indicates fixed notation. A negative value indicates scientific
  h# notation. */

{ get(&nfix); pop(); /*h#i(int:nfix)*/
}

/*h#f*/ void intabs()
/*h# Absolute value*/
{ Long i;

  get(&i); pop(); /*h#i(int:x)*/

  if (i<0) i = -i;
  Resultpi(doint,&i); /*h#o(int:y)*/
}

/*h#f*/ void intmax()
/*h# Return the maximum of two integers.*/
{ Long x,y;

  if (AssertStack(2,doint,doint,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL)) StackError("int","max");

  get(&y); pop(); /*h#i(int:y)*/
  get(&x); pop(); /*h#i(int:x)*/

  if (x>y) Resultpi(doint,&x); /*h#o(int:z)Maximum*/
  else     Resultpi(doint,&y);
}

/*h#f*/ void intmin()
/*h# Return the minimum of two integers.*/
{ Long x,y;

  if (AssertStack(2,doint,doint,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL)) StackError("int","min");

  get(&y); pop(); /*h#i(int:y)*/
  get(&x); pop(); /*h#i(int:x)*/

  if (x<y) Resultpi(doint,&x); /*h#o(int:z)Minimum*/
  else     Resultpi(doint,&y);
}

/*h#f*/ void lowerfreq()
/*h# Return the lower edge frequency of a proportional width band.
  h# This depends on the number of bands per octave, which is
  h# determined by the command "bpo" */
{ double f;
  Long bnd;
  
  get(&bnd); pop(); /*h#i(int:bnd)Band number*/

  f = bandfref*Exp2((bnd-bandbref-0.5)/nbands);
  Resultpr(doreal,&f);  /*h#o(real:f)Lower band edge freqency*/
}

/*h#f*/ void muli()
/*h# Integer multiplication*/
{ Long x,y,z;

  Stack(2); AssertS(doint,doint);
  if(stkerror) StackError("int","*");

  get(&y); pop();  /*h#i(int:y)*/
  get(&x); pop();  /*h#i(int:x)*/

  z = x*y;
  Resultpi(doint,&z);  /*h#o(int:z)Result*/
} 

double OrderProb(p,n,s)
double p;
Long   n,s;
{ double sum,t1,t2,t3;
  Long   i;

  sum = 0.0;
  for(i=s; i<=n; i++){
     t1   = docombinations(n,i);
     t2   = exp(log(p)*i);
     t3   = exp(log(1-p)*(n-i));
     sum += t1*t2*t3;
  }
  return(1. - sum);
}

/*h#f*/ void orderstatistics()
/*h# Calculate the number of data values required to achieve a
  h# specified confidence and probability.*/
{ double prob,confidence,p;
  Long   i,n;

  if (AssertStack(3,doreal,doreal,doint,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL)) StackError("int","orderstatistics");

  get(&n);          pop(); /*h#i(int:n)          */
  get(&confidence); pop(); /*h#i(real:confidence)*/
  get(&prob);       pop(); /*h#i(real:prob)      */

  i=n;
  while(i>0){
     if((p=OrderProb(prob,n,i))<confidence){
        if(i<n) i++;
        Resultpi(doint,&i);    /*h#o(int:i)*/
        return;
     }
     i--;
  }
  Resultpi(doint,&i);
}

/*h#f*/ void dopause()
/*h# Pause for a given number of milliseconds.*/
{ long nmil;
  struct timespec interval, remainder;
  interval.tv_sec = 0;
  interval.tv_nsec = 500000000;

  get(&nmil); pop();

  if(nmil>=1000) nmil = 999;
  if(nmil<0    ) nmil = 0;

  interval.tv_nsec = nmil*1000000;

  if (nanosleep(&interval, &remainder) == -1) {
      if (errno == EINTR) {
          (void)printf("nanosleep interrupted\n");
          (void)printf("Remaining secs: %d\n", (int)remainder.tv_sec);
          (void)printf("Remaining nsecs: %d\n", (int)remainder.tv_nsec);
      }
      else perror("nanosleep");
  }
}

/*h#f*/ void dopausemicro()
/*h# Pause for a given number of microseconds.*/
{ long nmil;
  struct timespec interval, remainder;
  interval.tv_sec = 0;
  interval.tv_nsec = 500000000;

  get(&nmil); pop();

  if(nmil>=1000000) nmil = 999999;
  if(nmil<0       ) nmil = 0;

  interval.tv_nsec = nmil*1000;

  if (nanosleep(&interval, &remainder) == -1) {
      if (errno == EINTR) {
          (void)printf("nanosleep interrupted\n");
          (void)printf("Remaining secs: %d\n", (int)remainder.tv_sec);
          (void)printf("Remaining nsecs: %d\n", (int)remainder.tv_nsec);
      }
      else perror("nanosleep");
  }
}

/*h#f*/ void permutations()
/*h# Return the number of permutations of k objects out
  h# a total set of n objects, as calculated by the formula:
  h#
  h#                     n!
  h#              p = -------
  h#                   (n-k)!         */
{ Long   i,n,k;
  double prod;

  if (AssertStack(2,doint,doint,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL)) StackError("int","permutations");

  get(&k); pop(); /*h#i(int:k)Size of the subset*/
  get(&n); pop(); /*h#i(int:n)Size of the total set*/

  prod = 1.0;
  for(i=0; i<k; i++){
     prod *= n;
     n--;
  }
  Resultpr(doreal,&prod); /*h#o(real:p)Number of permutations*/
}


/*h#f*/ void pick()
/*h# Copy the i-th item on the stack onto the top. Remember
  h# that counting starts from zero, so that "1 pick" will
  h# have the same effect as "over". An error will result
  h# if you attempt to copy beyond the current contents of
  h# the stack. */
{ spointer spx,spy,spt;
  Long      sizey,n;

  get(&n); pop(); /*h#i(int:n)Stack location to copy*/

  if (stksize()<(n+1)) StackError("root","pick");

  if(n==0) Dup();
  else{
     spx   = spr(spi(n-1,sp));
     spy   = spr(spi(n,sp));
     spt   = (spointer)(stk+sp+1);
     sizey = spx-spy;
     memcpy(spt,spy,sizey*sizeof(spx));
     sp    = sp + sizey;
  }                                      /*h#o(any:value)*/
}

/*h#f*/ void Pow2()
/*h# Given nu, return the value of 2 raised to this power.*/
{ Long nu,p;

  get(&nu); pop(); /*h#i(int:nu)The exponent*/

  p=1;
  p <<= nu;
  Resultpi(doint,&p);  /*h#o(int:p)Result*/
}

/*h#f*/ void roll()
/*h# Move the i-th item on the stack onto the top. Remember
  h# that counting starts from zero, so that "2 roll" will
  h# have the same effect as "rot". An error will result
  h# if you attempt to copy beyond the current contents of
  h# the stack. */
{ spointer spx,spy,spt;
  Long      sizex,sizey,n;

  get(&n); pop(); /*h#i(int:n)Stack location to move*/

  if (stksize()<(n+1)) StackError("root","roll");

  spx   = spr(spi(n-1,sp));
  spy   = spr(spi(n,sp));
  spt   = (spointer)(stk+sp+1);
  sizex = spt-spx;
  sizey = spx-spy;
  memcpy(spt,spy,sizey*sizeof(spx));
  memcpy(spy,spx,sizex*sizeof(spx));
  memcpy(spy+sizex,spt,sizey*sizeof(spx));  /*h#o(any:value)*/
}

/*h#f*/ void sci()
/*h# Set the number of digits after the decimal point for displaying real
  h# numbers in scientific notation. One additional digit is displayed
  h# before the decimal point.*/

{ get(&nfix);  /*h#i(int:nfix)The number of digits*/
  nfix *= -1;
  pop();
}

/*h#f*/ void stringjustify()
/*h# Right justify a string in a specified field width.
  h#
  h# Example: "abc" 6 justify (results in "   abc") */
{ char s1[KSTR],s2[KSTR];
  Long l,n;

  if (AssertStack(2,dostr,doint,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL)) StackError("int","justify");

  get(&n); pop();  /*h#i(int:n)Field width*/
  get(s1);  pop(); /*h#i(string:s1)String to be justified*/

  l = strlen(s1);
  memset(s2,' ',KSTR);
  strcpy(s2+n-l,s1);
  Resultps(dostr,s2);  /*h#o(string:s2)Justified string*/
}

/*h#f*/ void stringstrjustify()
/*h# Right justify a string in a specified field width with
  h# a specified leading character. Only the first character
  h# is used from the string s2. If s2 is empty, then a space
  h# will be used.
  h#
  h# Example: "5" "0" 3 strjustify (results in "005") */

{ char s1[KSTR],s2[KSTR],s3[KSTR],c;
  Long l,n;

  if (AssertStack(3,dostr,dostr,doint,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL)) StackError("int","strjustify");

  get(&n);  pop(); /*h#i(int:n)Field width*/
  get(s2);  pop(); /*h#i(string:s2)String with leading character*/
  get(s1);  pop(); /*h#i(string:s1)String to be justified*/

  l = strlen(s1);
  c = *s2;
  if(c==0) c = ' ';

  memset(s3,c,KSTR);
  strcpy(s3+n-l,s1);
  Resultps(dostr,s3);  /*h#o(string:s3)Justified string*/
}

/*h#f*/ void stringtab()
/*h# Left justify a string in a field width of n-1. This results
  h# in the next character (if you concatenate strings) being
  h# placed at location n.
  h#
  h# Example: "abc" 6 tab (results in "abc  ")*/
{ CharP s;
  char s1[KSTR];
  Long i,l,n;

  if (AssertStack(2,dostr,doint,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL)) StackError("int","tab");

  get(&n); pop();  /*h#i(int:n)Next character position*/
  get(s1);  pop(); /*h#i(string:s1)*/

  s = s1;
  l = strlen(s1);
  n--;
  for (i=l; i<n; i++) *(s+i) = ' ';
  *(s+n) = '\0';
  Resultps(dostr,s1); /*h#o(string:s2)*/
}

/*h#f*/ void subi()
/*h# Subtract two integers.*/
{ Long x,y,z;

  if (AssertStack(2,doint,doint,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL)) StackError("int","-");

  get(&y); pop(); /*h#i(int:y)*/
  get(&x); pop(); /*h#i(int:x)*/

  z = x-y;
  Resultpi(doint,&z); /*h#o(int:z)Result = x-y*/
} 

/*h#f*/ void upperfreq()
/*h# Return the upper edge frequency of a proportional width band.
  h# This depends on the number of bands per octave, which is
  h# determined by the command "bpo" */
{ double f;
  Long bnd;
  
  get(&bnd); pop();  /*h#i(int:bnd)Band number*/

  f = bandfref*Exp2((bnd-bandbref+0.5)/nbands);
  Resultpr(doreal,&f);   /*h#o(real:f)Upper edge frequency*/
}

/*h#f*/ void vctorlinscale()
/*h# Calculate parameters for a linearly scaled axis of a plot.*/
{ Long   ndiv;
  double zmin,zmax,Major;
  double d,r,rn1,rn2;
  double a,a1,b1,a2,b2,a5,b5,z1,dz,z2;

  if (!AssertItem(0,1,doint)){

     get(&ndiv); pop();  /*h#ia3(int:ndiv)*/
     get(&zmax); pop();  /*h#ia2(real:zmax)*/
     get(&zmin); pop();  /*h#ia1(real:zmin)*/

     if (zmin == zmax){
        printm("It appears there is nothing to scale here.\n");
        Resultpr(doreal,&zmin);
        push(doreal,&zmax);
        Resultpi(doint, &ndiv);
        dostop(); return;
     }
  
     if (ndiv<0) ndiv *= -1;  
     d   = zmax-zmin;
     if (d<=0.) d=1.;
     rn1 = 0.4987654321*ndiv;
     rn2 = 1.5123456789*ndiv;

     a1 = za(1.);
     b1 = zb(1.);
     a2 = za(2.);
     b2 = zb(2.);
     a5 = za(5.);
     b5 = zb(5.);

     if (a1!=b1)      {a=a1; r=1.0;}
     else if (a2!=b2) {a=a2; r=2.0;}
     else if (a5!=b5) {a=a5; r=5.0;}

     dz = r*exp10(a);
     z1 = floor(zmin/dz)*dz;
     z2 = (floor(zmax/dz)+1)*dz;
     push(doreal,&z1);     /*h#oa1(real:z1)*/
     push(doreal,&dz);     /*h#oa2(real:dz)*/
     Resultpr(doreal,&z2); /*h#oa3(real:z2)*/
  }
  else if (!AssertItem(0,1,doreal)){

     if (AssertStack(3,doreal,doreal,doreal,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL)) StackError("root","linscale");

     get(&Major); pop(); /*h#ib3(real:Major)*/
     get(&zmax);  pop(); /*h#ib2(real:zmax)*/
     get(&zmin);  pop(); /*h#ib1(real:zmin)*/

     if (zmin == zmax){
        printm("It appears there is nothing to scale here.\n");
        push(doreal,&zmin);
        push(doreal,&zmax);
        Resultpr(doreal,&Major);
        dostop(); return;
     }
  
     z1 = Major*floor(zmin/Major);
     z2 = Major*ceil(zmax/Major);

     push(doreal,&z1);     /*h#ob1(real:z1)*/
     push(doreal,&Major);  /*h#ob2(real:Major)*/
     Resultpr(doreal,&z2); /*h#ob3(real:z2)*/
  }
  else StackError("root","linscale");
}

/*h#f*/ void vctorlogscale()
/*h# Calculate parameters for a log scaled axis of a plot.*/
{ double zmin,zmax,dz,eps;
  Long   ncycle,nc,a,b;

  eps = 1.e-12;

  if (AssertStack(3,doreal,doreal,doint,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL)) StackError("int","logscale");

  get(&ncycle); pop();  /*h#i(int:ncycle)Number of log cycles */
  get(&zmax);   pop();  /*h#i(real:zmax)Max data value         */
  get(&zmin);   pop();  /*h#i(real:zmin)Min data value         */

  if (zmin == zmax){
     printm("It appears there is nothing to scale here.\n");
     push(doreal,&zmin);
     push(doreal,&zmax);
     Resultpi(doint, &ncycle);
     dostop(); return;
  }

  if (zmin<eps) zmin = eps;
  if (zmax<eps) zmax = eps;
  a    = floor(log10(zmin));
  b    = ceil(log10(zmax));
  nc   = b-a;
  if (ncycle!=0){
     if (ncycle<0)       nc = -ncycle;
     else if (nc>ncycle) nc =  ncycle;
     a = b-nc;
  }
  zmin = exp10((double)a);
  zmax = exp10((double)b);
  dz = 0.0;
  push(doreal,&zmin);  /*h#o(real:zmin) Low end of axis              */
  push(doreal,&dz);    /*h#o(real:dz)   Equal to zero for a log scale*/
  Resultpr(doreal,&zmax);  /*h#o(real:zmax) High end of axis             */
}
       






