/***************************************
 Copyright 2015, by Greg Lobser as an
 unpublished work. All rights reserved.
 ***************************************/

#include <stdio.h>
#include <ctype.h>
#include <stdlib.h>
#include <string.h>
// #include <malloc.h>
#include <memory.h>
#include <math.h>
#include "errormsg.h"
#include "global.h"
#include "ClassOMatrixP.h"
#include "ClassMatrix.h"
#include "ClassVector.h"
#include "ClassSignal.h"
#include "ClassRoot.h"
#include "ClassRootP.h"
#include "ClassList.h"
#include "eispack.h"
#include "must.h"
#include "amtypes.h"

#define SQR(x) ((x)*(x))

extern int    iminarg1,iminarg2;
extern double maxarg1,maxarg2;
extern double sqrarg;
extern char   S[];
extern LongP  indx;

DoubleP datax;

#define IMIN(a,b)(iminarg1=(a),iminarg2=(b),(iminarg1)<(iminarg2) \
                          ? (iminarg1) : (iminarg2))
#define DMAX(a,b)(maxarg1=(a),maxarg2=(b),(maxarg1)>(maxarg2) \
                         ? (maxarg1) : (maxarg2))

extern double amotry();
extern void   amoeba();

int    oomatrixid=0;

DictP    dictomatrix;
MessageP doomatrix;

void ClassOMatrixInit()
{ doomatrix    = (MessageP)malloc(sizeof(*doclass));

  doomatrix->get    = getomatrix;
  doomatrix->put    = putomatrix;
  doomatrix->prn    = prnomatrix;
  doomatrix->id     = idomatrix;
  doomatrix->exc    = excomatrix;
  doomatrix->ctx    = ctxomatrix;
  doomatrix->cmp    = cmpomatrix;

  dictomatrix = dcobj1(NULL,NULL,NULL);

  dcinstall("*"              ,doexec,omtrxmul            ,dictomatrix);
  dcinstall("+"              ,doexec,omtrxadd            ,dictomatrix);
  dcinstall("-"              ,doexec,omtrxsub            ,dictomatrix);
  dcinstall("addrows"        ,doexec,omtrxaddrows        ,dictomatrix);
  dcinstall("amoeba"         ,doexec,omtrxamoeba         ,dictexec  );
  dcinstall("assemble"       ,doexec,omtrxassemble       ,dictomatrix);
  dcinstall("augmentcols"    ,doexec,omtrxaugmentcols    ,dictomatrix);
  dcinstall("augmentrows"    ,doexec,omtrxaugmentrows    ,dictomatrix);
  dcinstall("cholesky"       ,doexec,omtrxcholesky       ,dictomatrix);
  dcinstall("clear"          ,doexec,omtrxclear          ,dictomatrix);
  dcinstall("colmult"        ,doexec,omtrxcolmult        ,dictomatrix);
  dcinstall("colpermutations",doexec,omtrxcolpermutations,dictomatrix);
  dcinstall("copy"           ,doexec,omtrxcpy            ,dictomatrix);
  dcinstall("copyc"          ,doexec,omtrxSMcopyc        ,dictomatrix);
  dcinstall("copyr"          ,doexec,omtrxSMcopyr        ,dictomatrix);
  dcinstall("copycx"         ,doexec,omtrxVMcopycx       ,dictomatrix);
  dcinstall("copycxy"        ,doexec,omtrxVMcopycxy      ,dictomatrix);
  dcinstall("copycy"         ,doexec,omtrxVMcopycy       ,dictomatrix);
  dcinstall("copylm"         ,doexec,omtrxlmcopy         ,dictomatrix);
  dcinstall("copylmc"        ,doexec,omtrxlmccopy        ,dictomatrix);
  dcinstall("copyrx"         ,doexec,omtrxVMcopyrx       ,dictomatrix);
  dcinstall("copyrxy"        ,doexec,omtrxVMcopyrxy      ,dictomatrix);
  dcinstall("copyry"         ,doexec,omtrxVMcopyry       ,dictomatrix);
  dcinstall("determinant"    ,doexec,omtrxdeterminant    ,dictomatrix);
  dcinstall("diagonal"       ,doexec,omtrxdiagonal       ,dictomatrix);
  dcinstall("diagonal?"      ,doexec,omtrxifdiagonal     ,dictomatrix);
  dcinstall("dcom1"          ,doexec,omtrxdcom1          ,dictomatrix);
  dcinstall("draw3d"         ,doexec,pltdraw3d          ,dictomatrix); /*==HELP*/
  dcinstall("eread"          ,doexec,omtrxeread          ,dictomatrix);
  dcinstall("ereadi"         ,doexec,omtrxereadi         ,dictomatrix);
  dcinstall("ewrited"        ,doexec,omtrxewrited        ,dictomatrix);
  dcinstall("ewritef"        ,doexec,omtrxewritef        ,dictomatrix);
  dcinstall("function"       ,doexec,omtrxfunction       ,dictomatrix);
  dcinstall("histcolorimage" ,doexec,histcolorimage     ,dictomatrix);
  dcinstall("histimage"      ,doexec,histimage          ,dictomatrix);
  dcinstall("histlevel"      ,doexec,histlevel          ,dictomatrix);
  dcinstall("identity"       ,doexec,omtrxidentity       ,dictomatrix);
  dcinstall("ijmax"          ,doexec,omtrxijmax          ,dictomatrix); /*HELP*/
  dcinstall("ijmin"          ,doexec,omtrxijmin          ,dictomatrix); /*HELP*/
  dcinstall("image"          ,doexec,image              ,dictomatrix); /*==HELP*/
  dcinstall("imageOMatrix"    ,doexec,imagebytes         ,dictomatrix); /*==HELP*/
  dcinstall("index"          ,doexec,omtrxindex          ,dictomatrix);
  dcinstall("init"           ,doexec,omtrxinit           ,dictomatrix); /*==HELP*/
  dcinstall("inv"            ,doexec,omtrxinverse        ,dictomatrix); /*==HELP*/
  dcinstall("max"            ,doexec,omtrxmax            ,dictomatrix); /*==HELP*/
  dcinstall("mean"           ,doexec,omtrxmean           ,dictomatrix);
  dcinstall("min"            ,doexec,omtrxmin            ,dictomatrix);
  dcinstall("multdiagonal"   ,doexec,omtrxmultdiagonal   ,dictomatrix);
  dcinstall("eigen_sym"      ,doexec,omtrxtqli           ,dictomatrix); /*==HELP*/
  dcinstall("mp"             ,doexec,omtrxgetmp          ,dictomatrix);
  dcinstall("nc"             ,doexec,omtrxgetnc          ,dictomatrix); /*==HELP*/
  dcinstall("nr"             ,doexec,omtrxgetnr          ,dictomatrix); /*==HELP*/
  dcinstall("op4dimensions"  ,doexec,omtrxop4dimensions  ,dictexec);   /*==HELP*/
  dcinstall("op4read"        ,doexec,omtrxop4read        ,dictomatrix); /*HELP*/
  dcinstall("op4readcol"     ,doexec,omtrxop4readcol     ,dictexec);   /*HELP*/
  dcinstall("partition"      ,doexec,omtrxpartition      ,dictomatrix); /*==HELP*/
  dcinstall("partrows"       ,doexec,omtrxpartrows       ,dictomatrix); /*==HELP*/
  dcinstall("partcols"       ,doexec,omtrxpartcols       ,dictomatrix);
  dcinstall("poly"           ,doexec,omtrxpoly           ,dictomatrix); /*==HELP*/
  dcinstall("rank"           ,doexec,omtrxrank           ,dictomatrix); /*==HELP*/
  dcinstall("read"           ,doexec,omtrxread           ,dictomatrix); /*==HELP*/
  dcinstall("readbwbmp"      ,doexec,omtrxreadbwbmp      ,dictomatrix); /*==HELP*/
  dcinstall("readcolorbmp"   ,doexec,omtrxreadcolorbmp   ,dictomatrix); /*==HELP*/
  dcinstall("regression"     ,doexec,omtrxregression     ,dictomatrix);
  dcinstall("rowmult"        ,doexec,omtrxrowmult        ,dictomatrix); /*HELP*/
  dcinstall("rowpermutations",doexec,omtrxrowpermutations,dictomatrix);
  dcinstall("setcol"         ,doexec,omtrxsetcol         ,dictomatrix);
  dcinstall("setpart"        ,doexec,omtrxsetpart        ,dictomatrix);
  dcinstall("setrow"         ,doexec,omtrxsetrow         ,dictomatrix);
  dcinstall("show"           ,doexec,omtrxshow           ,dictomatrix);
  dcinstall("size"           ,doexec,omtrxgetsize        ,dictomatrix);
  dcinstall("solve"          ,doexec,omtrxsolve          ,dictomatrix); /*==HELP*/
  dcinstall("sort"           ,doexec,omtrxsort           ,dictomatrix); /*==HELP*/
  dcinstall("sum"            ,doexec,omtrxsum            ,dictomatrix); /*==HELP*/
  dcinstall("svd"            ,doexec,omtrxsvd            ,dictomatrix);
  dcinstall("trace"          ,doexec,omtrxtrace          ,dictomatrix);
  dcinstall("transpose"      ,doexec,omtrxtranspose      ,dictomatrix); /*==HELP*/
  dcinstall("transpose2"     ,doexec,omtrxRevtranspose   ,dictomatrix); /*==HELP*/
  dcinstall("tred2"          ,doexec,omtrxtred2          ,dictomatrix); /*==HELP*/
  dcinstall("varimax"        ,doexec,omtrxvarimax        ,dictomatrix);
  dcinstall("write"          ,doexec,omtrxwrite          ,dictomatrix); /*==HELP*/
  dcinstall("writebwbmp"     ,doexec,omtrxwritebwbmp     ,dictomatrix); /*==HELP*/
  dcinstall("writecolorbmp"  ,doexec,omtrxwritecolorbmp  ,dictomatrix); /*==HELP*/
  dcinstall("zero"           ,doexec,omtrxzero           ,dictomatrix);
}

/********** Class Methods **********/

/*###*/ void getomatrix(m)
OMatrixP *m;
{ *m = (OMatrixP)(spd(sp)); }

void putomatrix()
{  }

CharP prnomatrix()
{ 
  OMatrixP m;
  static char s[40];
  m = (OMatrixP)(spd(sp));
  sprintf(s,"<OM%u:(%ldx%ld)/%ld>"
     ,m->id,m->nr,m->nc,m->mp);
  return(s);
}

CharP idomatrix()
{ return("omatrix"); }

void excomatrix(c,d)
MessageP  c;
OMatrixP  *d;
{ OMatrixP m;
  SignalP s;
  VectorP v;
  Long n,nsize,nsize1;

  push(c,d);
  if (storing){
          if(test(1,doreal    )) omtrxputvalue();
     else if(test(1,doomatrix )) omtrxcpy     ();
     else if(test(1,dosignal  )){
        get(&m); pop();
        get(&s); pop();
        n  = s->np;

        if(m->nr == 0){
           if(n>m->mp) n = m->mp;
   
           m->nr = n;
           m->nc = 1;
           memcpy(m->data,s->data,n*sizeof(double));
        }
        else{
           nsize  = m->nr * m->nc;
           nsize1 = nsize + m->nr;
           if(nsize1 <= m->mp){
              (m->nc)++;
              memcpy((m->data)+nsize,s->data,n*sizeof(double));
           }
        }
        Result(doomatrix,m);
     }
     else if(test(1,dovector)){
        get(&m); pop();
        get(&v); pop();
        n  = v->np;
        if(m->nr == 0){
           if((2*n)>m->mp) n = (m->mp)/2;

           m->nc = m->nr = 0;
           m->nr = n;
           m->nc = 2;
           memcpy( m->data   ,v->x,n*sizeof(double));
           memcpy((m->data)+n,v->y,n*sizeof(double));
        }
        else{
           nsize  = m->nr * m->nc;
           nsize1 = nsize + (2*m->nr);
           if(nsize1 <= m->mp){
              m->nc += 2;
              memcpy((m->data)+nsize  ,v->x,n*sizeof(double));
              memcpy((m->data)+nsize+n,v->y,n*sizeof(double));
           }
        }
        Result(doomatrix,m);
     }
     if(rstoring) push(c,d);
  }
  storing  = 0;
  rstoring = 0;
  Result(c,d);
}

DictP ctxomatrix()
{ return(dictomatrix); }

Long  cmpomatrix()
{ } 

/********** Local Functions **********/
/********** Installed Functions **********/

void Fread(void *vp, int i1, int i2, FILE *fp)
{ char *cptr;
  Long  i;

  fread(vp,i1,i2,fp);

  if(ifswab){
     cptr = (char*)vp;
     if(i1==4){
        for(i=0; i<i2; i++){
           swab4(cptr+(i*i1));
        }
     }else if (i1==8){
        for(i=0; i<i2; i++){
           swab8(cptr+(i*i1));
        }
     }
  }
}

/*###*/ OMatrixP omatobject(mp)
  Long mp;
{ OMatrixP m;
  DoubleP d;
  if( ((m=(OMatrixP)(malloc(       sizeof(*m))))!=NULL)
    &&((d=(DoubleP)(malloc((mp+1)*sizeof(*d))))!=NULL)
  ){
     m->nr = 0;
     m->nc = 0;
     m->mp = mp;
     m->id = (++oomatrixid);
     m->data = d;
/*
     m->data  = (DoubleP)(&(m->data)+2);
*/
     strcpy(m->tag,"");
     return(m);}
  else {
     printa("unable to allocate memory for this omatrix.\n");
     return(NULL); }
}

/*###*/ OMatrixP RM = NULL;
/*h#f*/ void omtrxregression()
/*h#A simple polynomial fit to the contents of a signal or vector.
    y = c0 + c1*x + c2*x^2 + ... + cn*x^n
    The coefficients c0..cn are returned in coef. The order of fit
    is the final exponent n.*/
{ SignalP s;
  VectorP v;
  OMatrixP coef;
  DoubleP sumy,data,xdata,ydata,Mp;

  double sumx[21],t1,time,a,b,dt,xvalue,yvalue;
  int i,j,nm,nx,ny,vector;
  Long np,order,nr;

  vector=0;
       if(!AssertStack(3,doint,dosignal,doomatrix)) vector=0;
  else if(!AssertStack(3,doint,dovector,doomatrix)) vector=1;
  else StackError("matrix","regression");

  if(RM==NULL) RM = omatobject(100);

  get(&coef);  pop();                      /*h#ia3b3(matrix:coef)*/
  if(vector) get(&v); else get(&s); pop(); /*h#ia2(vector:v)*/
                                           /*h#ib2(signal:s)*/
  get(&order); pop();                      /*h#ia1b1(int:order)*/

  nm = order+1;
  nx = 1+(2*order);
  ny = 1+order;

  RM->nr   = nm;
  RM->nc   = nm;
  coef->nr = nm;
  coef->nc = 1;

  Mp = RM->data;
  nr = RM->nr;

  sumy = coef->data;

  for(i=0; i<20;  i++) sumx[i] = 0.0;
  for(i=0; i<10;  i++) sumy[i] = 0.0;
  for(i=0; i<100; i++) Mp[i]   = 0.0;

  if(vector){
     np    = v->np;
     xdata = v->x;
     ydata = v->y;

     for(i=0; i<np; i++){
        xvalue = *xdata++;
        yvalue = *ydata++;
        a = 1.0;
        for(j=0; j<nx; j++){
           sumx[j] += a;
           a *= xvalue;
        }
        b = yvalue;
        for(j=0; j<ny; j++){
           sumy[j] += b;
           b *= xvalue;
        }
     }
  }
  else{
     np    = s->np;
     t1    = s->t1;
     dt    = s->dt;
     datax = s->data;

     for(i=0; i<np; i++){
        time = t1+(i*dt);
        a = 1.0;
        for(j=0; j<nx; j++){
           sumx[j] += a;
           a *= time;
        }
        b = *data++;
        for(j=0; j<ny; j++){
           sumy[j] += b;
           b *= time;
        }
     }
  }

  datax = sumx;
  for(i=0; i<nm; i++){
     for(j=0; j<nm; j++){
        *omptr(Mp,i,j,nr) = *(datax+j);
     }
     datax++;
  }

  push(doomatrix,RM);   
  omtrxinverse(); push(Lastc,Lastd);
  push(doomatrix,coef); omtrxmul();
  Result(doomatrix,coef);              /*h#=(matrix:coef)*/
}
 
/*h#f*/ void omtrxaddtrend()
/*h# Add a polynomial trend to a signal. The coefficients of the polynomial
  h# are provided in the first column of the matrix "coef", which is
  h# typically a column vector. The zero row is the zero-order coefficient,
  h# the first row is the first-order coefficient, and so on. Let x denote
  h# the signal, and let c denote the vector of coefficients. The signal is
  h# then modified as follows:
  h# 
  h#             x = x + c[0] + c[1]*x + c[2]*x^2 + ... */

{ OMatrixP coef;
  SignalP s;
  DoubleP coefp,datap;
  double  sum,t1,dt,time;
  Long    i,j,order,np;

  if (AssertStack(2,doomatrix,dosignal)) StackError("signal","addtrend");

  get(&s);     pop(); /*h#i(signal:x)*/
  get(&coef);  pop(); /*h#i(matrix:coef)*/

  order = coef->nr - 1;
  coefp = coef->data;
  np    = s->np;
  t1    = s->t1;
  dt    = s->dt;
  datap = s->data;

  for(i=0; i<np; i++){
     j    = order;
     time = t1+(i*dt);
     sum  = coefp[j--];
     while(j>=0){
        sum *= time;
        sum += coefp[j--];
     }
     *datap += sum;
     datap++;
  }
  Result(dosignal,s); /*h#=(signal:x)*/
}

/*h#f*/ void omtrxpoly()
/*h# Provided the coefficients of a polynomial in "coef" evaluate
     the polynomial at x.*/
{ OMatrixP coef;
  double  x; 
  DoubleP coefp;
  double  sum;
  Long    order;
     
  if (AssertStack(2,doreal,doomatrix)) StackError("matrix","poly");

  get(&coef);  pop(); /*h#i(matrix:coef)*/
  get(&x);     pop(); /*h#i(real:x)*/

  order = coef->nr - 1;
  coefp = coef->data;

  sum = coefp[order--];
  while(order>=0){
     sum *= x;
     sum += coefp[order--];
  }
  Resultpr(doreal,&sum); /*h#o(real:y)*/
}
   
/*h#f*/ void omtrxremovetrend()
/*h# Provided the coefficients "coef" of a polynomial evaluate
     the polynomial at each x of the signal and subtract from
     the corresponding y. The coefficients are typically
     calculated by the function "regression."*/
{ OMatrixP coef;
  SignalP s;
  DoubleP coefp,datap;
  double  sum,t1,dt,time;
  Long    i,j,order,np;

  if (AssertStack(2,doomatrix,dosignal)) StackError("signal","removetrend");

  get(&s);     pop(); /*h#i(signal:s)*/
  get(&coef);  pop(); /*h#i(matrix:coef)*/

  order = coef->nr - 1;
  coefp = coef->data;
  np    = s->np;
  t1    = s->t1;
  dt    = s->dt;
  datap = s->data;

  for(i=0; i<np; i++){
     j    = order;
     time = t1+(i*dt);
     sum  = coefp[j--];
     while(j>=0){
        sum *= time;
        sum += coefp[j--];
     }
     *datap -= sum;
     datap++;
  }
  Result(dosignal,s); /*h#=(signal:s)*/
}

/*h#f*/ void omatrx()
/*h# Create a new matrix object.*/
{ OMatrixP m;
  Long mp;

  get(&mp);   pop(); /*h#i(int:mp)Maximum matrix size.*/

  m = omatobject(mp);
  Resultp(doomatrix,m); /*h#o(matrix:m)*/
}

/*h#f*/ void omtrxsetcol()
/*h# Set each element in column "ic" of the matrix to the value "val".*/
{ OMatrixP m;
  Long    ic,i,j,nr,nc,n;
  double  val;
  DoubleP xp;

  if (AssertStack(3,doreal,doint,doomatrix)) StackError("matrix","setcol");

  get(&m);   pop(); /*h#i(matrix:m)*/
  get(&ic);  pop(); /*h#i(int:ic)*/
  get(&val); pop(); /*h#i(real:val)*/

  nr = m->nr;
  nc = m->nc;
  xp = m->data;

  for(i=0; i<nr; i++){
     *omptr(xp,i,ic,nr) = val;
  }
  Result(doomatrix,m); /*h#=(matrix:m)*/
}

/*h#f*/ void omtrxsetrow()
/*h# Set each element in row "ir" of the matrix to the value "val".*/
{ OMatrixP m;
  Long    ir,i,j,nr,nc,n;
  double  val;
  DoubleP xp;

  if (AssertStack(3,doreal,doint,doomatrix)) StackError("matrix","setrow");

  get(&m);   pop(); /*h#i(matrix:m)*/
  get(&ir);  pop(); /*h#i(int:ir)*/
  get(&val); pop(); /*h#i(real:val)*/

  nr = m->nr;
  nc = m->nc;
  xp = m->data;

  for(j=0; j<nc; j++){
     *omptr(xp,ir,j,nr) = val;
  }
  Result(doomatrix,m); /*h#=(matrix:m)*/
}

/*h#f*/ void omtrxsetpart()
/*h# Set each element in a rectangular subset of the matrix to the value "val".*/
{ OMatrixP m;
  Long     ir,i,j,nr,nc,n;
  Long     ir1,ir2,ic1,ic2;
  double  val;
  DoubleP xp;

  if (AssertStack(6,doreal,doint,doint,doint,doint,doomatrix))
     StackError("matrix","setpart");

  get(&m);   pop(); /*h#i(matrix:m)OMatrix to receive the value*/
  get(&ic2); pop(); /*h#i(int:ic2)Ending column*/
  get(&ic1); pop(); /*h#i(int:ic1)Starting column*/
  get(&ir2); pop(); /*h#i(int:ir2)Ending row*/
  get(&ir1); pop(); /*h#i(int:ir1)Starting row*/
  get(&val); pop(); /*h#i(real:val)Value to place in matrix*/

  nr = m->nr;
  nc = m->nc;
  xp = m->data;

  if(ir1<0  )  ir1 = 0;
  if(ir2>=nr)  ir2 = nr-1;
  if(ir1>ir2){ i=ir1; ir1=ir2; ir2=i; }

  if(ic1<0  )  ic1 = 0;
  if(ic2>=nc)  ic2 = nc-1;
  if(ic1>ic2){ i=ic1; ic1=ic2; ic2=i; }

  for(i=ir1; i<=ir2; i++){
     for(j=ic1; j<=ic2; j++){
        *omptr(xp,i,j,nr) = val;
     }
  }
  Result(doomatrix,m); /*h#=(matrix:m)*/
}

/*h#f*/ void omtrxshow()
/*h# Display the contents of a matrix to the screen.*/
{ OMatrixP m;
  DoubleP xp;
  double  t1;
  Long i1,i2,i,ir,ic,nr,nc,np;
  Long j,jj,k,nterms;
  char form1[60],form2[60],st[KSTR],stemp[KSTR];

  if (nfix>=0) nterms = 71/(8+nfix);
  else         nterms = 71/(8-nfix);

nterms = 10;

  if (nfix>=0) sprintf(form1,"%%3ld %%3ld %%%ld.%ldlf",5+nfix,nfix);
  else         sprintf(form1,"%%3ld %%3ld %%%ld.%ldle",7-nfix,-nfix);

  if (nfix>=0) sprintf(form2," %%%ld.%ldlf",5+nfix, nfix);
  else         sprintf(form2," %%%ld.%ldle",7-nfix,-nfix);

  get(&m); pop(); /*h#i(matrix:m)*/

  xp = m->data;
  nr = m->nr;
  nc = m->nc;
  np = nr*nc;

  if (AssertStack(1,doint)) ic=0; else{ get(&ic); pop(); }
  if (AssertStack(1,doint)) ir=0; else{ get(&ir); pop(); }

  if(logging) fprintf(logfile,"--------------------\n");
  for(i=ir; i<nr; i++){
     if ((nc-ic)>nterms) if(printm(" "))return;
     for(j=ic; j<nc; j+=nterms){
        sprintf(st,form1,i,j,*omptr(xp,i,j,nr));
        jj = j+1;
        k  = 1;
        while((jj<nc)&&(k<nterms)){
           sprintf(stemp,form2,*omptr(xp,i,jj,nr));
           strcat(st,stemp);
           jj++; k++;
        }
        if(logging) fprintf(logfile,"     %s\n",st);
        if (printm(st)) return;
     }
  }
  if(logging) fprintf(logfile,"--------------------\n");
}

/*h#f*/ void omtrxidentity()
/*h# Construct an identity matrix.*/

{ OMatrixP m;
  Long    i,j,nr,nc,n;
  DoubleP xp;

  Stack(2); AssertS(doint,doomatrix);
  if(stkerror) StackError("matrix","identity"); 

  get(&m); pop(); /*h#i(matrix:m)*/
  get(&n); pop(); /*h#i(int:n)OMatrix dimension = number of rows and columns*/

  if(n*n > m->mp){
     printa("The matrix is not large enough to contain this identity matrix.\n");
     Resultp(doomatrix,m);
     dostop(); return;
  }

  m->nr = n;
  m->nc = n;

  xp = m->data;

  for(i=0; i<n; i++){
     for(j=0; j<n; j++){
        *omptr(xp,i,j,n) = 0.0;
     }
  }
  for(i=0; i<n; i++){
     *omptr(xp,i,i,n) = 1.0;
  }
  Result(doomatrix,m); /* h#=(matrix:m)*/
}

/*h#f*/ void omtrxindex()
/*h# Write to, or read from, a single entry of a matrix. For example, to
  h# access the second row and third column of a matrix, remembering that
  h# row/column number starts with zero,
  h# 
  h# Examples:
  h# 
  h#    Read:       1 2 A     index
  h#    Write:  2.5 1 2 A --> index */

{ OMatrixP m;
  Long ir,ic,nr,nc,np;
  DoubleP xp;
  double  x;
  CharP use0 = "row col matrix --- x";
  CharP use1 = "real row col matrix --> ---";

  if (storing){

     Stack(4); AssertS(doreal,doint,doint,doomatrix);
     if(stkerror) StackError("matrix","index"); 

     get(&m); pop();  /*h#iA4(matrix:m)*/

     xp = m->data;
     nr = m->nr;
     nc = m->nc;
     np = nr*nc;
     get(&ic);        /*h#iA3(int:ic)*/
     if(ic<0) ic += nc;
     if ((ic>=nc)||(ic<0)){
        printa("The requested column index value is out of range.\n");
        Resultp(doomatrix,m);
        dostop(); return;
     }
     pop();
     get(&ir);        /*h#iA2(int:ir)*/
     if(ir<0) ir+= nr;
     if ((ir>=nr)||(ir<0)){
        printa("The requested row index value is out of range.\n");
        push(doomatrix,m);
        Resultpi(doint,&ir);
        dostop(); return;
     }
     pop();
     get(&x);  pop(); /*h#iA1(real:x)*/
     *omptr(xp,ir,ic,nr) = x;
     storing  = 0;
  }
  else{
     if (AssertStack(2,doint,doomatrix)) StackError("matrix","index");
     get(&m); pop(); /*h#ib3(matrix:m)*/
     xp = m->data;
     nr = m->nr;
     nc = m->nc;
     np = nr*nc;
     get(&ic);
     if(ic<0) ic += nc;
     if ((ic>=nc)||(ic<0)){    /*h#ib2(int:ic)*/
        printa("The requested column index value is out of range.\n");
        Resultp(doomatrix,m);
        dostop(); return;
     }
     pop();
     get(&ir);
     if(ir<0) ir += nr;
     if ((ir>=nr)||(ir<0)){    /*h#ib1(int:ir)*/
        printa("The requested row index value is out of range.\n");
        push(doomatrix,m);
        Resultpi(doint,&ic);
        dostop(); return;
     }
     pop();

     x = *omptr(xp,ir,ic,nr);

     Resultpr(doreal,&x); /*h#ob1(real:x)*/
  }
}

/*h#f*/ void omtrxgetmp()
/*h# Read or set the maximum storage size of a matrix. The maximum
  h# storage size can be increased by writing to this variable. */
{ OMatrixP mat;
  DoubleP d;
  Long m,nr,nc;
  double t;

  get(&mat); pop(); /*h#iA2b1(matrix:mat)*/

  if (storing) {
     if (AssertStack(1,doint)) StackError("matrix","m");
     get(&m); pop(); /*h#iA1(int:m)Max storage size*/
     mat->nr   = 0;
     mat->nc   = 0;
     if (m > mat->mp){
        d = mat->data;
        free(d);
        mat->data = (DoubleP)malloc(m*sizeof(t));
        mat->mp   = m;
     }   
     storing = 0;
  }  
  else {
     m = mat->mp;
     push(doint,&m); /*h#o(int:m)Max storage size*/
  }
  Result(doint,&m);
}   
  
/*h#f*/ void omtrxgetsize()
/*h# Return the total current size (nr*nc) of a matrix.*/
{ OMatrixP m;
  Long mp,nr,nc,nrc;

  get(&m); pop(); /*h#i(matrix:m)*/

  nr = m->nr;
  nc = m->nc;
  nrc = nr*nc;

  /*  push(doint,&nrc); h#o(int:size)*/

  Resultpi(doint,&nrc);
}

/*h#f*/ void omtrxgetnc()
/*h# This command is waiting for further documentation.*/
{ OMatrixP m;
  Long mp,nr,nc;

  get(&m); pop(); /*h#iA2b1(matrix:m)*/

  if (storing) {

     if (AssertStack(1,doint)) StackError("matrix","nc");

     get(&nc); pop(); /*h#iA1(int:nc)*/

     mp = m->mp;
     if (nc>mp) nc=mp;
     if (((m->nr)*nc)>mp) nc = (mp/(m->nr));
     m->nc = nc;
     storing = 0;
  }
  else {
     nc = m->nc;
     push(doint,&nc); /*h#ob1(int:nc)*/
  }
  Result(doint,&nc);
}

/*h#f*/ void omtrxgetnr()
/*h# This command is waiting for further documentation.*/
{ OMatrixP m;
  Long mp,nr,nc;
  get(&m); pop(); /*h#iA2b1(matrix:m)*/
  if (storing) {

     if (AssertStack(1,doint)) StackError("matrix","nr");

     get(&nr); pop(); /*h#iA1(int:nr)*/

     mp = m->mp;
     if (nr>mp) nr=mp;
     if ((nr*(m->nc))>mp) nr = (mp/(m->nc));
     m->nr = nr;
     storing = 0;
  }
  else {
     nr = m->nr;
     push(doint,&nr); /*h#ob1(int:nr)*/
  }
  Result(doint,&nr);
}

/*h#f*/ void omtrxijmax()
/*h# This command is waiting for further documentation.*/
{ OMatrixP m;
  DoubleP t;
  double  mmax;
  Long i,nr,nc,np,imax,jmax;

  get(&m); pop(); /*h#i(matrix:m)*/

  nr = m->nr;
  nc = m->nc;
  np = nr*nc;
  t  = m->data;

  mmax = -BIG;

  for(i=0; i<np; i++){
     if (*t>mmax){
        mmax = *t;
        jmax = i/nr;
        imax = i%nr;
     }
     t++;
  }
  push(doint,&imax);     /*h#o(int:imax)*/
  Resultpi(doint,&jmax); /*h#o(int:jmax)*/
}

/*h#f*/ void omtrxijmin()
/*h# This command is waiting for further documentation.*/
{ OMatrixP m;
  DoubleP t;
  double  mmin;
  Long i,nr,nc,np,imin,jmin;

  get(&m); pop(); /*h#i(matrix:m)*/

  nr = m->nr;
  nc = m->nc;
  np = nr*nc;
  t  = m->data;

  mmin = BIG;

  for(i=0; i<np; i++){
     if (*t<mmin){
        mmin = *t;
        jmin = i/nr;
        imin = i%nr;
     }
     t++;
  }
  push(doint,&imin);     /*h#o(int:imin)*/
  Resultpi(doint,&jmin); /*h#o(int:jmin)*/
}

/*h#f*/ void omtrxmean()
/*h# Calculate the mean of all elements in a matrix.*/
{ OMatrixP m;
  DoubleP t;
  double  mmean;
  Long i,nr,nc,np;

  get(&m); pop(); /*h#i(matrix:m)*/

  nr = m->nr;
  nc = m->nc;
  np = nr*nc;
  t  = m->data;

  mmean = 0;

  for(i=0; i<np; i++){
     mmean += *t;
     t++;
  }
  mmean /= (double)np;
  Resultpr(doreal,&mmean); /*h#o(real:mmean)*/
}

/*h#f*/ void omtrxsort()
/*h# Sort a matrix by its i-th column. The rows of the matrix
  h# remain intact, but are rearranged by the column being sorted.*/
{ OMatrixP m1,m2;
  SignalP y;
  DoubleP xdata,ydata,mp1,mpsave;
  DoubleP xp,yp;
  ULong   i,nr,nc,nrc,c;

  get(&m2); pop(); /*h#i(matrix:m2)Out: Sorted matrix*/
  get(&m1); pop(); /*h#i(matrix:m1)In: OMatrix to be sorted*/
  get(&c);  pop(); /*h#i(int:c)In: Sort by column c*/
  get(&y);  pop(); /*h#i(signal:y)Out: Workspace will be resized if necessary and filled with the sort order*/

  nr  = m1->nr;
  nc  = m1->nc;
  nrc = nr*nc;

  if(c>=nc){
     printm("Attempt to access a column of a matrix which is out of range.");
     dostop(); return;
  }

  storing=1;
  push(doint,&nrc);
  push(doomatrix,m2);
  omtrxgetmp();

  storing=1;
  push(doint,&nr);
  push(dosignal,y);
  getmp();

  xdata = xp = (DoubleP)malloc((nr+1)*sizeof(double));
  ydata = yp = y->data;
  mp1   = (m1->data)+(c*nr);

  for(i=0; i<nr; i++){
     *xp++ = *mp1++;
     *yp++ = (double)i;
  }
  y->t1 = 0.0;
  y->dt = 1.0;
  y->np = nr;


  hpsort(nr,xdata-1,ydata-1);

  push(dosignal,y);
  push(doomatrix,m1);
  push(doomatrix,m2);

  omtrxSpartrows();
  free(xdata);

  Result(doomatrix,m2); /*h#=(matrix:m2)Sorted matrix*/
}

/*h#f*/ void omtrxsum()
/*h# Calculate the sum of all elements in a matrix.*/
{ OMatrixP m;
  DoubleP t;
  double  rsum;
  Long i,nr,nc,np;

  get(&m); pop(); /*h#i(matrix:m)*/

  nr = m->nr;
  nc = m->nc;
  np = nr*nc;
  t  = m->data;

  rsum = 0.0;

  for(i=0; i<np; i++){
     rsum += *t;
     t++;
  }
  Resultpr(doreal,&rsum); /*h#o(real:rsum)*/
}

/*h#f*/ void omtrxmax()
/*h# This command is waiting for further documentation.*/
{ OMatrixP m;
  DoubleP t;
  double  mmax;
  Long i,nr,nc,np;

  get(&m); pop(); /*h#i(matrix:m)*/

  nr = m->nr;
  nc = m->nc;
  np = nr*nc;
  t  = m->data;

  mmax = -BIG;

  for(i=0; i<np; i++){
     if (*t>mmax) mmax = *t;
     t++;
  }
  Resultpr(doreal,&mmax); /*h#o(real:mmax)*/
}

/*h#f*/ void omtrxmin()
/*h# This command is waiting for further documentation.*/
{ OMatrixP m;
  DoubleP t;
  double  mmin;
  ULong i,nr,nc,np;

  get(&m); pop(); /*h#i(matrix:m)*/

  nr = m->nr;
  nc = m->nc;
  np = nr*nc;
  t  = m->data;

  mmin = BIG;

  for(i=0; i<np; i++){
     if (*t<mmin) mmin = *t;
     t++;
  }
  Resultpr(doreal,&mmin); /*h#o(real:mmin)*/
}

/*h#f*/ void omtrxadd()
/*h# Add two matrices. The result is placed into the second matrix.*/

{ OMatrixP m1,m2;
  CharP use = "matrix1 matrix2 --- matrix2";
  Long i,nr,nc,np;
  DoubleP m1p,m2p;

  if (AssertStack(2,doomatrix,doomatrix)) StackError("matrix","+");


  get(&m2); pop(); /*h#i(matrix:m2)*/
  get(&m1); pop(); /*h#i(matrix:m1)*/

  if(((m1->nr)!=(m2->nr))||((m1->nc)!=(m2->nc))){
     printa("These matrices are not compatible in size!\n");
     push(doomatrix,m1);
     Resultp(doomatrix,m2);
     dostop(); return;
  }
  else{
     np = (m1->nr)*(m1->nc);
     m1p = m1->data;
     m2p = m2->data;
     for(i=0; i<np; i++){
        *m2p = (*m1p)+(*m2p);
        m1p++;
        m2p++;
     }
     Result(doomatrix,m2); /* h#=(matrix:m2)OMatrix result*/
  }
}

/*h#f*/ void omtrxsub()
/*h# Subtract two matrices. The result is placed into the second matrix.*/

{ OMatrixP m1,m2;
  CharP use = "matrix1 matrix2 --- matrix2";
  Long i,nr,nc,np;
  DoubleP m1p,m2p;

  if (AssertStack(2,doomatrix,doomatrix)) StackError("matrix","-");

  get(&m2); pop(); /*h#i(matrix:m2)*/
  get(&m1); pop(); /*h#i(matrix:m1)*/

  if(((m1->nr)!=(m2->nr))||((m1->nc)!=(m2->nc))){
     printa("These matrices are not compatible in size!\n");
     push(doomatrix,m1);
     Resultp(doomatrix,m2);
     dostop(); return;
  }
  else{
     np = (m1->nr)*(m1->nc);
     m1p = m1->data;
     m2p = m2->data;
     for(i=0; i<np; i++){
        *m2p = (*m1p)-(*m2p);
        m1p++;
        m2p++;
     }
     Result(doomatrix,m2); /* h#=(matrix:m2)*/
  }
}

/*h#f*/ void omtrxmul()
/*h# Multiplication of a matrix by another matrix or by a scalar.*/

{ OMatrixP m1,m2,m3;
  CharP use = "matrix1 matrix2 matrix3 --- matrix3";
  Long i,j,k,nr1,nc1,nr2,nc2,np;
  double  factor;
  DoubleP m1p,m2p,m3p,m3psave;
  DoubleP m1P,m2P;

  Stack(2);
  AssertI(1,2,doomatrix,doreal);
  if(stkerror) StackError("matrix","*"); 

  get(&m2); pop(); /*h#ia2b2(matrix:m2)*/

  if(test(0,doomatrix)){
     get(&m1); pop(); /*h#ia1(matrix:m1)matrix multiplier*/

     if((m1->nc)!=(m2->nr)){
        printa("These matrices are not compatible in size!\n");
        push(doomatrix,m1);
        Resultp(doomatrix,m2);
        dostop(); return;
     }

     np = (m1->nr)*(m2->nc);
     if (np>(m2->mp)){
        printa("The resulting matrix multiplication is too large!\n");
        push(doomatrix,m2);
        Resultp(doomatrix,m1);
        dostop(); return;
     }
     else{
        m3p = m3psave = (DoubleP)malloc(np*sizeof(*m3p));

        nr1 = m1->nr;
        nc1 = m1->nc;
        nr2 = m2->nr;
        nc2 = m2->nc;

        m1P = m1->data;
        m2P = m2->data;
        for (j=0; j<nc2; j++){
           for (i=0; i<nr1; i++){
              m1p  = m1P;
              m2p  = m2P;
              *m3p = 0.0;
              for (k=0; k<nc1; k++){
                 *m3p += (*m1p)*(*m2p);
                 m1p += nr1;
                 m2p++;
              }
              m3p++;
              m1P++;
           }
           m2P += nr2;
           m1P = m1->data;
        }

        m2p = m2->data;
        m3p = m3psave;
        for (i=0; i<np; i++) *m2p++ = *m3p++;
        m2->nr = nr1;
        m2->nc = nc2;
        Result(doomatrix,m2);
        free(m3psave);
     }
  }
  else{
     get(&factor); pop(); /*h#ib1(real:factor)scalar multiplier*/
     np  = (m2->nr)*(m2->nc);
     m2p = m2->data;
     for(i=0; i<np; i++) *m2p++ *= factor;
     Result(doomatrix,m2);   /*h#=a1b1(matrix:m2)matrix result*/
  }
}

/*h#f*/ void omtrxmultdiagonal()
/*h# Multiplication of two matrices, but only the calculations that
  h# go into the diagonal.*/
{ OMatrixP m1,m2;
  SignalP s1;
  CharP use = "matrix1 matrix2 matrix3 --- matrix3";
  Long i,j,k,nr1,nc1,nr2,nc2,np;
  double  factor;
  DoubleP m1p,m2p;
  DoubleP m1P,m2P;
  DoubleP x1p;
  double  r;

  if (AssertStack(3,dosignal,doomatrix,doomatrix)) StackError("matrix","multdiagonal");

  get(&m2); pop(); /*h#i(matrix:m2)Second matrix of product m1*m2*/
  get(&m1); pop(); /*h#i(matrix:m1)First matrix*/
  get(&s1); pop(); /*h#i(signal:s1)Signal to receive the diagonal terms of the product*/

  if((m1->nc)!=(m2->nr)){
     printa("These matrices are not compatible in size!\n");
     push(doomatrix,m1);
     Resultp(doomatrix,m2);
     dostop(); return;
  }

  np = m1->nr;
  if(np < m2->nc) np = m2->nc;
  if (np>(s1->mp)){
     printa("The resulting matrix multiplication is too large!\n");
     push(doomatrix,m2);
     push(doomatrix,m1);
     Resultp(dosignal,s1);
     dostop(); return;
  }
  else{
     nr1 = m1->nr;
     nc1 = m1->nc;
     nr2 = m2->nr;
     nc2 = m2->nc;

     m1P = m1->data;
     m2P = m2->data;
     x1p = s1->data;
     for (i=0; i<nr1; i++){
        m1p = m1P;
        m2p = m2P;
        r   = 0.0;
        for (j=0; j<nc1; j++){
           r   += (*m1p)*(*m2p);
           m1p += nr1;
           m2p++;
        }
        *x1p++ = r;
        m1P++;
        m2P += nr2;
     }
     s1->np = nr1;
     s1->t1 = 0.0;
     s1->dt = 1.0;
     Result(dosignal,s1); /*h#o(signal:s1)The diagonal terms of the product*/
  }
}

/*h#f*/ void omtrxaddrows()
/*h# Add the contents of a signal to each row of a matrix. The signal
  h# length and column dimension of the matrix must match.*/
{ OMatrixP m1;
  SignalP s1;
  Long i,j,nr,nc,np,n;
  DoubleP m1p,xp;
  double  r;

  if (AssertStack(2,dosignal,doomatrix)) StackError("matrix","addrows");

  get(&m1); pop(); /*h#i(matrix:m1)*/
  get(&s1); pop(); /*h#i(signal:s1)*/

  if((s1->np)!=(m1->nc)){
     printa("This matrix and signal are compatible in size!\n");
     push(dosignal,s1);
     Resultp(doomatrix,m1);
     dostop(); return;
  }
  else{
     n   = (m1->nr);
     m1p = m1->data;
     xp  = s1->data;
     for(j=0; j<m1->nc; j++){
        r = *xp++;
        for(i=0; i<n; i++) *m1p++ += r;
     }
     Result(doomatrix,m1); /* h#=(matrix:m1)*/
  }
}

/*h#f*/ void omtrxinit()
/*h# This command is waiting for further documentation.*/
{ OMatrixP m;
  CharP use = "a00 ... anrnc nr nc matrix --- ";
  Long i,nr,nc,np;
  DoubleP mp;
  double  x;

  chk(1,doint ,"init",1,use);
  chk(2,doint ,"init",2,use);

  if (AssertStack(3,doint,doint,doomatrix)) StackError("matrix","init");

  get(&m);  pop(); /*h#i(matrix:m)*/
  get(&nc); pop(); /*h#i(int:nc)*/
  get(&nr); pop(); /*h#i(int:nr)*/
                   /*h#i(real:x(1)(1) ... x(nr)(nc))*/

  np = nr*nc;
  x  = 0.0;

  if (nr*nc>(m->mp)){
     printa("This matrix does not have enough space allocated.\n");
     push(doint,&nr);
     push(doint,&nc);
     Resultp(doomatrix,m);
     dostop(); return;
  }
  else{
     m->nr = nc;
     m->nc = nr;
     mp = (m->data)+np-1;
     for(i=(np-1); i>=0; i--){
        if (test(0,doreal)){
           get(&x); pop();
        }
        *mp-- = x;
     }
     pop();
     Resultp(doomatrix,m);
     omtrxtranspose();
  }
}

/*###*/ LongP ivector(nlm,nh)
Long nlm,nh;
{ LongP v;

  v = (LongP)malloc((unsigned)(nh-nlm+1)*sizeof(Long));
  if (!v) printa("Allocation failure in ivector()\n");
  return(v-nlm);
}

/*###*/ void free_ivector(v,nlm,nh)
LongP v;
Long  nlm,nh;
{ free(v+nlm);
}

/*###*/ DoubleP vector(nlm,nh)
Long nlm,nh;
{ DoubleP v;

  v = (DoubleP)malloc((unsigned)(nh-nlm+1)*sizeof(double));
  if (!v){
     printa("Allocation error in vector.\n");
     dostop(); return(NULL);
  }
  return(v-nlm);
}

/*###*/ void free_vector(v,nlm,nh)
DoubleP v;
Long nlm,nh;
{ 
free((CharP)(v+nlm));
}

/*###*/ void ocholdc(b,n,a)
double **a,**b;
Long     n;
{ Long   i,j,k;
  double sum;
  double  *p;

  p = vector(1,n);

  for(i=1; i<=n; i++){
     for(j=i; j<=n; j++){
        a[i][j] = b[i][j];
     }
  }

  for(i=1; i<=n; i++){
     for(j=i; j<=n; j++){
        for(sum=a[i][j],k=i-1; k>=1; k--) sum -= a[i][k]*a[j][k];
        if(i==j){
           if(sum<=0.0){
              printa("cholesky failed - matrix not positive definite.\n");
              dostop();
              free_vector(p,1,n);
              return;
	   }
           p[i] = sqrt(sum);
        }else a[j][i] = sum/p[i];
     }
  }

  for(i=1; i<=n; i++){
     for(j=i; j<=n; j++){
        a[i][j] = a[j][i];
        a[j][i] = 0.0;
/*
        a[i][j] = 0.0;
*/
     }
  }
  for(i=1; i<=n; i++){
     a[i][i] = p[i];
  }
  free_vector(p,1,n);
}
  
/*h#f*/ void omtrxcholesky()
/*h# Cholesky decomposition of a matrix. For this to be successful, the
  h# matrix must be 1) square, 2) symmetric, and 3) positive definite.
  h# The following equation will be satisfied: a = v*t(v)*/

{ OMatrixP a,v;
  Long    i,m,n;
  DoubleP *am,*vm;

  get(&v); pop(); /*h#i(matrix:v)*/
  get(&a); pop(); /*h#i(matrix:a)*/

  m = a->nr;
  n = a->nc;

  if(m!=n){
     printa("This matrix is not square!\n");
     dostop();
     return;
  }

  vm = (DoubleP *) malloc((unsigned)((n+1)*sizeof(DoubleP)));
  am = (DoubleP *) malloc((unsigned)((n+1)*sizeof(DoubleP)));

  for (i=1; i<=n; i++){
     vm[i] = (DoubleP)(((v->data)-1)+(n*(i-1)));
     am[i] = (DoubleP)(((a->data)-1)+(n*(i-1)));
  }
 
  ocholdc(am,n,vm);

  v->nr = n;
  v->nc = n;

  free(am);
  free(vm);

  Result(doomatrix,v); /* h#=(matrix:v)*/

}

/*h#f*/ void omtrxclear()
/*h# Clear a matrix. Really, this just sets the row and column dimensions
  h# back to zero.*/

{ OMatrixP m;

  get(&m ); pop(); /*h#i(matrix:m)*/

  m->nr = 0;
  m->nc = 0;

}

/*h#f*/ void omtrxputvalue()
/*h# Append a real value to the end of a matrix, if there is space for
  h# it. The matrix is dimensioned as an nx1 vector, and the size
  h# size of the matrix is incremented by one.*/

{ OMatrixP m;
  double  r;
  long    i,msize,n,nr,nc;
  
  if (AssertStack(2,doreal,doomatrix)) StackError("matrix","putvalue");
  
  get(&m); pop(); /*h#i(matrix:s)OMatrix to receive the data*/
  get(&r); pop(); /*h#i(real:r)Real data value*/

  nr    = m->nr;
  nc    = m->nc; 
  msize = m->mp;
  n     = nr*nc;

  if(n>=msize){
     printf("OMatrix is full\n");
     dostop();
     return;
  }

  *((m->data)+n) = r;
   m->nr = n+1;
   m->nc = 1;

  Result(doomatrix,m); /*h#=(matrix:m)*/
}

/*h#f*/ void omtrxcpy()
/*h# Copy from one matrix to another. OMatrix "m2" is overwritten by "m1".*/

{ OMatrixP m1,m2;
  Long nr,nc;

  if (AssertStack(2,doomatrix,doomatrix)) StackError("matrix","copy");

  get(&m2); pop(); /*h#i(matrix:m2)*/
  get(&m1); pop(); /*h#i(matrix:m1)*/
  nr = m1->nr;
  nc = m1->nc;
  if ((nr*nc)>(m2->mp)){
     printa("Not enough space allocated in the receiving matrix!\n");
     push(doomatrix,m1);
     Resultp(doomatrix,m2);
     dostop(); return;
  }
  m2->nr = nr;
  m2->nc = nc;
  memcpy(m2->data,m1->data,nr*nc*sizeof(double));
  Result(doomatrix,m2); /* h#=(matrix:m2)*/
}

#define TINY 1.0e-20;

/*###*/ int oludcmp(a,n,indx,d)
LongP indx;
Long  n;
DoubleP *a,d;
{ Long i,imax,j,k;
  double Big,dum,sum,temp;
  DoubleP vv,vector();
  double eps=1.e-12;

  vv = vector(1,n);
  *d=1.0;
  for(i=1; i<=n; i++){
     Big=0.0;
     for(j=1; j<=n; j++) if ((temp=fabs(a[j][i]))>Big) Big=temp;
     if (fabs(Big)<eps) return(1);
     vv[i]=1./Big;
  }
  for(j=1; j<=n; j++){
     for(i=1; i<j; i++){
        sum=a[j][i];
        for(k=1; k<i; k++) sum -= a[k][i]*a[j][k];
        a[j][i] = sum;
     }
     Big = 0.0;
     for(i=j; i<=n; i++) {
        sum=a[j][i];
        for(k=1; k<j; k++) sum -= a[k][i]*a[j][k];
        a[j][i] = sum;
        if ((dum=vv[i]*fabs(sum))>=Big){
           Big=dum;
           imax=i;
        }
     }
     if (fabs(Big)<eps) return(1);
     if (j!=imax){
        for(k=1; k<=n; k++){
           dum=a[k][imax];
           a[k][imax]=a[k][j];
           a[k][j]=dum;
        }
        *d = -(*d);
        vv[imax]=vv[j];
     }
     indx[j]=imax;
     if (a[j][j]==0.0) a[j][j]=TINY;
     if (j!=n){
        dum=1./(a[j][j]);
        for(i=j+1; i<=n; i++) a[j][i] *= dum;
     }
  }
  free_vector(vv,1,n);
  return(0);
}

/*###*/ void olubksb(a,n,indx,b)
DoubleP *a;
LongP    indx;
double   b[];
Long n;
{ Long i,ip,j;
  Long ii=0;
  double sum;

  ii=0;
  for(i=1; i<=n; i++){
     ip=indx[i];
     sum=b[ip];
     b[ip] = b[i];
     if (ii) for(j=ii; j<=i-1; j++) sum -= a[j][i]*b[j];
     else if (sum) ii=i;
     b[i]=sum;
  }
  for(i=n; i>=1; i--){
     sum=b[i];
     for(j=i+1; j<=n; j++) sum -= a[j][i]*b[j];
     b[i]=sum/a[i][i];
  }
}

/*h#f*/ void omtrxinverse()
/*h# This command is waiting for further documentation.*/
{ OMatrixP a;
  DoubleP *am,*bm,col;
  double   d;
  Long nra,nca;
  DoubleP ta;
  Long   i,j,np;

  get(&a); /*h#i(matrix:a)*/

  nra = a->nr;
  nca = a->nc;

  if (nra!=nca){
     printa("OMatrix is not square.\n");
     dostop(); return;
  }
  if (nra==0){
     printa("This matrix is empty.\n");
     dostop(); return;
  }

  am = (DoubleP *) malloc((unsigned)((nra+1)*sizeof(DoubleP)));
  bm = (DoubleP *) malloc((unsigned)((nra+1)*sizeof(DoubleP)));
  col= (DoubleP)   malloc((unsigned)((nra+1)*sizeof(double  )));

  for (i=1; i<=nca; i++) am[i] = (DoubleP)(((a->data)-1)+(nra*(i-1)));
  for (i=1; i<=nca; i++) 
     bm[i] = (DoubleP)malloc((unsigned)((nra+1)*sizeof(double  )));

  if (matinverse(am,bm,&d,col,nra)) {
     printa("This matrix is singular (and may have been destroyed)!\n");
     dostop(); return;
  }
  pop();
  for(i=1; i<=nra; i++) for(j=1; j<=nra; j++) am[j][i] = bm[i][j];

  free(am);
  free(col);
  for (i=1; i<=nca; i++) free(bm[i]);
  free(bm);

  Result(doomatrix,a); /*h#=(matrix:a)*/
}

/*h#f*/ void omtrxsolve()
/*h# This command is waiting for further documentation.*/
{ OMatrixP  a,b;
  DoubleP *am,*bm,col;
  double   d;
  Long nra,nca,nrb,ncb;
  DoubleP ta;
  Long   i,j,np;

  get(&b); pop(); /*h#i(matrix:b)*/
  get(&a); pop(); /*h#i(matrix:a)*/

  nra = a->nr;
  nca = a->nc;
  nrb = b->nr;
  ncb = b->nc;

  if (nra!=nca){
     printa("OMatrix is not square.\n");
     dostop(); return;
  }
  if(nca!=nrb){
     printa("These matrices are not consistent.\n");
     dostop(); return;
  }
  if (nra==0){
     printa("This matrix is empty.\n");
     dostop(); return;
  }

  am = (DoubleP *) malloc((unsigned)((nra+1)*sizeof(DoubleP)));
  bm = (DoubleP *) malloc((unsigned)((nra+1)*sizeof(DoubleP)));
  col= (DoubleP)   malloc((unsigned)((nra+1)*sizeof(double  )));

  for (i=1; i<=nca; i++) am[i] = (DoubleP)(((a->data)-1)+(nra*(i-1)));
  for (i=1; i<=ncb; i++) bm[i] = (DoubleP)(((b->data)-1)+(nra*(i-1)));

  if (matsolve(am,bm,col,nra,ncb)) {
     i = 0;
     Resultpi(doint,&i);
     free(am);
     free(col);
     free(bm);
  }
  else{
     free(am);
     free(col);
     free(bm);
     Result(doomatrix,b); /*h#=(matrix:b)*/
  }
}

/*h#f*/ void omtrxassemble()
/*h# Add matrix A to matrix B. A is typically of smaller dimension, and
  h# the row and column indices into B are provided. This function is
  h# provided for the purpose of assembling a large stiffness (or mass)
  h# matrix from many element matrices.*/

{ OMatrixP a,b;
  DoubleP ap,bp;
  Long    nra,nrb,nca,ncb;
  Long   *indx;
  Long    i,j,ii,jj;

  get(&b); pop(); /*h#i(matrix:B)*/
  get(&a); pop(); /*h#i(matrix:A)*/

  nra = a->nr;
  nca = a->nc;
  nrb = b->nr;
  ncb = b->nc;

  if((nra!=nca)||(nrb!=ncb)){
     printf("assemble: matrix not square\n");
     dostop();
     return;
  }

  ap = a->data;
  bp = b->data;

  indx = (Long*)malloc(nra*sizeof(Long));

  for(i=nra-1; i>=0; i--){
     get(indx+i); pop();    /*h#i(int:indx)Index values (nrows(A) in number)*/
  }

  for(i=0; i<nra; i++){
     ii = indx[i];
     for(j=0; j<nca; j++){
        jj = indx[j]; 
        if((jj>nrb)||(ii>nrb)||(i>nra)||(j>nra)){
           printf("assemble: index out of range\n");
           dostop();
           return;
        }
        *omptr(bp,ii,jj,ncb) += *omptr(ap,i,j,nca);
     }
  }
  free(indx);
}

/*h#f*/ void omtrxaugmentcols()
/*h# Concatenate the columns of m2 to the columns of m1 and place the
  h# result into m3. For example, if both m1 and m2 have two columns, then
  h# m3 will have four columns, the first two from m1 and the last two from
  h# m2.*/

{ OMatrixP m1,m2,m3;
  CharP use = "matrix1 matrix2 matrix3 --- matrix3";
  Long    i,j,k,nr1,nc1,nr2,nc2,nr3,nc3,np;
  DoubleP m1p,m2p,m3p;

  if (AssertStack(3,doomatrix,doomatrix,doomatrix))
     StackError("matrix","augmentcols");

  get(&m3); pop(); /*h#i(matrix:m3)*/
  get(&m2); pop(); /*h#i(matrix:m2)*/
  get(&m1); pop(); /*h#i(matrix:m1)*/

  nr1 = m1->nr;
  nc1 = m1->nc;
  nr2 = m2->nr;
  nc2 = m2->nc;

  m1p = m1->data;
  m2p = m2->data;
  m3p = m3->data;

  if(nr1 != nr2){
     printa("These two complex matrices must have the same number of rows!\n");
     push(doomatrix,m1);
     push(doomatrix,m2);
     Resultp(doomatrix,m3);
     dostop(); return;
  }
  if(nr1*(nc1+nc2)>m3->mp){
     printa("This receiving matrix is not large enough!\n");
     push(doomatrix,m1);
     push(doomatrix,m2);
     Resultp(doomatrix,m3);
     dostop();
     return;     
  }
  m3->nr = nr1;
  m3->nc = nc1+nc2;

  for(i=0; i<nr1; i++){
     for(j=0; j<nc1; j++){
        *omptr(m3p,i,j,nr1) = *omptr(m1p,i,j,nr1);
     }
     for(j=0; j<nc2; j++){
        *omptr(m3p,i,j+nc1,nr1) = *omptr(m2p,i,j,nr1);
     }
  }
  Result(doomatrix,m3); /* h#=(matrix:m3)*/
}

/*h#f*/ void omtrxaugmentrows()
/*h# Concatenate the rows of m2 to the columns of m1 and place the
  h# result into m3. For example, if both m1 and m2 have two rows, then
  h# m3 will have four rows, the first two from m1 and the last two from
  h# m2.*/

{ OMatrixP m1,m2,m3;
  CharP use = "matrix1 matrix2 matrix3 --- matrix3";
  Long    i,j,k,nr1,nc1,nr2,nc2,nr3,nc3,np;
  DoubleP m1p,m2p,m3p;

  if (AssertStack(3,doomatrix,doomatrix,doomatrix))
     StackError("matrix","augmentcols");

  get(&m3); pop(); /*h#i(matrix:m3)*/
  get(&m2); pop(); /*h#i(matrix:m2)*/
  get(&m1); pop(); /*h#i(matrix:m1)*/

  nr1 = m1->nr;
  nc1 = m1->nc;
  nr2 = m2->nr;
  nc2 = m2->nc;

  m1p = m1->data;
  m2p = m2->data;
  m3p = m3->data;

  if(nc1 != nc2){
     printa("These two complex matrices must have the same number of columns!\n");
     push(doomatrix,m1);
     push(doomatrix,m2);
     Resultp(doomatrix,m3);
     dostop(); return;
  }
  if(nc1*(nr1+nr2)>m3->mp){
     printa("This receiving matrix is not large enough!\n");
     push(doomatrix,m1);
     push(doomatrix,m2);
     Resultp(doomatrix,m3);
     dostop();
     return;     
  }
  m3->nr = nr1+nr2;
  m3->nc = nc1;

  for(j=0; j<nc1; j++){
     for(i=0; i<nr1; i++){
        *omptr(m3p,i,j,nr1+nr2) = *omptr(m1p,i,j,nr1);
     }
     for(i=0; i<nr2; i++){
        *omptr(m3p,i+nr1,j,nr1+nr2) = *omptr(m2p,i,j,nr2);
     }
  }
  Result(doomatrix,m3); /* h#=(matrix:m3)*/
}

/*h#f*/ void omtrxtrace    ()
/*h# Calculate the trace of a matrix. The trace is the sum
  h# of the elements along the diagonal.*/
{ OMatrixP m1;
  Long i,j,n,nr,nc,np;
  DoubleP m1p;
  double  trace;

  get(&m1); pop(); /*h#i(matrix:m)*/

  n   = nr = m1->nr;
  nc  = m1->nc;

  if(nc<n) n = nc;

  np  = nr*nc;
  m1p = m1->data;

  trace = 0.0;
  for (i=0; i<n; i++){
     trace += *omptr(m1p,i,i,nr);
  }
  Resultpr(doreal,&trace); /*h#=(real:trace)*/
}

/*h#f*/ void omtrxtranspose()
/*h# This command is waiting for further documentation.*/
{ OMatrixP m1;
  Long i,j,nr,nc,np;
  DoubleP m1p,m2p;

  get(&m1); pop(); /*h#i(matrix:m)*/

  nr  = m1->nr;
  nc  = m1->nc;

  np  = nr*nc;
  m1p = m1->data;
  m2p = (DoubleP)malloc(np*sizeof(*m2p));

  for (i=0; i<nr; i++){
     for (j=0; j<nc; j++){
        *omptr(m2p,j,i,nc) = *omptr(m1p,i,j,nr);
     }
  }
  m1->nr = nc;
  m1->nc = nr;
  memcpy(m1p,m2p,np*sizeof(double));
  Result(doomatrix,m1); /*h#=(matrix:m)*/
  free(m2p);
}

/*h#f*/ void omtrxRevtranspose()
/*h# This command is waiting for further documentation.*/
{ OMatrixP m1;
  Long i,j,nr,nc,NR,NC,np;
  DoubleP m1p,m2p;

  get(&m1); pop(); /*h#i(matrix:m)*/

  nr  = m1->nr;
  nc  = m1->nc;
  np  = nr*nc;

  NR  = nr-1;
  NC  = nc-1;

  m1p = m1->data;
  m2p = (DoubleP)malloc(np*sizeof(*m2p));

  for (i=0; i<nr; i++){
     for (j=0; j<nc; j++){
        *omptr(m2p,NC-j,NR-i,nc) = *omptr(m1p,i,j,nr);
     }
  }
  m1->nr = nc;
  m1->nc = nr;
  memcpy(m1p,m2p,np*sizeof(*m2p));
  Result(doomatrix,m1); /*h#=(matrix:m)*/
  free(m2p);
}

/*h#f*/ void image()
/*h# This command is waiting for further documentation.*/
{ OMatrixP m;
  DoubleP t;
  double xo,xd,xm,yo,ym,rpixel;
  Long   nb,count,range,range1,nchar;
  Long   nr,nc,np,i;
  unsigned char   pixel;
  char   form[KSTR];

  if (AssertStack(5,doint,doreal,doreal,doreal,doomatrix))
     StackError("matrix","image");

  get(&m);  pop(); /*h#i(matrix:m)*/
  get(&xm); pop(); /*h#i(real:xm)*/
  get(&xd); pop(); /*h#i(real:xd)*/
  get(&xo); pop(); /*h#i(real:xo)*/
  get(&nb); pop(); /*h#i(int:nb)*/
  
  nr = m->nr;
  nc = m->nc;
  t  = m->data;

  np = nr*nc;

  range = 1;
  for(i=0; i<nb; i++) range *= 2;
  range1 = range-1;

  if (nb==8) nchar=2; else nchar=1;
  sprintf(form,"%%0%ldx",nchar);

  count=0;
  if (xd==0.0){
     ym = log(xm);
     yo = log(xo);
     for(i=0; i<np; i++){
        count++;
        rpixel = floor(0.5+(range1*(log(*t++)-yo)/(ym-yo)));
        rpixel = min(range1,rpixel);
        rpixel = max(0.,rpixel);
        pixel = range1-rpixel;
        fprintf(pltf,form,pixel);
        if (count==32){ fprintf(pltf,"\n"); count=0; }
     }
  }
  else{
     ym = xm;
     yo = xo;
     for(i=0; i<np; i++){
        count++;
        rpixel = floor(0.5+(range1*((*t++)-yo)/(ym-yo)));
        rpixel = min(range1,rpixel);
        rpixel = max(0.,rpixel);
        pixel = range1-rpixel;
        fprintf(pltf,form,pixel);
        if (count==32){ fprintf(pltf,"\n"); count=0; }
     }
  }
  fprintf(pltf,"\n");
}

/*h#f*/ void imagebytes()
/*h# This command is waiting for further documentation.*/
{ OMatrixP m;
  DoubleP t;
  double xo,xd,xm,yo,ym,rpixel;
  Long   nb,count,range,range1,nchar;
  Long   nr,nc,np,i;
  unsigned char   pixel;
  char   form[KSTR];

  get(&m);  pop(); /*h#i(matrix:m)*/
  
  nr = m->nr;
  nc = m->nc;
  t  = m->data;

  np = nr*nc;

  nchar=2;
  sprintf(form,"%%0%ldx",nchar);

  count=0;
  for(i=0; i<np; i++){
     count++;
     rpixel = *t++;
     rpixel = 255.0-rpixel;
     rpixel = min(255.0,rpixel);
     rpixel = max(  0.0,rpixel);
     pixel  = rpixel;
     fprintf(pltf,form,pixel);
     if (count==32){ fprintf(pltf,"\n"); count=0; }
  }
  fprintf(pltf,"\n");
}

void b2pixel(level,nlevels,x,r1,r2,ipixel,fpixel)
double *level,x,r1,r2,*fpixel;
int nlevels,*ipixel;
{ double *lp;
  double p1,p2,p3;
  int    i1,i2,i3;

  lp = level;
  i1 = 0;
  i3 = nlevels;
  i2 = (i1+i3)/2;
  p1 = lp[i1];
  p2 = lp[i2];
  p3 = lp[i3];

  *fpixel = (x-r1)/(r2-r1);
  *ipixel = (int)(256.0*(*fpixel));

}

void bpixel(level,nlevels,x,ipixel,fpixel)
double *level,x,*fpixel;
int nlevels,*ipixel;
{ double *lp;
  double p1,p2,p3;
  int    i1,i2,i3;

  lp = level;
  i1 = 0;
  i3 = nlevels;
  i2 = (i1+i3)/2;
  p1 = lp[i1];
  p2 = lp[i2];
  p3 = lp[i3];

  while((i3-i1)>1){
     if(x<p2){ i3=i2; p3=p2; }
     else    { i1=i2; p1=p2; }
     i2 = (i1+i3)/2;
     p2 = lp[i2];
  }
  *ipixel = i1;
  *fpixel = (x-p1)/(p3-p1);

}

/*h#f*/ void histcolorimage()
/*h# Given a matrix containing data to be plotted as an image, this
  h# routine scales the data so that approximately equal numbers of
  h# pixels will be drawn at each shade of gray. Larger values appear
  h# as black; smaller values appear as white. The number of shades
  h# of gray in the image can be specified: nb=4:16 nb=8:256. The 
  h# image is then printed to a currently opened postscript plot file.*/

{ OMatrixP m;
  DoubleP t,ts,tsp,lp;
  SignalP xr,xg,xb;
  DoubleP xrp,xgp,xbp;
  double xo,xd,xm,yo,ym,rpixel;
  double level[KSTR+1],fpixel;
  double p1,p2;
  double r1,r2;
  int    nb,count,range,range1,nchar,extra,nlevels;
  Long   nr,nc,np,i,j;
  unsigned int    pixel,pixelr,pixelg,pixelb;
  char   form[KSTR];

  if (AssertStack(8,doint,doreal,doreal,doreal,dosignal,dosignal,dosignal,doomatrix)) 
     StackError("matrix","histcolorimage");

  get(&m);  pop(); /*h#i(matrix:m)OMatrix of image data*/
  get(&xb); pop(); /*h#i(signal:xb)vector of blue intensities*/
  get(&xg); pop(); /*h#i(signal:xg)vector of green intensities*/
  get(&xr); pop(); /*h#i(signal:xr)vector of red intensities*/
  get(&xm); pop(); /*h#i(real:xm)X-axis: max value*/
  get(&xd); pop(); /*h#i(real:xd)X-axis: major grid size*/
  get(&xo); pop(); /*h#i(real:xo)X-axis: min value*/
  get(&nb); pop(); /*h#i(int:nb)2^nb = number of shades of gray (4, or 8)*/

  nr  = m->nr;
  nc  = m->nc;
  t   = m->data;
  xrp = xr->data;
  xgp = xg->data;
  xbp = xb->data;
  np  = nr*nc;

  extra = (nr&1)&&(nb==4);

  if(nb==8) nlevels=256; else nlevels=16;

  tsp = ts = (DoubleP)malloc(np*sizeof(*ts));

  for(i=0; i<np; i++) *tsp++ = *t++;

  t   = m->data;
  tsp = ts;

  qsort(ts,np,sizeof(*t),sortcompare);
  r1 = *ts;
  r2 = *(ts+np-1);

  for(i=0; i<=nlevels; i++){
     j = (i*np)/nlevels;
     j=min(np-1,j);
     level[i] = *(ts+j);
/*
     printf("j np level[%ld] = %ld %ld %le\n",i,j,np,level[i]);   
*/
  }
  range = 1;
  for(i=0; i<nb; i++) range *= 2;
  range1 = range-1;

  if (nb==8) nchar=2; else nchar=1;
  sprintf(form,"%%0%dx",nchar);

  count=0;
  for(i=0; i<nc; i++){
     for(j=0; j<nr; j++) {
        bpixel(level,nlevels,*t,&pixel,&fpixel);
//      b2pixel(level,nlevels,*t,r1,r2,&pixel,&fpixel);

        p1 = xrp[pixel]; p2 = xrp[pixel+1]; pixelr = fpixel*(p2-p1) + p1;
        p1 = xgp[pixel]; p2 = xgp[pixel+1]; pixelg = fpixel*(p2-p1) + p1;
        p1 = xbp[pixel]; p2 = xbp[pixel+1]; pixelb = fpixel*(p2-p1) + p1;

        fprintf(pltf,form,pixelr); count++; if (count==32){ fprintf(pltf,"\n"); count=0; }
        fprintf(pltf,form,pixelg); count++; if (count==32){ fprintf(pltf,"\n"); count=0; }
        fprintf(pltf,form,pixelb); count++; if (count==32){ fprintf(pltf,"\n"); count=0; }
        t++;
     }
     if (extra){
        count++;
        fprintf(pltf,form,0);
        if (count==32){ fprintf(pltf,"\n"); count=0; }
     }
  }
  fprintf(pltf,"\n");
  free(ts);
}

/*h#f*/ void histimage()
/*h# Given a matrix containing data to be plotted as an image, this
  h# routine scales the data so that approximately equal numbers of
  h# pixels will be drawn at each shade of gray. Larger values appear
  h# as black; smaller values appear as white. The number of shades
  h# of gray in the image can be specified: nb=4:16 nb=8:256. The 
  h# image is then printed to a currently opened postscript plot file.*/

{ OMatrixP m;
  DoubleP t,ts,tsp,lp;
  double xo,xd,xm,yo,ym,rpixel;
  double level[257];
  int    nb,count,range,range1,nchar,extra,nlevels;
  Long   nr,nc,np,i,j;
  int    pixel;
  char   form[KSTR];

  if (AssertStack(5,doint,doreal,doreal,doreal,doomatrix)) 
     StackError("matrix","image");

  get(&m);  pop(); /*h#i(matrix:m)OMatrix of image data*/
  get(&xm); pop(); /*h#i(real:xm)X-axis: max value*/
  get(&xd); pop(); /*h#i(real:xd)X-axis: major grid size*/
  get(&xo); pop(); /*h#i(real:xo)X-axis: min value*/
  get(&nb); pop(); /*h#i(int:nb)2^nb = number of shades of gray (4, or 8)*/

  nr = m->nr;
  nc = m->nc;
  t  = m->data;
  np = nr*nc;

  extra = (nr&1)&&(nb==4);

  if(nb==8) nlevels=256; else nlevels=16;

  tsp = ts = (DoubleP)malloc(np*sizeof(*ts));

  for(i=0; i<np; i++) *tsp++ = *t++;

  t   = m->data;
  tsp = ts;

  qsort(ts,np,sizeof(*t),sortcompare);

  for(i=0; i<(nlevels+1); i++){
     j = (i*np)/nlevels;
     j=min(np-1,j);
     level[i] = *(ts+j);
/*
     printf("level[%ld] = %le\n",i,level[i]);   
*/
  }

  level[0]       -= 1.0;
  level[nlevels] += 1.0;

  range = 1;
  for(i=0; i<nb; i++) range *= 2;
  range1 = range-1;

  if (nb==8) nchar=2; else nchar=1;
  sprintf(form,"%%0%dx",nchar);

  count=0;
  for(i=0; i<nc; i++){
     for(j=0; j<nr; j++) {
        count++;
        lp = level;
        pixel=(nlevels);
        while(((*t)>=(*(lp++)))&&(pixel>0)) pixel--;
        t++;
        fprintf(pltf,form,pixel);
        if (count==32){ fprintf(pltf,"\n"); count=0; }
     }
     if (extra){
        count++;
        fprintf(pltf,form,0);
        if (count==32){ fprintf(pltf,"\n"); count=0; }
     }
  }
  fprintf(pltf,"\n");
  free(ts);
}

DoubleP data1;
/*###*/ int sorthistlevel(a,b)
LongP a,b;
{ double aa,bb;

  aa = *(data1+(*a));
  bb = *(data1+(*b));
  if (aa<bb) return(-1);
  else if (aa>bb) return(1);
  else return(0);
}

/*h#f*/ void histlevel()
/*h# The entries of a matrix are sorted. Each entry is then replaced with a
  h# ranking value. These are evenly spaced and range in value from zero to
  h# one.  This operation is also performed by the "histimage" function.*/

{ OMatrixP  m;
  DoubleP  dp,lp;
  LongP    hsp,hs;
  double   xo,xd,xm,yo,ym,rpixel;
  double   level[17],np1;
  int      nb,count,range,range1,nchar;
  Long     nr,nc,np,i,j;
  unsigned char   pixel;
  char     form[KSTR];

  get(&m);  pop(); /*h#i(matrix:m)*/

  nr    = m->nr;
  nc    = m->nc;
  datax = m->data;
  np    = nr*nc;
  np1   = np - 1.;

  hsp = hs = (Long *)malloc(np*sizeof(*hsp));

  for(i=0; i<np; i++) *hsp++ = i;

  qsort(hs,np,sizeof(*hs),sorthistlevel);

  dp  = datax;
  hsp = hs;
  for(i=0; i<np; i++) *dp++ = (*hsp++)/np1;

  free(hs);
}


/*h#f*/ void omtrxwrite()
/*h# This command is waiting for further documentation.*/
{ OMatrixP m;
  Long nr,nc;
  char tag[KSTR],fname[KSTR];
  DoubleP data;
  int sl,sf;

  sl = sizeof(nr);
  sf = sizeof(*data);

  if (AssertStack(2,dostr,doomatrix)) StackError("matrix","write");

  get(&m);    pop(); /*h#i(matrix:m)*/
  get(fname); pop(); /*h#i(string:fname)*/

  nr    = m->nr;
  nc    = m->nc;
  datax = m->data;
  strcpy(tag,m->tag);

  if(!(filp=fopen(fname,"wb"))){
     sprintf(S,"Input file not found in funcMreadbmp."); printm(S);
     dostop();
     return;
  }

  fwrite(&nr,sl,1,filp);
  fwrite(&nc,sl,1,filp);
  fwrite(tag,1,KSTR,filp);
  fwrite(data,sf,nr*nc,filp);
  fclose(filp); filp=NULL;
}

/*#f*/ void omtrxrank()
/*h# Calculate the rank of a matrix. */
{ OMatrixP m;
  Long i,j,nra,nca,n,nrank;
  DoubleP *am;
  double  *av,*avp,*mp,d;

  get(&m); pop(); /*h#i(matrix:m)*/

  mp  = m->data;
  nra = m->nr;
  nca = m->nc;
  n   = min(nra,nca);

  av = (double  *)malloc((n*n+1   )      *sizeof(double ));
  am = (DoubleP *)malloc((unsigned)((n+1)*sizeof(DoubleP)));

  mp  = m->data;
  if(nra<=nca){
     avp = av;
     for(i=0; i<(n*n); i++) *avp++ = *mp++;
  }
  else{
     for (i=0; i<nra; i++){
        for (j=0; j<nca; j++){
           *omptr(av,j,i,nca) = *omptr(mp,i,j,nra);
        }
     }
  }

  for(i=1; i<=n; i++) am[i] = (DoubleP)((av-1)+(n*(i-1)));
                      indx  = (LongP)malloc((n+1)*sizeof(Long));

  ludcmp(am,n,indx,&d);

  nrank = 0;
  for(i=1; i<=n; i++)if(fabs(am[i][i])>epsilon) nrank++;

  free(indx);
  free(am);
  free(av);

  Resultpi(doint,&nrank); /*h#o(int:nrank)OMatrix rank*/
}

/*h#f*/ void omtrxreadbwbmp()
/*h# This command is waiting for further documentation.*/
{ struct {
     unsigned short int type;                 /* Magic identifier            */
     unsigned       int size;                 /* File size in bytes          */
     unsigned short int reserved1;
     unsigned short int reserved2;
     unsigned       int offset;               /* Offset to image data, bytes */
  } header;
 
  struct {
     unsigned       int size;                    /* Header size in bytes      */
                    int width,height;            /* Width and height of image */
     unsigned short int planes;                  /* Number of colour planes   */
     unsigned short int bits;                    /* Bits per pixel            */
     unsigned       int compression;             /* Compression type          */
     unsigned       int imagesize;               /* Image size in bytes       */
                    int xresolution,yresolution; /* Pixels per meter          */
     unsigned       int ncolours;                /* Number of colours         */
     unsigned       int importantcolours;        /* Important colours         */
  } infoheader;
  struct {
     unsigned char r,g,b,a;
  } colourindex[256];
 
  DoubleP          data; 
  OMatrixP          m;
  Long             i,j,nr,nc;
  FILE            *fp;
  int              ifpad,extra;
  unsigned char    c;

  if (AssertStack(2,dostr,doomatrix)) StackError("matrix","read");

  get(&m); pop();
  get(S);  pop(); 
 
  if(!(fp=fopen(S,"rb"))){
     sprintf(S,"Input file not found in funcMreadbmp."); printm(S);
     dostop();
     return;
  }
 
  fread(&header.type                ,2,1,fp);
  fread(&header.size                ,4,1,fp);
  fread(&header.reserved1           ,2,1,fp);
  fread(&header.reserved2           ,2,1,fp);
  fread(&header.offset              ,4,1,fp);
  fread(&infoheader.size            ,4,1,fp);
  fread(&infoheader.width           ,4,1,fp);
  fread(&infoheader.height          ,4,1,fp);
  fread(&infoheader.planes          ,2,1,fp);
  fread(&infoheader.bits            ,2,1,fp);
  fread(&infoheader.compression     ,4,1,fp);
  fread(&infoheader.imagesize       ,4,1,fp);
  fread(&infoheader.xresolution     ,4,1,fp);
  fread(&infoheader.yresolution     ,4,1,fp);
  fread(&infoheader.ncolours        ,4,1,fp);
  fread(&infoheader.importantcolours,4,1,fp);
  fread(colourindex,sizeof(colourindex),1,fp);

  nr    = infoheader.height;
  nc    = infoheader.width;
  extra = (4-(nc%4))%4;
 
  data = m->data;

  printf("-------------------------------------------\n");
  printf("Reading (%s)\n",S);
  printf("nr nc extra = %ld %ld %ld\n",nr,nc,extra);
  printf("header.type                = %d\n" ,(int)header.type                );
  printf("header.size                = %ld\n",(long)header.size                );
  printf("header.reserved1           = %d\n" ,(int)header.reserved1           );
  printf("header.reserved2           = %d\n" ,(int)header.reserved2           );
  printf("header.offset              = %ld\n",(long)header.offset              );
  printf("infoheader.size            = %ld\n",(long)infoheader.size            );
  printf("infoheader.width           = %ld\n",(long)infoheader.width           );
  printf("infoheader.height          = %ld\n",(long)infoheader.height          );
  printf("infoheader.planes          = %d\n" ,(int)infoheader.planes          );
  printf("infoheader.bits            = %d\n" ,(int)infoheader.bits            );
  printf("infoheader.compression     = %ld\n",(long)infoheader.compression     );
  printf("infoheader.imagesize       = %ld\n",(long)infoheader.imagesize       );
  printf("infoheader.xresolution     = %ld\n",(long)infoheader.xresolution     );
  printf("infoheader.yresolution     = %ld\n",(long)infoheader.yresolution     );
  printf("infoheader.ncolours        = %ld\n",(long)infoheader.ncolours        );
  printf("infoheader.importantcolours= %ld\n",(long)infoheader.importantcolours);
//printf("colourindex                = %d\n" ,(int)colourindex                );

  if(infoheader.bits==24){ 
    printm("Not reading color images at this time.");
    dostop();
  }
  else if(infoheader.bits==8){
     for(i=0; i<nr; i++){
        for(j=0; j<nc; j++){
           fread(&c,1,1,fp);
           *omptr(data,(nr-i-1),j,nr) = (double)c;
//         *omptr(data, i      ,j,nr) = (double)c;
        }
        for(j=0; j<extra; j++) fread(&c,1,1,fp);
     }
  }
  fclose(fp);

  m->nr = nr;
  m->nc = nc;

  Result(doomatrix,m); /*h#=(matrix:m)*/
}
 
/*h#f*/ void omtrxwritebwbmp_old()
/*h# This command is waiting for further documentation.*/
{ struct {
     unsigned short int type;                 /* Magic identifier            */
     unsigned       int size;                 /* File size in bytes          */
     unsigned short int reserved1;
     unsigned short int reserved2;
     unsigned       int offset;               /* Offset to image data, bytes */
  } header;
 
  struct {
     unsigned       int size;                    /* Header size in bytes      */
                    int width,height;            /* Width and height of image */
     unsigned short int planes;                  /* Number of colour planes   */
     unsigned short int bits;                    /* Bits per pixel            */
     unsigned       int compression;             /* Compression type          */
     unsigned       int imagesize;               /* Image size in bytes       */
                    int xresolution,yresolution; /* Pixels per meter          */
     unsigned       int ncolours;                /* Number of colours         */
     unsigned       int importantcolours;        /* Important colours         */
  } infoheader;
  struct {
     unsigned char r,g,b,a;
  } colourindex[256];
 
  DoubleP          data; 
  OMatrixP          m;
  Long             i,j,nr,nc;
  FILE            *fp;
  int              ifpad,extra;
  unsigned char    c;

  if (AssertStack(2,dostr,doomatrix)) StackError("matrix","read");

  get(&m); pop();
  get(S);  pop(); 
 
  if(!(fp=fopen(S,"wb"))){
     sprintf(S,"Output file can not be opened for writing in omtrxwritebwbmp."); printm(S);
     dostop();
     return;
  }
 
  nr = m->nr;
  nc = m->nc;

  infoheader.height = nr;
  infoheader.width  = nc;
  infoheader.bits   = 8;
  extra = (4-(nc%4))%4;
 
  data = m->data;

  header.type                 = 19778;
  header.size                 = (nr*(nc+extra)) + 1078;
  header.reserved1            =    0;
  header.reserved2            =    0;
  header.offset               = 1078;
  infoheader.size             =   40;
  infoheader.width            =   nc;
  infoheader.height           =   nr;
  infoheader.planes           =    1;
  infoheader.bits             =    8;
  infoheader.compression      =    0;
  infoheader.imagesize        =    0;
  infoheader.xresolution      =    0;
  infoheader.yresolution      =    0;
  infoheader.ncolours         =    0;
  infoheader.importantcolours =    0;

  for(i=0; i<256; i++){
     colourindex[i].r = i;
     colourindex[i].g = i;
     colourindex[i].b = i;
     colourindex[i].a = 0;
  }

  printf("-------------------------------------------\n");
  printf("Writing (%s)\n",S);
  printf("nr nc extra = %ld %ld %ld\n",nr,nc,extra);
  printf("header.type                = %d\n" ,(int)header.type                 );
  printf("header.size                = %ld\n",(long)header.size                );
  printf("header.reserved1           = %d\n" ,(int)header.reserved1            );
  printf("header.reserved2           = %d\n" ,(int)header.reserved2            );
  printf("header.offset              = %ld\n",(long)header.offset              );
  printf("infoheader.size            = %ld\n",(long)infoheader.size            );
  printf("infoheader.width           = %ld\n",(long)infoheader.width           );
  printf("infoheader.height          = %ld\n",(long)infoheader.height          );
  printf("infoheader.planes          = %d\n" ,(int)infoheader.planes           );
  printf("infoheader.bits            = %d\n" ,(int)infoheader.bits             );
  printf("infoheader.compression     = %ld\n",(long)infoheader.compression     );
  printf("infoheader.imagesize       = %ld\n",(long)infoheader.imagesize       );
  printf("infoheader.xresolution     = %ld\n",(long)infoheader.xresolution     );
  printf("infoheader.yresolution     = %ld\n",(long)infoheader.yresolution     );
  printf("infoheader.ncolours        = %ld\n",(long)infoheader.ncolours        );
  printf("infoheader.importantcolours= %d\n" ,(int)infoheader.importantcolours );

  fwrite(&header.type                ,2,1,fp);
  fwrite(&header.size                ,4,1,fp);
  fwrite(&header.reserved1           ,2,1,fp);
  fwrite(&header.reserved2           ,2,1,fp);
  fwrite(&header.offset              ,4,1,fp);
  fwrite(&infoheader.size            ,4,1,fp);
  fwrite(&infoheader.width           ,4,1,fp);
  fwrite(&infoheader.height          ,4,1,fp);
  fwrite(&infoheader.planes          ,2,1,fp);
  fwrite(&infoheader.bits            ,2,1,fp);
  fwrite(&infoheader.compression     ,4,1,fp);
  fwrite(&infoheader.imagesize       ,4,1,fp);
  fwrite(&infoheader.xresolution     ,4,1,fp);
  fwrite(&infoheader.yresolution     ,4,1,fp);
  fwrite(&infoheader.ncolours        ,4,1,fp);
  fwrite(&infoheader.importantcolours,4,1,fp);

  fwrite(colourindex,sizeof(colourindex),1,fp);
printf("position extra sizeof(colourindex) = %ld %ld %ld\n",ftell(fp),extra,sizeof(colourindex));

  for(i=0; i<nr; i++){
     for(j=0; j<nc; j++){
        c = (unsigned char)*omptr(data,(nr-i-1),j,nr);
//      c = (unsigned char)*omptr(data, i      ,j,nr);
        fwrite(&c,1,1,fp);
     }
     c = 0;
     for(j=0; j<extra; j++) fwrite(&c,1,1,fp);
  }
  fclose(fp);

  Result(doomatrix,m); /*h#=(matrix:m)*/
}
 
/*h#f*/ void omtrxwritebwbmp()
/*h# This command is waiting for further documentation.*/
{ struct {
     unsigned short int type;                 /* Magic identifier            */
     unsigned       int size;                 /* File size in bytes          */
     unsigned short int reserved1;
     unsigned short int reserved2;
     unsigned       int offset;               /* Offset to image data, bytes */
  } header;
 
  struct {
     unsigned       int size;                    /* Header size in bytes      */
                    int width,height;            /* Width and height of image */
     unsigned short int planes;                  /* Number of colour planes   */
     unsigned short int bits;                    /* Bits per pixel            */
     unsigned       int compression;             /* Compression type          */
     unsigned       int imagesize;               /* Image size in bytes       */
                    int xresolution,yresolution; /* Pixels per meter          */
     unsigned       int ncolours;                /* Number of colours         */
     unsigned       int importantcolours;        /* Important colours         */
  } infoheader;
  struct {
     unsigned char r,g,b,a;
  } colourindex[256];
 
  DoubleP          data; 
  OMatrixP          m;
  Long             i,j,nr,nc;
  FILE            *fp;
  int              ifpad,extra,Ifswab;
  short    int     si;
  unsigned char    b1,b2,c;
  char             S1[KSTR],S2[KSTR];

  sprintf(S2,"omtrxwritebwbmp-1\n"); printm(S2);

  if (AssertStack(2,dostr,doomatrix)) StackError("matrix","read");

  get(&m); pop();
  get(S2); pop();
  get(S1); pop();
 
  if(!(fp=fopen(S2,"wb"))){
     sprintf(S2,"Output file can not be opened for writing in omtrxwritebwbmp."); printm(S2);
     dostop();
     return;
  }

  Ifswab = 0;
  if(strcmp(S1,'little-endian')==0) Ifswab = 1;

  nr = m->nr;
  nc = m->nc;

  infoheader.height = nr;
  infoheader.width  = nc;
  infoheader.bits   = 8;
  extra = (4-(nc%4))%4;
 
  data = m->data;

  header.type                 = 19778;
  header.size                 = (nr*(nc+extra)) + 1078;
  header.reserved1            =    0;
  header.reserved2            =    0;
  header.offset               = 1078;
  infoheader.size             =   40;
  infoheader.width            =   nc;
  infoheader.height           =   nr;
  infoheader.planes           =    1;
  infoheader.bits             =    8;
  infoheader.compression      =    0;
  infoheader.imagesize        =    0;
  infoheader.xresolution      =    0;
  infoheader.yresolution      =    0;
  infoheader.ncolours         =    0;
  infoheader.importantcolours =    0;

  for(i=0; i<256; i++){
     colourindex[i].r = i;
     colourindex[i].g = i;
     colourindex[i].b = i;
     colourindex[i].a = 0;
  }

  printf("-------------------------------------------\n");
  printf("Writing (%s)\n",S);
  printf("nr nc extra = %ld %ld %ld\n",nr,nc,extra);
  printf("header.type                = %d\n" ,(int)header.type                 );
  printf("header.size                = %ld\n",(long)header.size                );
  printf("header.reserved1           = %d\n" ,(int)header.reserved1            );
  printf("header.reserved2           = %d\n" ,(int)header.reserved2            );
  printf("header.offset              = %ld\n",(long)header.offset              );
  printf("infoheader.size            = %ld\n",(long)infoheader.size            );
  printf("infoheader.width           = %ld\n",(long)infoheader.width           );
  printf("infoheader.height          = %ld\n",(long)infoheader.height          );
  printf("infoheader.planes          = %d\n" ,(int)infoheader.planes           );
  printf("infoheader.bits            = %d\n" ,(int)infoheader.bits             );
  printf("infoheader.compression     = %ld\n",(long)infoheader.compression     );
  printf("infoheader.imagesize       = %ld\n",(long)infoheader.imagesize       );
  printf("infoheader.xresolution     = %ld\n",(long)infoheader.xresolution     );
  printf("infoheader.yresolution     = %ld\n",(long)infoheader.yresolution     );
  printf("infoheader.ncolours        = %ld\n",(long)infoheader.ncolours        );
  printf("infoheader.importantcolours= %d\n" ,(int)infoheader.importantcolours );

  si = header.type;                  if(Ifswab) swab4(&si);  fwrite(&si ,2,1,fp);
  i  = header.size;                  if(Ifswab) swab4(&i );  fwrite(&i  ,4,1,fp);
  si = header.reserved1;             if(Ifswab) swab4(&si);  fwrite(&si ,2,1,fp);
  si = header.reserved2;             if(Ifswab) swab4(&si);  fwrite(&si ,2,1,fp);
  i  = header.offset;                if(Ifswab) swab4(&i );  fwrite(&i  ,4,1,fp);
  i  = header.size;                  if(Ifswab) swab4(&i );  fwrite(&i  ,4,1,fp);
  i  = infoheader.width;             if(Ifswab) swab4(&i );  fwrite(&i  ,4,1,fp);
  i  = infoheader.height;            if(Ifswab) swab4(&i );  fwrite(&i  ,4,1,fp);
  si = infoheader.planes;            if(Ifswab) swab4(&si);  fwrite(&si ,2,1,fp);
  si = infoheader.bits;              if(Ifswab) swab4(&si);  fwrite(&si ,2,1,fp);
  i  = infoheader.compression;       if(Ifswab) swab4(&i );  fwrite(&i  ,4,1,fp);
  i  = infoheader.imagesize;         if(Ifswab) swab4(&i );  fwrite(&i  ,4,1,fp);
  i  = infoheader.xresolution;       if(Ifswab) swab4(&i );  fwrite(&i  ,4,1,fp);
  i  = infoheader.yresolution;       if(Ifswab) swab4(&i );  fwrite(&i  ,4,1,fp);
  i  = infoheader.ncolours;          if(Ifswab) swab4(&i );  fwrite(&i  ,4,1,fp);
  i  = infoheader.importantcolours;  if(Ifswab) swab4(&i );  fwrite(&i  ,4,1,fp);

  fwrite(colourindex,sizeof(colourindex),1,fp);
printf("position extra sizeof(colourindex) = %ld %ld %ld\n",ftell(fp),extra,sizeof(colourindex));

  for(i=0; i<nr; i++){
     for(j=0; j<nc; j++){
        c = (unsigned char)*omptr(data,(nr-i-1),j,nr);
//      c = (unsigned char)*omptr(data, i      ,j,nr);
        fwrite(&c,1,1,fp);
     }
     c = 0;
     for(j=0; j<extra; j++) fwrite(&c,1,1,fp);
  }
  fclose(fp);

  Result(doomatrix,m); /*h#=(matrix:m)*/
}
 
/*h#f*/ void omtrxreadcolorbmp()
/*h# This command is waiting for further documentation.*/
{ struct {
     unsigned short int type;                 /* Magic identifier            */
     unsigned       int size;                 /* File size in bytes          */
     unsigned short int reserved1;
     unsigned short int reserved2;
     unsigned       int offset;               /* Offset to image data, bytes */
  } header;
 
  struct {
     unsigned       int size;                    /* Header size in bytes      */
                    int width,height;            /* Width and height of image */
     unsigned short int planes;                  /* Number of colour planes   */
     unsigned short int bits;                    /* Bits per pixel            */
     unsigned       int compression;             /* Compression type          */
     unsigned       int imagesize;               /* Image size in bytes       */
                    int xresolution,yresolution; /* Pixels per meter          */
     unsigned       int ncolours;                /* Number of colours         */
     unsigned       int importantcolours;        /* Important colours         */
  } infoheader;
  struct {
     unsigned char r,g,b,a;
  } colourindex[256];

  DoubleP          datar,datag,datab; 
  OMatrixP          mr,mg,mb;
  Long             i,j,nr,nc;
  FILE            *fp;
  int              ifpad,extra,Ifswab;
  short    int     si;
  unsigned char    cr,cg,cb,c;
  unsigned char    b1,b2;

  if (AssertStack(4,dostr,doomatrix,doomatrix,doomatrix)) StackError("matrix","read");

  get(&mb); pop();
  get(&mg); pop();
  get(&mr); pop();
  get(S);   pop(); 
 
  if(!(fp=fopen(S,"rb"))){
     sprintf(S,"Input file not found in funcMreadbmp."); printm(S);
     dostop();
     return;
  }

  fread(&si,2,1,fp);
  b1 = si&255;
  b2 = (si>>8)&255;
  Ifswab = ((b1==77)&&(b2==66));
  fseek(fp,0,0);
 
  fread(&si,2,1,fp); if(Ifswab) swab2(&si); header.type                 = si;
  fread(&i ,4,1,fp); if(Ifswab) swab4(&i ); header.size                 =  i;
  fread(&si,2,1,fp); if(Ifswab) swab2(&si); header.reserved1            = si;
  fread(&si,2,1,fp); if(Ifswab) swab2(&si); header.reserved2            = si;
  fread(&i ,4,1,fp); if(Ifswab) swab4(&i ); header.offset               =  i;
  fread(&i ,4,1,fp); if(Ifswab) swab4(&i ); infoheader.size             =  i;
  fread(&i ,4,1,fp); if(Ifswab) swab4(&i ); infoheader.width            =  i;
  fread(&i ,4,1,fp); if(Ifswab) swab4(&i ); infoheader.height           =  i;
  fread(&si,2,1,fp); if(Ifswab) swab2(&si); infoheader.planes           = si;
  fread(&si,2,1,fp); if(Ifswab) swab2(&si); infoheader.bits             = si;
  fread(&i ,4,1,fp); if(Ifswab) swab4(&i ); infoheader.compression      =  i;
  fread(&i ,4,1,fp); if(Ifswab) swab4(&i ); infoheader.imagesize        =  i;
  fread(&i ,4,1,fp); if(Ifswab) swab4(&i ); infoheader.xresolution      =  i;
  fread(&i ,4,1,fp); if(Ifswab) swab4(&i ); infoheader.yresolution      =  i;
  fread(&i ,4,1,fp); if(Ifswab) swab4(&i ); infoheader.ncolours         =  i;
  fread(&i ,4,1,fp); if(Ifswab) swab4(&i ); infoheader.importantcolours =  i;

  /*
  printf("header.type                 = %d\n",header.type                );
  printf("header.size                 = %d\n",header.size                );
  printf("header.reserved1            = %d\n",header.reserved1           );
  printf("header.reserved2            = %d\n",header.reserved2           );
  printf("header.offset               = %d\n",header.offset              );
  printf("infoheader.size             = %d\n",infoheader.size            );
  printf("infoheader.width            = %d\n",infoheader.width           );
  printf("infoheader.height           = %d\n",infoheader.height          );
  printf("infoheader.planes           = %d\n",infoheader.planes          );
  printf("infoheader.bits             = %d\n",infoheader.bits            );
  printf("infoheader.compression      = %d\n",infoheader.compression     );
  printf("infoheader.imagesize        = %d\n",infoheader.imagesize       );
  printf("infoheader.xresolution      = %d\n",infoheader.xresolution     );
  printf("infoheader.yresolution      = %d\n",infoheader.yresolution     );
  printf("infoheader.ncolours         = %d\n",infoheader.ncolours        );
  printf("infoheader.importantcolours = %d\n",infoheader.importantcolours);
  */

  nr    = infoheader.height;
  nc    = infoheader.width;
  extra = (4-((3*nc)%4))%4;
 
  datar = mr->data;
  datag = mg->data;
  datab = mb->data;

     for(i=0; i<nr; i++){
        for(j=0; j<nc; j++){
           fread(&cb,1,1,fp);
           fread(&cg,1,1,fp);
           fread(&cr,1,1,fp);
if((i==0)&&(j==0)) printf("cr cg cb = %d %d %d\n",cr,cg,cb);
           *omptr(datar,i,j,nr) = (double)cr;
           *omptr(datag,i,j,nr) = (double)cg;
           *omptr(datab,i,j,nr) = (double)cb;
        }
        for(j=0; j<extra; j++) fread(&c,1,1,fp);
     }

  fclose(fp);

  mr->nr = nr;  mr->nc = nc;
  mg->nr = nr;  mg->nc = nc;
  mb->nr = nr;  mb->nc = nc;

  Result(doomatrix,mr); /*h#=(matrix:m)*/
}

 
/*h#f*/ void omtrxwritecolorbmp()
/*h# This command is waiting for further documentation.
  h# This code is incomplete - changing from reading to writing.*/
{ struct {
     unsigned short int type;                 /* Magic identifier            */
     unsigned       int size;                 /* File size in bytes          */
     unsigned short int reserved1;
     unsigned short int reserved2;
     unsigned       int offset;               /* Offset to image data, bytes */
  } header;
 
  struct {
     unsigned       int size;                    /* Header size in bytes      */
                    int width,height;            /* Width and height of image */
     unsigned short int planes;                  /* Number of colour planes   */
     unsigned short int bits;                    /* Bits per pixel            */
     unsigned       int compression;             /* Compression type          */
     unsigned       int imagesize;               /* Image size in bytes       */
                    int xresolution,yresolution; /* Pixels per meter          */
     unsigned       int ncolours;                /* Number of colours         */
     unsigned       int importantcolours;        /* Important colours         */
  } infoheader;
  struct {
     unsigned char r,g,b,a;
  } colourindex[256];
 
  DoubleP            datar,datag,datab; 
  OMatrixP           mr,mg,mb;
  Long               i,j,nr,nc;
  FILE              *fp;
  int                ifswab,ifpad,extra;
  unsigned char      cr,cg,cb,c,c1,c2;
  unsigned short int si;
  char               S1[KSTR],S2[KSTR];

  if (AssertStack(4,dostr,doomatrix,doomatrix,doomatrix)) StackError("matrix","write");

  get(&mb); pop();
  get(&mg); pop();
  get(&mr); pop();
  get(S2);  pop();
  get(S1);  pop();
 
  if(!(fp=fopen(S2,"wb"))){
     sprintf(S2,"Output bmp file can not be opened for writing."); printm(S2);
     dostop();
     return;
  }

  ifswab=0;
  if(strcmp(S1,"little-endian")==0) ifswab=1;

  if((mr->nr != mg->nr)||(mg->nr != mb->nr)){
     sprintf(S,"Row dimension of input matrices not equal in writecolorbmp."); printm(S2);
     dostop();
     return;
  }
  if((mr->nc != mg->nc)||(mg->nc != mb->nc)){
     sprintf(S2,"Column dimension of input matrices not equal in writecolorbmp."); printm(S2);
     dostop();
     return;
  }

  nr = mr->nr;
  nc = mr->nc;
  extra = (4-((3*nc)%4))%4;

  /* NOT DONE -- Get the right values below */

  header.type                 =   19778;
  header.size                 =  720027;
  header.reserved1            =       0;
  header.reserved2            =       0;
  header.offset               =      54;
  infoheader.size             =      40;
  infoheader.width            =      nc;
  infoheader.height           =      nr;
  infoheader.planes           =       1;
  infoheader.bits             =      24;
  infoheader.compression      =       0;
  infoheader.imagesize        = nr*nc*3;
  infoheader.xresolution      =    2834;
  infoheader.yresolution      =    2834;
  infoheader.ncolours         =       0;
  infoheader.importantcolours =       0;

  si = header.type;                 if(ifswab) swab2(&si); fwrite(&si,2,1,fp);
   i = header.size;                 if(ifswab) swab4(&i ); fwrite(&i ,4,1,fp);
  si = header.reserved1;            if(ifswab) swab2(&si); fwrite(&si,2,1,fp);
  si = header.reserved2;            if(ifswab) swab2(&si); fwrite(&si,2,1,fp);
   i = header.offset;               if(ifswab) swab4(&i ); fwrite(&i ,4,1,fp);
   i = infoheader.size;             if(ifswab) swab4(&i ); fwrite(&i ,4,1,fp);
   i = infoheader.width;            if(ifswab) swab4(&i ); fwrite(&i ,4,1,fp);
   i = infoheader.height;           if(ifswab) swab4(&i ); fwrite(&i ,4,1,fp);
  si = infoheader.planes;           if(ifswab) swab2(&si); fwrite(&si,2,1,fp);
  si = infoheader.bits;             if(ifswab) swab2(&si); fwrite(&si,2,1,fp);
   i = infoheader.compression;      if(ifswab) swab4(&i ); fwrite(&i ,4,1,fp);
   i = infoheader.imagesize;        if(ifswab) swab4(&i ); fwrite(&i ,4,1,fp);
   i = infoheader.xresolution;      if(ifswab) swab4(&i ); fwrite(&i ,4,1,fp);
   i = infoheader.yresolution;      if(ifswab) swab4(&i ); fwrite(&i ,4,1,fp);
   i = infoheader.ncolours;         if(ifswab) swab4(&i ); fwrite(&i ,4,1,fp);
   i = infoheader.importantcolours; if(ifswab) swab4(&i ); fwrite(&i ,4,1,fp);

  datar = mr->data;
  datag = mg->data;
  datab = mb->data;

  for(i=0; i<nr; i++){
     for(j=0; j<nc; j++){
        cr = (double)(*omptr(datar,i,j,nr));
        cg = (double)(*omptr(datag,i,j,nr));
        cb = (double)(*omptr(datab,i,j,nr));

        fwrite(&cb,1,1,fp);
        fwrite(&cg,1,1,fp);
        fwrite(&cr,1,1,fp);
     }
     c = 0; for(j=0; j<extra; j++) fwrite(&c,1,1,fp);
  }
  fclose(fp);

  Result(doomatrix,mr); /*h#=(matrix:m)*/
}
 
/*h#f*/ void omtrxread()
/*h# This command is waiting for further documentation.*/
{ OMatrixP m;
  Long nr,nc,mp;
  char tag[KSTR],fname[KSTR];
  DoubleP data;
  int sl,sf;

  sl = sizeof(nr);
  sf = sizeof(*data);

  if (AssertStack(2,dostr,doomatrix)) StackError("matrix","read");

  get(&m);    pop(); /*h#i(matrix:m)*/
  get(fname); pop(); /*h#i(string:fname)*/

  data = m->data;
  mp   = m->mp;

  if(!(filp=fopen(fname,"rb"))){
     sprintf(S,"Input file not found in funcMreadbmp."); printm(S);
     dostop();
     return;
  }

  fread(&nr,sl,1,filp);
  fread(&nc,sl,1,filp);
  fread(tag,1,KSTR,filp);

  if (nc>0) {
     if ((nr*nc)>mp){
        if (nc>mp){
           nr = 1;
           nc = mp;
        }
        else{
           nr = mp/nc;
        }
     }
     fread(data,sf,nr*nc,filp);
     fclose(filp); filp=NULL;
  }
  else{ 
     nr=0;
  }

  m->nr = nr;
  m->nc = nc;
  strcpy(m->tag,tag);

  Result(doomatrix,m); /*h#=(matrix:m)*/
}

/* void tqli(d,e,n,z)
double  *d;
double  *d;
Long     n;
double **z;
{ Long   m,l,iter,i,k;
  double s,r,p,g,f,dd,c,b;

  for(i=2; i<=n; i++) e[i-1] = e[i];
  e[n] = 0.0;
  for(l=1; l<=n; l++){
     iter = 0;
     do{
        for(m=l; m<=(n-1); m++){
           dd = fabs(d[m])+fabs(d[m+1]);
           if((fabs(e[m])+dd) == dd) break;
        }
        if(m!=l){
           if(iter++ == 30){
              printf("Too many iterations in tqli\n");
              dostop();
              return;
           }
           g = (d[l+1]-d[l])/(2.*e[l]);
           r = sqrt((g*g)+1.);
           g = d[m]-d[l]+(e[l]/(g+SIGN(r,g)));
           s = c = 1.0;
           p = 0.0;
           for(i=(m-1); i>=l; i--){
              f = s*e[i];
              b = c*e[i];
              e[i+1] = r = sqrt((f*f)+(g*g));
              if(r==0.0){
                 d[i+1] -= p;
                 e[m] = 0.0;
                 break;
              }
              s = f/r;
              c = g/r;
              g = d[i+1]-p;
              r = (d[i]-g)*s + 2.*c*b;
              d[i+] = g+(p=s*r);
              g = c*r-b;
              for(k=1; k<=n; k++){
                 f = z[k][i+1];
                 z[k][i+1] = s*z[k][i]+c*f;
                 z[k][i] = c*z[k][i] - s*f;
              }
           }
           if((r==0.0)&&(i>=l)) continue;
           d[l] -= p;
           e[l]  = g;
           e[m]  = 0.0;
        }
     } while(m != l);
  }
}
*/

/*###*/ void tred2(a,n,d,e)
DoubleP *a;
double   d[],e[];
Long n;
{ Long   i,j,k,l;
  double scale,hh,h,g,f;

  for(i=n; i>=2; i--){
     l=i-1;
     h = scale = 0.0;
     if(l>1){
        for(k=1; k<=l; k++) scale += fabs(a[i][k]);
        if(scale==0.0) e[i] = a[i][l];
        else{
           for(k=1; k<=l; k++){
              a[i][k] /= scale;
              h += a[i][k]*a[i][k];
           }
           f        = a[i][l];
           g        = f>0 ? -sqrt(h) : sqrt(h);
           e[i]     = scale*g;
           h       -= f*g;
           a[i][l]  = f-g;
           f        = 0.0;
           for(j=1; j<=l; j++){
              a[j][i] = a[i][j]/h;
              g = 0.0;
              for(k=1;   k<=j; k++) g += a[j][k]*a[i][k];
              for(k=j+1; k<=l; k++) g += a[k][j]*a[i][k];
              e[j] = g/h;
              f += e[j]*a[i][j];
           }
           hh = f/(h+h);
           for(j=1; j<=l; j++){
              f = a[i][j];
              e[j] = g = e[j]-hh*f;
              for(k=1; k<=j; k++) a[j][k] -= f*e[k]+g*a[i][k];
           }
        }
     }
     else e[i] = a[i][l];
     d[i] = h;
  }
  d[1] = 0.0;
  e[1] = 0.0;
  for(i=1; i<=n; i++){
     l = i-1;
     if(d[i]){
        for(j=1; j<=l; j++){
           g = 0.0;
           for(k=1; k<=l; k++) g += a[i][k]*a[k][j];
           for(k=1; k<=l; k++) a[k][j] -= g*a[k][i];
        }
     }
     d[i] = a[i][i];
     a[i][i] = 1.0;
     for(j=1; j<=l; j++) a[j][i] = a[i][j] = 0.0;
  }
}

/*h#f*/ void omtrxtred2()
/*h# This command is waiting for further documentation.*/
{ OMatrixP a,d,e;
  DoubleP *am,dm,em;
  Long   i,n;

  get(&a); pop(); /*h#i(matrix:a)*/
  get(&e); pop(); /*h#i(matrix:e)*/
  get(&d); pop(); /*h#i(matrix:d)*/

  am = (DoubleP *) malloc((unsigned)((a->nr+1)*sizeof(DoubleP)));
  dm = d->data - 1;
  em = e->data - 1;
  n  = a->nr;

  for (i=1; i<=n; i++) am[i] = (DoubleP)(((a->data)-1)+(n*(i-1)));

  tred2(am,n,dm,em);
  free(am);

  d->nr = 1; d->nc = n;
  e->nr = 1; e->nc = n;

  push(doomatrix,d);
  push(doomatrix,e);
  Resultp(doomatrix,a); /*h#o(matrix:a)*/
}

void tqli(d,e,n,z)
DoubleP *z;
double d[],e[];
Long   n;
{ Long m,l,iter,i,k;
  double s,r,p,g,f,dd,c,b;

  for(i=2; i<=n; i++) e[i-1] = e[i];
  e[n] = 0.0;
  for(l=1; l<=n; l++){
     iter=0;
     do{
        for(m=l; m<=n-1; m++){
           dd = fabs(d[m])+fabs(d[m+1]);
           if(fabs(e[m])+dd == dd) break;
        }
        if(m!=l){
           if(iter++ == 30){
              printm("Too many iterations in TQLI");
              dostop(); return;
           }
           g = (d[l+1]-d[l])/(2.0*e[l]);
           r = sqrt((g*g)+1.0);
           g = d[m]-d[l]+e[l]/(g+SIGN(r,g));
           s = c = 1.0;
           p = 0.0;
           for(i=m-1; i>=l; i--){
              f = s*e[i];
              b = c*e[i];
              if(fabs(f) >= fabs(g)){
                 c = g/f;
                 r = sqrt((c*c)+1.0);
                 e[i+1] = f*r;
                 c *= (s=1.0/r);
              }
              else{
                 s = f/g;
                 r = sqrt((s*s)+1.0);
                 e[i+1] = g*r;
                 s *= (c=1.0/r);
              }
              g = d[i+1]-p;
              r = (d[i]-g)*s+2.0*c*b;
              p = s*r;
              d[i+1] = g+p;
              g = c*r-b;
              for(k=1; k<=n; k++){
                 f = z[k][i+1];
                 z[k][i+1] = s*z[k][i]+c*f;
                 z[k][i]   = c*z[k][i]-s*f;
              }
           }
           d[l] = d[l]-p;
           e[l] = g;
           e[m] = 0.0;
        }
     }while(m!=l);
  }
}

/*###*/ void eigsrt(d,v,n)
DoubleP d,*v;
Long    n;
{ Long  i,j,k;
  double p;

  for(i=1; i<n; i++){
     p = d[k=i];
     for(j=i+1; j<=n; j++){
        if(d[j]>=p) p = d[k=j];
     }
     if(k != i){
        d[k] = d[i];
        d[i] = p;
        for(j=1; j<=n; j++){
           p = v[j][i];
           v[j][i] = v[j][k];
           v[j][k] = p;
        }
     }
  }
}

double sqvar(x,n)
double *x;
Long    n;
{ Long   i;
  double xbar,xvar,r,s;

  r = x[0];
  xbar = r*r;
  for(i=1; i<n; i++){
     r = x[i];
     xbar += r*r;
  }
  xbar /= n;

  r = x[0];
  s = r*r - xbar;
  xvar = s*s;
  for(i=1; i<n; i++){
     r = x[i];
     s = r*r - xbar;
     xvar += s*s;
  }
  xvar /= n-1;
  return(xvar);
}

/*h#f*/ void omtrxvarimax()
/*h# Varimax rotation of a principal components solution.*/
{ OMatrixP A;
  Long    i,j,l,n,k,iter;
  double  varold,varnew;
  double *dat;
  double  eps,ccns;
  double  aa,bb,cc,dd;
  double  avecj,avecl,avecjj,avecll,avecjl;
  double  ctn4t;
  double  sin4t,sin2t,sint,sinp;
  double  cos4t,cos2t,cost,cosp;
  double  tan4t;
  double  tval,bval;
  double  uvec,tvec;
  double  r,sum;
  double *sums;

  get(&A); pop();

  n   = A->nr;
  k   = A->nc;
  dat = A->data;

  if(k==1){
     Result(doomatrix,A);
  }

/*--------------------------------
 *- Normalize the loadings matrix.
 *--------------------------------*/

  sums = (double*)malloc(n*sizeof(double));

  for(i=0; i<n; i++){
     r = *omptr(dat,i,0,n); sum = r*r;
     for(j=0; j<k; j++){ r = *omptr(dat,i,j,n); sum += r*r; }
     sums[i] = sum = sqrt(sum);
     for(j=0; j<k; j++){ *omptr(dat,i,j,n) /= sum; }
  }

  varold = 0;
  varnew = sqvar(dat,n*k);

  ccns = sqrt(.5);

  iter = 0;
  while((fabs(varnew-varold)>1.e-7)&&(iter<=50)){
     iter++;
     for(j=0; j<k-1; j++){
        for(l=j+1; l<k; l++){
           aa = bb = cc = dd = 0.0;
           for(i=0; i<n; i++){
              avecj  = *omptr(dat,i,j,n);
              avecl  = *omptr(dat,i,l,n);
              avecjj = avecj*avecj;
              avecll = avecl*avecl;
              avecjl = avecj*avecl;
              uvec   = avecjj-avecll;
              tvec   = 2*avecjl;
              aa    += uvec;
              bb    += tvec;
              cc    += uvec*uvec - tvec*tvec;
              dd    += 2*uvec*tvec;
           }
           tval = dd - 2*aa*bb/n;
           bval = cc - (aa*aa - bb*bb)/n;
           if(tval == bval){
              sin4t = ccns;
              cos4t = ccns;
           }
           else if(tval<bval){
              tan4t = fabs(tval/bval);
              if(tan4t >= epsilon){
                 cos4t = 1/sqrt(1+tan4t*tan4t);
                 sin4t = tan4t*cos4t;
              }
              else{
                 if(bval<0){
                    sin4t = ccns;
                    cos4t = ccns;
                 }
                 else{
                    sin4t = 0;
                    cos4t = 1;
                 }
              }
           }
           else if(tval>bval){
              ctn4t = fabs(tval/bval);
              if(ctn4t >= epsilon){
                 sin4t = 1/sqrt(1+ctn4t*ctn4t);
                 cos4t = ctn4t*sin4t;
              }
              else{
                 sin4t = 1;
                 cos4t = 0;
              }
           }
           cos2t = sqrt((1+cos4t)/2);
           sin2t = sin4t/(2*cos2t);
           cost  = sqrt((1+cos2t)/2);
           sint  = sin2t/(2*cost);
           if(bval>0){
              cosp = cost;
              sinp = sint;
           }
           else{
              cosp = ccns*(cost+sint);
              sinp = ccns*fabs(cost-sint);
           }
           if(tval<=0){
              sinp = -sinp;
           }

           for(i=0; i<n; i++){
              avecj  = *omptr(dat,i,j,n);
              avecl  = *omptr(dat,i,l,n);
              *omptr(dat,i,j,n) =  avecj*cosp + avecl*sinp;
              *omptr(dat,i,l,n) = -avecj*sinp + avecl*cosp;
           }
        }
     }
     varold = varnew;
     varnew = sqvar(dat,n*k);
  }

  for(i=0; i<n; i++){
     for(j=0; j<k; j++) *omptr(dat,i,j,n) *= sums[i];
  }
  free(sums);
  Result(doomatrix,A); /*h#=(matrix:A)*/

printf("varimax: # iterations = %ld\n",iter);

}

/*h#f*/ void omtrxtqli()
/*h# This command is waiting for further documentation.*/
{ OMatrixP d,e,z;
  DoubleP dm,em,*zm,*am;
  Long   i,n,nr,nc;


  get(&z); 
  n  = z->nr;
  nr = z->nr;
  nc = z->nc;
  am = (DoubleP*)create_mat(n,n);
  copy_mat(z,am);

  omtrxtred2();

  get(&z); pop();  /*h#i(matrix:z)*/
  get(&e); pop();  /*h#i(matrix:e)Receives the eigenvectors*/
  get(&d); pop();  /*h#i(matrix:d)Receives the eigenvalues*/

  zm = (DoubleP *) malloc((unsigned)((n+1)*sizeof(DoubleP)));
  dm = d->data - 1;
  em = e->data - 1;

  for (i=1; i<=n; i++) zm[i] = (DoubleP)(((z->data)-1)+(n*(i-1)));

  tqli(dm,em,n,zm);

  d->nr = 1; d->nc = n;

  eigsrt(dm,zm,n);

/*
  push(doomatrix,z);
  omtrxtranspose(); 
  pop();
*/

  get_mat(e,zm,n,n);
  get_mat(z,am,nr,nc);
/*
  push(doomatrix,d);
*/
  Result(doomatrix,d); /*h#=(matrix:d)*/
  free(zm);
  free_mat(am,n);
}

void Fgets(char *S,Long n,FILE *f)
{ char *sp;
  Long i;

  i  = 0;
  sp = S;
  while((i<n)&&((*sp = getc(f))!=0)){
     sp++;
     i++;
  }
}

void floatread(double *dp,Long n,FILE *fp)
{ Long  i;
  float r;

  if(ifswab){
     for(i=0; i<n; i++){
        fread(&r,sizeof(float),1,fp);
        swab4(&r);
        *dp++ = (double)r;
     }
  }else{
     for(i=0; i<n; i++){
        fread(&r,sizeof(float),1,fp);
        *dp++ = (double)r;
     }
  }
}

void floatwrite(double *dp,Long n,FILE *fp)
{ Long  i;
  float r;
  for(i=0; i<n; i++){
     r = (float)(*dp++);
     fwrite(&r,sizeof(float),1,fp);
  }
}

/*h#f*/ void omtrxeread()
/*h# Read a matrix from an 'e' matrix file.
  h#
  h# Example:  "x.dat" "OMatrix Name" m eread */
{ OMatrixP  m;
  SignalP  x;
  VectorP  v;
  double  *dp,*dpx,*dpy;
  Long     i,nr,nc,n,zero,ksize,mp;
  int      wsize;
  char     mname[KSTR];
  double   xo,dx;
  FILE    *fp;
  char     Fname[KSTR+1],Mname[KSTR+1],Magic[KSTR+1];
  Long     position,position1,position2;
  int      found;
  int      ifmatrix,ifsignal,ifvector;

  if (AssertItem(0,3,dovector,dosignal,doomatrix)) StackError("matrix","eread");
  if (AssertItem(1,1,dostr))                      StackError("matrix","eread");
  if (AssertItem(2,1,dostr))                      StackError("matrix","eread");

  ifmatrix = test(0,doomatrix);
  ifsignal = test(0,dosignal);
  ifvector = test(0,dovector);
  if (ifmatrix) {
     get(&m);    pop(); /*h#i(matrix:m)*/
     dp    = m->data;
     mp    = m->mp;
  }
  else if(ifsignal){
     get(&x);    pop(); /*h#i(signal:x)*/
     dp    = x->data;
     mp    = x->mp;
  }
  else{
     get(&v);    pop(); /*h#i(vector:v)*/
     dpx   = v->x;
     dpy   = v->y;
     mp    = 2*(v->mp);
  }

  get(Mname); pop(); /*h#i(string:Mname)*/
  get(Fname); pop(); /*h#i(string:Fname)*/

  zero = 0;
  xo   = 0.0;
  dx   = 1.0;

  if((fp=fopen(Fname,"rb"))==NULL){
     sprintf(S,"Unable to open file (%s).",Fname); printm(S);
     dostop();
     return;
  }

  fseek(fp,0,0);
  Fgets(Magic,KSTR,fp);
  if(strcmp(Magic,"ESC")){
     sprintf(S,"This matrix file is not an escape matrix file."); printm(S);
     dostop();
     return;
  }

  Fread(&position,sizeof(Long),1,fp);
  found = 0;
  while(position && !found){
     Fgets(S,KSTR,fp);
     Fread(&ksize,sizeof(Long),1,fp);
     Fread(&wsize,sizeof(int ),1,fp);
     Fread(&nr   ,sizeof(Long),1,fp);
     Fread(&nc   ,sizeof(Long),1,fp);
     found = (!strcmp(Mname,S))&&(nr>0)&&(nc>0);
     if(!found){
        fseek(fp,position,0);
        position1 = position;
        Fread(&position,sizeof(Long),1,fp);
     }
  }

  if(!found){
     sprintf(S,"OMatrix not found."); printm(S);
     dostop();
     return;
  }

  Fread(&xo,sizeof(double),1,fp);
  Fread(&dx,sizeof(double),1,fp);

  n = nr*nc;
  if(n > mp){
     sprintf(S,"OMatrix too small in eread."); printm(S);
     dostop();
     return;
  }

  if (ifmatrix) {
     m->nr = nr;
     m->nc = nc;
     if(wsize==sizeof(double)) Fread(dp,sizeof(double),n,fp);
     else                      floatread(dp,n,fp);
     Result(doomatrix,m);           /* h#=(matrix:m)*/
  }
  else if(ifsignal){
     x->np = n;
     x->t1 = xo;
     x->dt = dx;
     if(wsize==sizeof(double)) Fread(dp,sizeof(double),n,fp);
     else                      floatread(dp,n,fp);
     Result(dosignal,x);           /* h#=(signal:x)*/
  }
  else{
     v->np = nr;
     if(nc==1){
        for(i=0; i<nr; i++) *dpx++ = xo + i*dx;
        if(wsize==sizeof(double)) Fread(dpy,sizeof(double),nr,fp);
        else                      floatread(dpy,nr,fp);
     }
     else{
        if(wsize==sizeof(double)){ Fread(dpx,sizeof(double),nr,fp);
                                   Fread(dpy,sizeof(double),nr,fp); }
        else                     { floatread(dpx,nr,fp);
                                   floatread(dpy,nr,fp); }
     }
     Result(dovector,v);           /* h#=(vector:v)*/
  }
  fclose(fp);

}

/*h#f*/ void omtrxereadi()
/*h# Read a matrix from an 'e' matrix file.
  h#
  h# Example:  "x.dat" imatrix m eread */
{ OMatrixP  m;
  SignalP  x;
  VectorP  v;
  double  *dp,*dpx,*dpy;
  Long     i,nr,nc,n,zero,ksize,mp,imatrix;
  int      wsize;
  char     mname[KSTR];
  double   xo,dx;
  FILE    *fp;
  char     Fname[KSTR+1],Mname[KSTR+1],Magic[KSTR+1];
  Long     position,position1,position2;
  int      found;
  int      ifmatrix,ifsignal,ifvector;

  if (AssertItem(0,3,dovector,dosignal,doomatrix)) StackError("matrix","eread");
  if (AssertItem(1,1,doint))                      StackError("matrix","eread");
  if (AssertItem(2,1,dostr))                      StackError("matrix","eread");

  ifmatrix = test(0,doomatrix);
  ifsignal = test(0,dosignal);
  ifvector = test(0,dovector);
  if (ifmatrix) {
     get(&m);    pop(); /*h#i(matrix:m)*/
     dp    = m->data;
     mp    = m->mp;
  }
  else if(ifsignal){
     get(&x);    pop(); /*h#i(signal:x)*/
     dp    = x->data;
     mp    = x->mp;
  }
  else{
     get(&v);    pop(); /*h#i(vector:v)*/
     dpx   = v->x;
     dpy   = v->y;
     mp    = 2*(v->mp);
  }

  get(&imatrix); pop(); /*h#i(int:imatrix)*/
  get(Fname);    pop(); /*h#i(string:Fname)*/
  
  zero = 0;
  xo   = 0.0;
  dx   = 1.0;

  if((fp=fopen(Fname,"rb"))==NULL){
     sprintf(S,"Unable to open file (%s).",Fname); printm(S);
     dostop();
     return;
  }

  fseek(fp,0,0);
  Fgets(Magic,KSTR,fp);
  if(strcmp(Magic,"ESC")){
     sprintf(S,"This matrix file is not an escape matrix file."); printm(S);
     dostop();
     return;
  }

  fread(&position,sizeof(Long),1,fp);
  for(i=0; i<imatrix; i++){
     fseek(fp,position,0);
     fread(&position,sizeof(Long),1,fp);
     if(!position){
       sprintf(S,"OMatrix #%ld not found!",imatrix); printm(S);
       dostop();
       return;
     }
  }
    
  Fgets(Mname,KSTR,fp);
  fread(&ksize,sizeof(Long),1,fp);
  fread(&wsize,sizeof(int ),1,fp);
  fread(&nr   ,sizeof(Long),1,fp);
  fread(&nc   ,sizeof(Long),1,fp);
  push(dostr,Mname);

  fread(&xo,sizeof(double),1,fp);
  fread(&dx,sizeof(double),1,fp);

  n = nr*nc;
  if(n > mp){
     sprintf(S,"OMatrix too small in eread."); printm(S);
     dostop();
     return;
  }

  if (ifmatrix) {
     m->nr = nr;
     m->nc = nc;
     if(wsize==sizeof(double)) fread(dp,sizeof(double),n,fp);
     else                      floatread(dp,n,fp);
     Result(doomatrix,m);           /* h#=(matrix:m)*/
  }
  else if(ifsignal){
     x->np = n;
     x->t1 = xo;
     x->dt = dx;
     if(wsize==sizeof(double)) fread(dp,sizeof(double),n,fp);
     else                      floatread(dp,n,fp);
     Result(dosignal,x);           /* h#=(signal:x)*/
  }
  else{
     v->np = nr;
     if(nc==1){
        for(i=0; i<nr; i++) *dpx++ = xo + i*dx;
        if(wsize==sizeof(double)) fread(dpy,sizeof(double),nr,fp);
        else                      floatread(dpy,nr,fp);
     }
     else{
        if(wsize==sizeof(double)){ fread(dpx,sizeof(double),nr,fp);
                                   fread(dpy,sizeof(double),nr,fp); }
        else                     { floatread(dpx,nr,fp);
                                   floatread(dpy,nr,fp); }
     }
     Result(dovector,v);           /* h#=(vector:v)*/
  }
  fclose(fp);

}

/*h#f*/ void omtrxewrited()
/*h# Write a matrix to an 'e' matrix file as doubles.
  h#
  h# Example:  "x.dat" ewrited */
{ OMatrixP  m;
  SignalP  x;
  VectorP  v;
  DoubleP  dp,dpx,dpy;
  Long     i,nr,nc,n,zero,ksize;
  int      wsize,ws;
  Long     nr1,nc1;
  char     mname[KSTR+1];
  double   xo,dx;
  FILE    *fp;
  char     Fname[KSTR+1],Mname[KSTR+1],Magic[KSTR+1];
  Long     position,position1,position2;
  int      ifnew;
  int      found;
  int      ifmatrix,ifsignal,ifvector;

  if (AssertItem(0,3,dosignal,dovector,doomatrix)) StackError("matrix","ewrited");
  if (AssertItem(1,1,dostr))                      StackError("matrix","ewrited");
  if (AssertItem(2,1,dostr))                      StackError("matrix","ewrited");

  ifmatrix = test(0,doomatrix);
  ifsignal = test(0,dosignal);
  ifvector = test(0,dovector);

  if (ifmatrix) {
     get(&m);    pop(); /*h#i(matrix:m)*/
     dp    = m->data;
     xo    = 0.0;
     dx    = 1.0;
     nr    = m->nr;
     nc    = m->nc;
     n     = nr*nc;
  }
  else if(ifsignal){
     get(&x);    pop(); /*h#i(signal:x)*/
     dp    = x->data;
     xo    = x->t1;
     dx    = x->dt;
     nr    = x->np;
     nc    = 1;
     n     = nr;
  }
  else{
     get(&v);    pop(); /*h#i(vector:v)*/
     dpx   = v->x;
     dpy   = v->y;
     xo    = 0.0;
     dx    = 1.0;
     nr    = v->np;
     nc    = 2;
     n     = nr*nc;
  }
  wsize = sizeof(double);
  zero  = 0;

  get(Mname); pop(); /*h#i(string:Mname)*/
  get(Fname); pop(); /*h#i(string:Fname)*/

  fp    = fopen(Fname,"rb+");
  ifnew = (fp==NULL);

  if(ifnew){
    fp = fopen(Fname,"wb");
    fwrite("ESC",1,4,fp);
    ksize     = nr*nc;
    position1 = ftell(fp);
    fwrite(&zero,sizeof(Long)  ,1              ,fp);
    fwrite( Mname    ,1             ,strlen(Mname)+1,fp);
    fwrite(&ksize    ,sizeof(Long)  ,1              ,fp);
    fwrite(&wsize    ,sizeof(int )  ,1              ,fp);
    fwrite(&nr       ,sizeof(Long)  ,1              ,fp);
    fwrite(&nc       ,sizeof(Long)  ,1              ,fp);
    fwrite(&xo       ,sizeof(double),1              ,fp);
    fwrite(&dx       ,sizeof(double),1              ,fp);
    if(ifvector){
       fwrite(dpx       ,sizeof(double),nr          ,fp);
       fwrite(dpy       ,sizeof(double),nr          ,fp);
    }
    else{
       fwrite( dp       ,sizeof(double),n              ,fp);
    }
    position2 = ftell(fp);
    fwrite(&zero     ,sizeof(Long)  ,1,fp);
    fflush(fp);
    fseek(fp,position1,0);
    fwrite(&position2,sizeof(Long),1,fp);
  }
  else{
    fseek(fp,0,0);
    Fgets(Magic,KSTR,fp);
    if(strcmp(Magic,"ESC")){
       sprintf(S,"This output file is not an escape matrix file."); printm(S);
       dostop();
       return;
    }

    fread(&position,sizeof(Long),1,fp);
    found = 0;
    while(position && !found){
       Fgets(S,KSTR,fp);
       fread(&ksize,sizeof(Long),1,fp);
       position2 = ftell(fp);
       fread(&ws,sizeof(int),1,fp);
       fread(&nr1,sizeof(Long),1,fp);
       fread(&nc1,sizeof(Long),1,fp);
       found = (!strcmp(Mname,S))&&(nr1>0)&&(nc1>0);
       if(!found){
          fflush(fp);
          fseek(fp,position,0);
          position1 = position;
          fread(&position,sizeof(Long),1,fp);
       }
    }

    if(found){
       n = nr*nc;
       if((n*wsize)<=(ksize*ws)){
          fflush(fp);
          fseek(fp,position2,0);
          fwrite(&wsize    ,sizeof(int )  ,1              ,fp);
          fwrite(&nr       ,sizeof(Long)  ,1              ,fp);
          fwrite(&nc       ,sizeof(Long)  ,1              ,fp);
          fwrite(&xo       ,sizeof(double),1              ,fp);
          fwrite(&dx       ,sizeof(double),1              ,fp);
          if(ifvector){
             fwrite(dpx       ,sizeof(double),nr          ,fp);
             fwrite(dpy       ,sizeof(double),nr          ,fp);
          }
          else{
             fwrite( dp       ,sizeof(double),n              ,fp);
          }
       }
       else{
          fseek(fp,position2,0);
          nr1 = nc1 = 0;
          fwrite(&wsize,sizeof(int ),1,fp);
          fwrite(&nr1  ,sizeof(Long),1,fp);
          fwrite(&nc1  ,sizeof(Long),1,fp);

          fflush(fp);
          fseek(fp,-sizeof(Long),2);
          position1 = ftell(fp);
          ksize     = nr*nc;
          fwrite(&position1,sizeof(Long)  ,1              ,fp);
          fwrite( Mname    ,1             ,strlen(Mname)+1,fp);
          fwrite(&ksize    ,sizeof(Long)  ,1              ,fp);
          fwrite(&wsize    ,sizeof(int )  ,1              ,fp);
          fwrite(&nr       ,sizeof(Long)  ,1              ,fp);
          fwrite(&nc       ,sizeof(Long)  ,1              ,fp);
          fwrite(&xo       ,sizeof(double),1              ,fp);
          fwrite(&dx       ,sizeof(double),1              ,fp);
          if(ifvector){
             fwrite(dpx       ,sizeof(double),nr          ,fp);
             fwrite(dpy       ,sizeof(double),nr          ,fp);
          }
          else{
             fwrite( dp       ,sizeof(double),n              ,fp);
          }
          position2 = ftell(fp);
          fwrite(&zero     ,sizeof(Long)  ,1,fp);
          fflush(fp);
          fseek(fp,position1,0);
          fwrite(&position2,sizeof(Long),1,fp);
       }
    }
    else{
       ksize = nr*nc;
       fseek(fp,-sizeof(Long),2);
       position1 = ftell(fp);
       fwrite(&zero     ,sizeof(Long)  ,1              ,fp);
       fwrite( Mname    ,1             ,strlen(Mname)+1,fp);
       fwrite(&ksize    ,sizeof(Long)  ,1              ,fp);
       fwrite(&wsize    ,sizeof(int )  ,1              ,fp);
       fwrite(&nr       ,sizeof(Long)  ,1              ,fp);
       fwrite(&nc       ,sizeof(Long)  ,1              ,fp);
       fwrite(&xo       ,sizeof(double),1              ,fp);
       fwrite(&dx       ,sizeof(double),1              ,fp);
       if(ifvector){
          fwrite(dpx       ,sizeof(double),nr          ,fp);
          fwrite(dpy       ,sizeof(double),nr          ,fp);
       }
       else{
          fwrite( dp       ,sizeof(double),n              ,fp);
       }
       position2 = ftell(fp);
       fwrite(&zero     ,sizeof(Long)  ,1,fp);
       fflush(fp);
       fseek(fp,position1,0);
       fwrite(&position2,sizeof(Long),1,fp);
    }
  }
  fclose(fp);

  Result(doomatrix,m); /* h#=(matrix:m)*/
}

/*h#f*/ void omtrxewritef()
/*h# Write a matrix to an 'e' matrix file as floating point.
  h#
  h# Example:  "x.dat" ewritef */
{ OMatrixP  m;
  SignalP  x;
  VectorP  v;
  DoubleP  dp,dpx,dpy;
  Long     i,nr,nc,n,zero,ksize;
  int      wsize,ws;
  Long     nr1,nc1;
  char     mname[KSTR+1];
  double   xo,dx;
  FILE    *fp;
  char     Fname[KSTR+1],Mname[KSTR+1],Magic[KSTR+1];
  Long     position,position1,position2;
  int      ifnew;
  int      found;
  int      ifmatrix,ifsignal,ifvector;

  if (AssertItem(0,3,dosignal,dovector,doomatrix)) StackError("matrix","ewrited");
  if (AssertItem(1,1,dostr))                      StackError("matrix","ewrited");
  if (AssertItem(2,1,dostr))                      StackError("matrix","ewrited");

  ifmatrix = test(0,doomatrix);
  ifsignal = test(0,dosignal);
  ifvector = test(0,dovector);

  if (ifmatrix) {
     get(&m);    pop(); /*h#i(matrix:m)*/
     dp    = m->data;
     xo    = 0.0;
     dx    = 1.0;
     nr    = m->nr;
     nc    = m->nc;
     n     = nr*nc;
  }
  else if(ifsignal){
     get(&x);    pop(); /*h#i(signal:x)*/
     dp    = x->data;
     xo    = x->t1;
     dx    = x->dt;
     nr    = x->np;
     nc    = 1;
     n     = nr;
  }
  else{
     get(&v);    pop(); /*h#i(vector:v)*/
     dpx   = v->x;
     dpy   = v->y;
     xo    = 0.0;
     dx    = 1.0;
     nr    = v->np;
     nc    = 2;
     n     = nr*nc;
  }
  wsize = sizeof(float);
  zero  = 0;

  get(Mname); pop(); /*h#i(string:Mname)*/
  get(Fname); pop(); /*h#i(string:Fname)*/

  fp    = fopen(Fname,"rb+");
  ifnew = (fp==NULL);

  if(ifnew){
    fp = fopen(Fname,"wb");
    fwrite("ESC",1,4,fp);
    ksize     = nr*nc;
    position1 = ftell(fp);
    fwrite(&zero,sizeof(Long)  ,1              ,fp);
    fwrite( Mname    ,1             ,strlen(Mname)+1,fp);
    fwrite(&ksize    ,sizeof(Long)  ,1              ,fp);
    fwrite(&wsize    ,sizeof(int )  ,1              ,fp);
    fwrite(&nr       ,sizeof(Long)  ,1              ,fp);
    fwrite(&nc       ,sizeof(Long)  ,1              ,fp);
    fwrite(&xo       ,sizeof(double),1              ,fp);
    fwrite(&dx       ,sizeof(double),1              ,fp);
    if(ifvector){
       floatwrite(dpx               ,nr             ,fp);
       floatwrite(dpy               ,nr             ,fp);
    }
    else{
       floatwrite(dp                ,n              ,fp);
    }
    position2 = ftell(fp);
    fwrite(&zero     ,sizeof(Long)  ,1,fp);
    fflush(fp);
    fseek(fp,position1,0);
    fwrite(&position2,sizeof(Long),1,fp);
  }
  else{
    fseek(fp,0,0);
    Fgets(Magic,KSTR,fp);
    if(strcmp(Magic,"ESC")){
       sprintf(S,"This output file is not an escape matrix file."); printm(S);
       dostop();
       return;
    }

    fread(&position,sizeof(Long),1,fp);
    found = 0;
    while(position && !found){
       Fgets(S,KSTR,fp);
       fread(&ksize,sizeof(Long),1,fp);
       position2 = ftell(fp);
       fread(&ws,sizeof(int),1,fp);
       fread(&nr1,sizeof(Long),1,fp);
       fread(&nc1,sizeof(Long),1,fp);
       found = (!strcmp(Mname,S))&&(nr1>0)&&(nc1>0);
       if(!found){
          fflush(fp);
          fseek(fp,position,0);
          position1 = position;
          fread(&position,sizeof(Long),1,fp);
       }
    }

    if(found){
       n = nr*nc;
       if((n*wsize)<=(ksize*ws)){
          fflush(fp);
          fseek(fp,position2,0);
          fwrite(&wsize    ,sizeof(int )  ,1              ,fp);
          fwrite(&nr       ,sizeof(Long)  ,1              ,fp);
          fwrite(&nc       ,sizeof(Long)  ,1              ,fp);
          fwrite(&xo       ,sizeof(double),1              ,fp);
          fwrite(&dx       ,sizeof(double),1              ,fp);
          if(ifvector){
             floatwrite(dpx               ,nr             ,fp);
             floatwrite(dpy               ,nr             ,fp);
          }
          else{
             floatwrite(dp                ,n              ,fp);
          }
       }
       else{
          fseek(fp,position2,0);
          nr1 = nc1 = 0;
          fwrite(&wsize,sizeof(int ),1,fp);
          fwrite(&nr1  ,sizeof(Long),1,fp);
          fwrite(&nc1  ,sizeof(Long),1,fp);

          fflush(fp);
          fseek(fp,-sizeof(Long),2);
          position1 = ftell(fp);
          ksize     = nr*nc;
          fwrite(&position1,sizeof(Long)  ,1              ,fp);
          fwrite( Mname    ,1             ,strlen(Mname)+1,fp);
          fwrite(&ksize    ,sizeof(Long)  ,1              ,fp);
          fwrite(&wsize    ,sizeof(int )  ,1              ,fp);
          fwrite(&nr       ,sizeof(Long)  ,1              ,fp);
          fwrite(&nc       ,sizeof(Long)  ,1              ,fp);
          fwrite(&xo       ,sizeof(double),1              ,fp);
          fwrite(&dx       ,sizeof(double),1              ,fp);
          if(ifvector){
             floatwrite(dpx               ,nr             ,fp);
             floatwrite(dpy               ,nr             ,fp);
          }
          else{
             floatwrite(dp                ,n              ,fp);
          }
          position2 = ftell(fp);
          fwrite(&zero     ,sizeof(Long)  ,1,fp);
          fflush(fp);
          fseek(fp,position1,0);
          fwrite(&position2,sizeof(Long),1,fp);
       }
    }
    else{
       ksize = nr*nc;
       fseek(fp,-sizeof(Long),2);
       position1 = ftell(fp);
       fwrite(&zero     ,sizeof(Long)  ,1              ,fp);
       fwrite( Mname    ,1             ,strlen(Mname)+1,fp);
       fwrite(&ksize    ,sizeof(Long)  ,1              ,fp);
       fwrite(&wsize    ,sizeof(int )  ,1              ,fp);
       fwrite(&nr       ,sizeof(Long)  ,1              ,fp);
       fwrite(&nc       ,sizeof(Long)  ,1              ,fp);
       fwrite(&xo       ,sizeof(double),1              ,fp);
       fwrite(&dx       ,sizeof(double),1              ,fp);
       if(ifvector){
          floatwrite(dpx               ,nr             ,fp);
          floatwrite(dpy               ,nr             ,fp);
       }
       else{
          floatwrite(dp                ,n              ,fp);
       }
       position2 = ftell(fp);
       fwrite(&zero     ,sizeof(Long)  ,1,fp);
       fflush(fp);
       fseek(fp,position1,0);
       fwrite(&position2,sizeof(Long),1,fp);
    }
  }
  fclose(fp);

  Result(doomatrix,m); /* h#=(matrix:m)*/
}

/*h#f*/ void omtrxfunction()
/*h# Apply a function to each term of a matrix. The function must be
  h# programmed so that it accepts a single real number as input, and
  h# then returns a single real number as output. The following
  h# example squares each entry of a matrix:
  h#
  h# Example:  { dup * } A function */

{ OMatrixP  m;
  MessageP c;
  ppointer d;
  DoubleP  mp;
  Long     i,np;

  if (AssertStack(2,doxary,doomatrix)) StackError("matrix","function");

  get(&m); pop();             /*h#i(matrix:m)*/
  c = (MessageP)(*spc(sp));   /*h#i(xlist:f)*/
  d = spd(sp); pop();

  mp = m->data;
  np = (m->nr)*(m->nc);

  for(i=0; i<np; i++){
     push(doreal,mp);
     (c->exc)(c,d,NULL);
     get(mp); pop();
     mp++;
  }
  Result(doomatrix,m);           /* h#=(matrix:m)*/
}

/*###*/ void matdcom1(a,z,n)
DoubleP *a,*z;
Long   n;
{ Long i,j,k,im1,ip1;
  double t;


  if(a[1][1] < 0){
     printm("dcom1:  OMatrix has negatives on the diagonal.");
     dostop(); return;
  }
  z[1][1] = sqrt(a[1][1]);
  if(n==1) return;
  for(i=2; i<=n; i++) z[i][1] = a[i][1]/z[1][1];

  for(i=2; i<=n; i++){
     im1 = i-1;
     ip1 = i+1;
     z[i][i] = a[i][i];
     for(k=1; k<=im1; k++){
        t = z[i][k];
        z[i][i] -= t*t;
     }
     if(z[i][i] <= 0){
        printm("dcom1:  OMatrix has negatives on the diagonal.");
        dostop(); return;
     }
     z[i][i] = sqrt(z[i][i]);
     if(i<n){
        for(j=ip1; j<=n; j++){
           z[j][i] = a[j][i];
           for(k=1; k<=im1; k++) z[j][i] -= z[i][k]*z[j][k];
           z[j][i] /= z[i][i];
        }
     }
  }
  for(i=2; i<=n; i++){
     im1 = i-1;
     for(j=1; j<=im1; j++) z[j][i] = 0.0;
  }
}
          
/*h#f*/ void omtrxifdiagonal()
/*h# Check whether or not a matrix is diagonal, i.e. if all of its
  h# nondiagonal entries are equal to zero. Zero is understood to be 1.e-12
  h# times the maximum entry in the matrix.*/

{ OMatrixP m1;
  Long    i,j,nr,nc,np;
  DoubleP m1p;
  double  re,im,mx;
  Long    t;
  double  eps = 1.e-12;

  get(&m1); pop(); /*h#i(matrix:m)*/

  nr = m1->nr;
  nc = m1->nc;

  mx  = 0.0;
  m1p = m1->data;
  for (i=0; i<nr; i++){
     for (j=0; j<nc; j++){
        re = fabs(*omptr(m1p,i,j,nr));
        if(re>mx) mx = re;
     }
  }
  mx *= eps;
  for (i=0; i<nr; i++){
     for (j=0; j<nc; j++){
        if(i!=j){
           re = fabs(*omptr(m1p,i,j,nr));
           if(re>mx){
              t = 0;
              Resultpi(doboolean,&t);
              return;
           }
        }
     }
  }
  t = 1;
  Resultpi(doboolean,&t); /*h#o(boolean:t)True if the matrix is diagonal*/
}

/*h#f*/ void omtrxdeterminant()
/*h# Calculate the determinant of a matrix.*/
{ OMatrixP  a;
  DoubleP *am;
  double  *av,d;
  Long     nra,nca;
  DoubleP  ta;
  Long     i,j,np;

  get(&a); pop(); /*h#i(matrix:a)*/

  nra = a->nr;
  nca = a->nc;

  if (nra!=nca){
     printa("OMatrix is not square.\n");
     dostop(); return;
  }
  if (nra==0){
     printa("This matrix is empty.\n");
     dostop(); return;
  }

  av = (double  *) malloc((nra*nra+1)*sizeof(double));
  am = (DoubleP *) malloc((unsigned)((nra+1)*sizeof(DoubleP)));

  for(i=0; i<(nra*nra); i++) av[i] = (a->data)[i];
  for(i=1; i<=nca;      i++) am[i] = (DoubleP)((av-1)+(nra*(i-1)));
                             indx  = (LongP)malloc((nra+1)*sizeof(Long));

  if (ludcmp(am,nra,indx,&d)){
    d = 0.0;
  }
  else{
     d = 1.0;
     for(i=1; i<=nra; i++) d *= am[i][i];
  }

  free(indx);
  free(am);
  free(av);

  Resultpr(doreal,&d); /*h#o(real:det)*/
}

/*h#f*/ void omtrxdiagonal()
/*h# If "m1" is a square matrix, then the diagonal entries will be written
  h# to "m2" which will then be dimensioned as a column vector.  If "m1" is
  h# either a row or a column vector (one of its dimensions is equal to
  h# one), then its entries will then be written to the diagonal portion of
  h# "m2" which will then be dimensioned as a square matrix and the
  h# nondiagonal entries set to zero.*/

{ OMatrixP  m1,m2;
  Long     nr,nc,n;
  DoubleP  m1p,m2p;
  Long     i,j;

  if (AssertStack(2,doomatrix,doomatrix)) StackError("matrix","diagonal");

  get(&m2); pop(); /*h#i(matrix:m2)*/
  get(&m1); pop(); /*h#i(matrix:m1)*/

  m1p = m1->data;
  m2p = m2->data;
  nr  = m1->nr;
  nc  = m1->nc;

  n = nr; if(nc>n) n = nc;

  if((nr*nc)>(m2->mp)){
     printf("Not enough room in receiving matrix for diagonal\n");
     dostop();
     return;
  }

  if((nr==1)||(nc==1)){

     m2->nr = n;
     m2->nc = n;

     for(i=0; i<n; i++){
        for(j=0; j<n; j++){
           *omptr(m2p,i,j,n) = 0.0;
        }
     }

     if(nr==1){
        for(i=0; i<nc; i++){
           *omptr(m2p,i,i,n) = *omptr(m1p,0,i,1);
        }
     }
     else{
        for(i=0; i<nr; i++){
           *omptr(m2p,i,i,n) = *omptr(m1p,i,0,nr);
        }
     }
  }
  else{
     m2->nr = 1;
     m2->nc = n;
     for(i=0; i<n; i++){
        *omptr(m2p,0,i,1) = *omptr(m1p,i,i,nr);
     }
  }

  Result(doomatrix,m2); /* h#=(matrix:m2)*/
}

/*h#f*/ void omtrxdcom1()
/*h# Cholesky decomposition of A. The result is written into Z.*/
{ OMatrixP a,z;
  DoubleP *am,*zm;
  Long   i,n;

  get(&z); pop(); /*h#i(matrix:Z)*/
  get(&a); pop(); /*h#i(matrix:A)*/

  n  = a->nr;
  zm = (DoubleP *) malloc((unsigned)((n+1)*sizeof(DoubleP)));
  am = (DoubleP *) malloc((unsigned)((n+1)*sizeof(DoubleP)));

  z->nr = a->nr;
  z->nc = a->nc;
 
  for (i=1; i<=n; i++){
     zm[i] = (DoubleP)(((z->data)-1)+(n*(i-1)));
     am[i] = (DoubleP)(((a->data)-1)+(n*(i-1)));
  }
 
  matdcom1(am,zm,n);
  free(am);
  free(zm);
 
  Result(doomatrix,z); /* h#=(matrix:Z)*/
}  

/*h#f*/ void omtrxcolmult()
/*h# Perform the matrix multiplication m1*m2. m2 is provided as either a
  h# row or column vector, and the multiplication is performed as if the
  h# elements of m2 were along the diagonal of a square matrix. The result
  h# is that each column of m1 is multiplied by the corresponding element
  h# of m2.*/

{ OMatrixP m1,m2;
  CharP use = "matrix1 matrix2 --- matrix2";

  Long    i,j,k,nr1,nc1,nr2,nc2,n1,n2,n,np;
  double  factor;
  DoubleP m1p,m2p;
  DoubleP m1P,m2P;

  if (AssertStack(2,doomatrix,doomatrix)) StackError("matrix","colmult");

  get(&m2); pop(); /*h#i(matrix:m2)Number of rows, or columns, must be one.*/
  get(&m1); pop(); /*h#i(matrix:m1)*/

  nr1 = m1->nr;
  nc1 = m1->nc;
  nr2 = m2->nr;
  nc2 = m2->nc;

  n2 = nr2; if(n2==1) n2 = nc2;
  n  = n2;

  if(nc1!=n2){
     printa("These matrices are not compatible.\n");
     push(doomatrix,m1);
     Resultp(doomatrix,m2);
     dostop();
  }

  m1p = m1->data;
  m2p = m2->data;

  for(j=0; j<n; j++){
     factor = *omptr(m2p,0,j,1);
     for(i=0; i<nr2; i++){
        *omptr(m1p,i,j,n) *= factor;
     }
  }
  Result(doomatrix,m1); /* h#=(matrix:m1)*/

}

/*h#f*/ void omtrxrowmult()
/*h# Perform the matrix multiplication m1*m2. m1 is provided as either a
  h# row or column vector, and the multiplication is performed as if the
  h# elements of m1 were along the diagonal of a square matrix. The result
  h# is that each row of m2 is multiplied by the corresponding element
  h# of m1.*/
{ OMatrixP m1,m2;
  CharP use = "matrix1 matrix2 --- matrix2";

  Long    i,j,k,nr1,nc1,nr2,nc2,n1,n2,n,np;
  double  factor;
  DoubleP m1p,m2p;
  DoubleP m1P,m2P;

  if (AssertStack(2,doomatrix,doomatrix)) StackError("matrix","rowmult");

  get(&m2); pop(); /*h#i(matrix:m2)*/
  get(&m1); pop(); /*h#i(matrix:m1)Number of rows, or columns, must be one.*/

  nr1 = m1->nr;
  nc1 = m1->nc;
  nr2 = m2->nr;
  nc2 = m2->nc;

  n1 = nr1; if(n1==1) n1 = nc1;
  n  = n1;

  if(nr2!=n1){
     printa("These matrices are not compatible.\n");
     push(doomatrix,m1);
     Resultp(doomatrix,m2);
     dostop();
  }

  m1p = m1->data;
  m2p = m2->data;

  for(i=0; i<n; i++){
     factor = *omptr(m1p,i,0,n);
     for(j=0; j<nc2; j++){
        *omptr(m2p,i,j,n) *= factor;
     }
  }
  Result(doomatrix,m2); /* h#=(matrix:m2)*/

}

/*h#f*/ void omtrxcolpermutations()
/*h# Sort the columns of a matrix according to the maximum entry in each
  h# row. The resulting sorted order is returned in the signal "s".*/

{ OMatrixP  m1;
  SignalP  s;
  Long     i,j,nr,nc,np;
  DoubleP  m1p,sp;
  double   r,re,im,mx;
  Long     t,jmax,n;
  double   eps = 1.e-12;

  get(&m1); pop(); /*h#i(matrix:m1)*/
  get(&s);  pop(); /*h#i(signal:s)*/

  nr  = m1->nr;
  nc  = m1->nc;
  m1p = m1->data;
  sp  = s->data;

  s->np = nr;

  for (i=0; i<nc; i++){
     mx   = 0.0;
     jmax = 0;
     for (j=0; j<nr; j++){
        r = *omptr(m1p,i,j,nr);
        if(r>mx){ mx = r; jmax = j; }
     }
     sp[i] = (double)jmax;
  }
  Result(dosignal,s); /* h#=(signal:s)*/
}

/*h#f*/ void omtrxrowpermutations()
/*h# Sort the rows of a matrix according to the maximum entry in each
  h# column. The resulting sorted order is returned in the signal "s".*/

{ OMatrixP  m1;
  SignalP  s;
  Long     i,j,nr,nc,np;
  DoubleP  m1p,sp;
  double   r,re,im,mx;
  Long     t,imax,n;
  double   eps = 1.e-12;

  get(&m1); pop(); /*h#i(matrix:m1)*/
  get(&s);  pop(); /*h#i(signal:s)*/

  nr  = m1->nr;
  nc  = m1->nc;
  m1p = m1->data;
  sp  = s->data;

  s->np = nc;

  for (j=0; j<nc; j++){
     mx   = 0.0;
     imax = 0;
     for (i=0; i<nr; i++){
        r = *omptr(m1p,i,j,nr);
        if(r>mx){ mx = r; imax = i; }
     }
     sp[j] = (double)imax;
  }
  Result(dosignal,s); /* h#=(signal:s)*/
}

/*h#f*/ void omtrxlmcopy()
/*h# Copy from a list of signals to a matrix. The list must be structured
  h# as a two dimensional array in which each entry is a signal. The k-th
  h# term from each signal is then copied to the corresponding location in
  h# the matrix. The matrix dimensions are set to correspond with the list.*/

{ OMatrixP m1;
  ListP   L1,Li,Lj;
  SignalP s;
  DoubleP sp;
  Long    i,j,k,nr,nc,ncold;
  double *m1p;

  if (AssertStack(3,doint,dooary,doomatrix)) StackError("copylm","*");

  get(&m1); pop(); /*h#i(matrix:m)*/
  get(&L1); pop(); /*h#i(list:L)*/
  get(&k ); pop(); /*h#i(int:k)Index into the signals*/

  m1->nr = 0;
  m1->nc = 0;

  Li    = L1;
  nr    = 0;
  ncold = 0;
  if(Li->c != NULL) while(Li != NULL){
     Lj = (ListP)Li->d;
     nc = 0;
     while(Lj!=NULL) { 
       if (Lj->c!=dosignal){
          printa("This list must consist entirely of signals in copylm!\n");
          dostop(); return;
       }
       Lj=Lj->n; 
       nc++; 
     }
     if((ncold>0)&&(nc!=ncold)){
        printa("The number of columns is not consistent in copylm!\n");
        dostop();
        return;
     }
     ncold = nc;
     Li = Li->n;
     nr++;
  }

  if(nr*nc > m1->mp){
     printa("OMatrix too small in copylm!\n");
     dostop();
     return;
  }

  if((nr>0)&&(nc>0)){
     m1->nr = nr;
     m1->nc = nc;
     m1p = m1->data;
     Li = L1;
     for(i=0; i<nr; i++){
        Lj = (ListP)Li->d;
        for(j=0; j<nc; j++){
           s  = (SignalP)Lj->d;
           sp = s->data;
           *omptr(m1p,i,j,nr) = sp[k];
           Lj = Lj->n;
        }
        Li = Li->n;
     }
  }
}

/*h#f*/ void omtrxlmccopy()
/*h# Copy from a list of complex-valued signals to a real matrix. The list
  h# must be structured as a two dimensional array in which each entry is a
  h# signal. The k-th term from each signal is then copied to the
  h# corresponding location in the matrix. The matrix dimensions are set to
  h# correspond with the list. The matrix is then a real-valued
  h# representation of a complex matrix. For example, if the matrix R
  h# contains the real portion of the signals, and if the matrix C contains
  h# the imaginary portion of the signals, then the matrix "m" will be
  h# structured as:
  h#                       [  R C ]
  h#                       [ -C R ]*/

{ OMatrixP m1;
  ListP   L1,Li,Lj;
  SignalP s;
  DoubleP sp;
  Long    i,j,k,nr,nc,ncold,mr,mc,np;
  double *m1p,re,im;
  int     dr,dc;

  if (AssertStack(3,doint,dooary,doomatrix)) StackError("copylmc","*");

  get(&m1); pop(); /*h#i(matrix:m)*/
  get(&L1); pop(); /*h#i(list:L)*/
  get(&k ); pop(); /*h#i(int:k)*/

  m1->nr = 0;
  m1->nc = 0;

  Li    = L1;
  nr    = 0;
  ncold = 0;
  dr    = 0;
  dc    = 0;
  if(Li->c != NULL) while(Li != NULL){
     Lj = (ListP)Li->d;
     nc = 0;
     while(Lj!=NULL) { 
       if (Lj->c!=dosignal){
          printa("This list must consist entirely of signals in copylmc!\n");
          dostop(); return;
       }
       s  = (SignalP)Lj->d;
       if(s->type != 1){
          printa("Signals must be complex in copylmc!\n");
          dostop();
          return;
       }
       Lj=Lj->n; 
       nc++; 
     }
     if((ncold>0)&&(nc!=ncold)){
        printa("The number of columns is not consistent in copylm!\n");
        dostop();
        return;
     }
     ncold = nc;
     Li = Li->n;
     nr++;
  }

  if(nr>1) dr = 1;
  if(nc>1) dc = 1;
  mr = nr;
  mc = nc;
  if(dr) mr *= 2;
  if(dc) mc *= 2;

  if(mr*mc > m1->mp){
     printa("OMatrix too small in copylmc!\n");
     dostop();
     return;
  }
  if((dr&dc)&&(nr!=nc)){
     printa("OMatrix must be a vector or square in copylmc!\n");
     dostop();
     return;
  }

  if((nr>0)&&(nc>0)){
     if(dr) m1->nr = mr; else m1->nr = 1;
     if(dc) m1->nc = mc; else m1->nc = 1;
     m1p = m1->data;
     Li = L1;
     for(i=0; i<nr; i++){
        Lj = (ListP)Li->d;
        for(j=0; j<nc; j++){
           s  = (SignalP)Lj->d;
           sp = s->data;
           np = s->np;
           if(k>(np/2)){
              printa("Index out of range of signal in copylmc!\n");
              dostop();
              return;
           }
           if(k==0){
              re = sp[0];
              im = 0.0;
           }else if(k==(np/2)){
              re = sp[1];
              im = 0.0;
           }else{
              re = sp[2*k  ];
              im = sp[2*k+1];
           }
                      *omptr(m1p,i   ,j   ,mr) =  re;
           if(dr&&dc) *omptr(m1p,i+nr,j+nc,mr) =  re;
           if(dr)     *omptr(m1p,i+nr,j   ,mr) = -im;
           if(dc)     *omptr(m1p,i   ,j+nc,mr) =  im;
           Lj = Lj->n;
        }
        Li = Li->n;
     }
  }
  Result(doomatrix,m1); /* h#=(matrix:m)*/
}

/*h#f*/ void omtrxVcopycx()
/*h# This command is waiting for further documentation.*/
{ OMatrixP m;
  VectorP v;

  Long   c,i,nr,nc;
  DoubleP mpt,vx,vy;

  if (AssertStack(3,doint,doomatrix,dovector)) 
     StackError("vector","copycx");

  get(&v); pop(); /*h#i(vector:v)*/
  get(&m); pop(); /*h#i(matrix:m)*/
  get(&c); pop(); /*h#i(int:col)*/

  nr  = m->nr;
  nc  = m->nc;

  if(c>=nc){
     printm("Attempt to access a column of a matrix which is out of range.");
     dostop(); return;
  }

  mpt = (m->data)+(c*nr);
  vx  = v->x;
  vy  = v->y;
 
  if (nr>(v->mp)) nr = v->mp;

  for(i=0; i<nr; i++){ *vx++ = *mpt++; *vy++ = 0.0; }
  v->np = nr;

  Result(dovector,v); /*h#=(vector:v)*/

}

/*h#f*/ void omtrxVcopyrx()
/*h# This command is waiting for further documentation.*/
{ OMatrixP m;
  VectorP v;

  Long   r,i,nr,nc;
  DoubleP mpt,vx,vy;

  if (AssertStack(3,doint,doomatrix,dovector))
     StackError("vector","copyrx");

  get(&v); pop(); /*h#i(vector:v)*/
  get(&m); pop(); /*h#i(matrix:m)*/
  get(&r); pop(); /*h#i(int:row)*/
 
  nr  = m->nr;
  nc  = m->nc;

  if(r>=nr){
     printm("Attempt to access a row of a matrix which is out of range.");
     dostop(); return;
  }

  mpt = (m->data)+r;
  vx  = v->x;
  vy  = v->y;

  if (nc>(v->mp)) nc = v->mp;

  for(i=0; i<nc; i++){
     *vx++ = *mpt; 
     *vy++ = 0.0; 
     mpt += nr;
  }
  v->np = nc;

  Result(dovector,v); /*h#=(vector:v)*/

}

/*h#f*/ void omtrxVcopycy()
/*h# Copy from a column of a matrix to the "y" portion of a vector. The
  h# dimension of the vector must correspond to the row dimension of the
  h# matrix.*/

{ OMatrixP m;
  VectorP v;
  DoubleP mpt,vx,vy;

  Long   c,i,nr,nc;

  if (AssertStack(3,doint,doomatrix,dovector)) 
     StackError("vector","copycy");

  get(&v); pop(); /*h#i(vector:v)*/
  get(&m); pop(); /*h#i(matrix:m)*/
  get(&c); pop(); /*h#i(int:c)Column index into the matrix.*/

  nr  = m->nr;
  nc  = m->nc;

  if(c>=nc){
     printm("Attempt to access a column of a matrix which is out of range.");
     dostop(); return;
  }

  mpt = (m->data)+(c*nr);
  vx  = v->x;
  vy  = v->y;

  if ((v->np)!=nr){
     printm("A vector must already be of compatible size, in order to");
     printm("copy from a matrix to the Y part of the vector.");
     push(doint,   &c);
     push(doomatrix, m);
     Resultp(dovector, v);
     dostop(); return;
  }

  for(i=0; i<nr; i++) *vy++ = *mpt++;

  Result(dovector,v); /* h#=(vector:v)*/

}

/*h#f*/ void omtrxVcopyry()
/*h# This command is waiting for further documentation.*/
{ OMatrixP m;
  VectorP v;

  Long   r,i,nr,nc;
  DoubleP mpt,vx,vy;

  if (AssertStack(3,doint,doomatrix,dovector))
     StackError("vector","copyrx");

  get(&v); pop(); /*h#i(vector:v)*/
  get(&m); pop(); /*h#i(matrix:m)*/
  get(&r); pop(); /*h#i(int:row)*/
 
  nr  = m->nr;
  nc  = m->nc;

  if(r>=nr){
     printm("Attempt to access a row of a matrix which is out of range.");
     dostop(); return;
  }

  mpt = (m->data)+r;
  vx  = v->x;
  vy  = v->y;

  if ((v->np)!=nc){
     printm("A vector must already be of compatible size, in order to");
     printm("copy from a matrix to the Y part of the vector.");
     push(doint,   &r);
     push(doomatrix, m);
     Resultp(dovector, v);
     dostop(); return;
  }


  for(i=0; i<nc; i++){
     *vy++ = *mpt; 
     mpt += nr;
  }

  Result(dovector,v); /*h#=(vector:v)*/

}

/*h#f*/ void omtrxVcopycxy()
/*h# Copy from two columns of a matrix to the "x" and "y" portions of a
  h# vector. The vector dimension will be set, but if the vector is not
  h# large enough, only enough entries from the matrix to fill the vector
  h# will be copied.*/

{ OMatrixP m;
  VectorP v;
  DoubleP mptx,mpty,vx,vy;

  Long   cx,cy,i,nr,nc;

  if (AssertStack(3,doint,doomatrix,dovector)) 
     StackError("vector","copycx");

  get(&v);  pop(); /*h#i(vector:v)*/
  get(&m);  pop(); /*h#i(matrix:m)*/
  get(&cy); pop(); /*h#i(int:cy)Column index into the matrix for y*/
  get(&cx); pop(); /*h#i(int:cx)Column index into the matrix for x*/

  nr  = m->nr;
  nc  = m->nc;

  if((cx>=nc)||(cy>=nc)){
     printm("Attempt to access a column of a matrix which is out of range.");
     dostop(); return;
  }

  mptx = (m->data)+(cx*nr);
  mpty = (m->data)+(cy*nr);
  vx   = v->x;
  vy   = v->y;
 
  if (nr>(v->mp)) nr = v->mp;

  for(i=0; i<nr; i++){ *vx++ = *mptx++; *vy++ = *mpty++; }
  v->np = nr;

  Result(dovector,v); /*h#=(vector:v)*/

}

/*h#f*/ void omtrxVcopyrxy()
/*h# This command is waiting for further documentation.*/
{ OMatrixP m;
  VectorP v;

  Long   rx,ry,i,nr,nc;
  DoubleP mptx,mpty,vx,vy;

  if (AssertStack(4,doint,doint,doomatrix,dovector))
     StackError("vector","copyrx");

  get(&v);  pop(); /*h#i(vector:v)*/
  get(&m);  pop(); /*h#i(matrix:m)*/
  get(&ry); pop(); /*h#i(int:ry)*/
  get(&rx); pop(); /*h#i(int:rx)*/
 
  nr  = m->nr;
  nc  = m->nc;

  if((rx>=nr)||(ry>=nr)){
     printm("Attempt to access a row of a matrix which is out of range.");
     dostop(); return;
  }

  mptx = (m->data)+rx;
  mpty = (m->data)+ry;
  vx   = v->x;
  vy   = v->y;

  if (nc>(v->mp)) nc = v->mp;

  for(i=0; i<nc; i++){
     *vx++ = *mptx; 
     *vy++ = *mpty;
     mptx += nr;
     mpty += nr;
  }
  v->np = nc;

  Result(dovector,v); /*h#=(vector:v)*/

}

/*h#f*/ void omtrxScopyc()
/*h# This command is waiting for further documentation.*/
{ OMatrixP m;
  SignalP s;

  Long   c,i,nr,nc;
  DoubleP mpt,sp;

  if (AssertStack(3,doint,doomatrix,dosignal)) 
     StackError("signal","copyc");

  get(&s); pop(); /*h#i(signal:s)*/
  get(&m); pop(); /*h#i(matrix:m)*/
  get(&c); pop(); /*h#i(int:col)*/

  nr  = m->nr;
  nc  = m->nc;

  if(c>=nc){
     printm("Attempt to access a column of a matrix which is out of range.");
     dostop(); return;
  }

  mpt = (m->data)+(c*nr);
  sp  = s->data;

  if (nr>(s->mp)) nr = s->mp;

  for(i=0; i<nr; i++) *sp++ = *mpt++;

  s->np = nr;
  s->t1 = 0.0;
  s->dt = 1.0;

  Result(dosignal,s); /*h#=(signal:s)*/

}

/*h#f*/ void omtrxScopyr()
/*h# This command is waiting for further documentation.*/
{ OMatrixP m;
  SignalP s;

  Long   r,i,nr,nc;
  DoubleP mpt,sp;

  if (AssertStack(3,doint,doomatrix,dosignal)) 
     StackError("signal","copyr");

  get(&s); pop(); /*h#i(signal:s)*/
  get(&m); pop(); /*h#i(matrix:m)*/
  get(&r); pop(); /*h#i(int:row)*/

  nr  = m->nr;
  nc  = m->nc;

  if(r>=nr){
     printm("Attempt to access a row of a matrix which is out of range.");
     dostop(); return;
  }

  mpt = (m->data)+r;
  sp  = s->data;

  if (nc>(s->mp)) nc = s->mp;

  for(i=0; i<nc; i++){
    *sp++ = *mpt;
    mpt += nr;
  }

  s->np = nc;
  s->t1 = 0.0;
  s->dt = 1.0;

  Result(dosignal,s); /*h#=(signal:s)*/

}

/************* copy to matrix ***************/

/*h#f*/ void omtrxVMcopycx()
/*h# Copy the "x" portion of a vector to a column of a matrix. Only enough
  h# entries from the vector to fill the matrix column will be copied.*/

{ OMatrixP m;
  VectorP v;
  DoubleP mpt,vx,vy;
  Long    c,i,nr,nc,n;

  if (AssertStack(3,doint,dovector,doomatrix)) 
     StackError("matrix","copycx");

  get(&m); pop(); /*h#i(matrix:m)*/
  get(&v); pop(); /*h#i(vector:v)*/
  get(&c); pop(); /*h#i(int:c)Column index into the matrix*/

  nr  = m->nr;
  nc  = m->nc;
  n   = v->np;

  if(c>=nc){
     printm("Attempt to access a column of a matrix which is out of range.");
     dostop(); return;
  }

  mpt = (m->data)+(c*nr);
  vx  = v->x;
  vy  = v->y;
 
  if (n>nr) n = nr;

  for(i=0; i<n;  i++){ *mpt++ = *vx++; }
  /*
  for(i=n; i<nr; i++){ *mpt++ = 0.0;   }
  */

  Result(doomatrix,m); /* h#=(matrix:m)*/

}

/*h#f*/ void omtrxVMcopyrx()
/*h# Copy from the "x" portion of a vector to a row of a matrix.  If the
  h# vector is smaller than the matrix, then the remainder of the matrix
  h# row will be filled with zeroes. If it is larger, then only enough
  h# entries from the vector to fill the matrix row will be copied.*/

{ OMatrixP m;
  VectorP v;
  DoubleP mpt,vx,vy;
  Long    r,i,nr,nc,n;

  if (AssertStack(3,doint,dovector,doomatrix))
     StackError("matrix","copyrx");

  get(&m); pop(); /*h#i(matrix:m)*/
  get(&v); pop(); /*h#i(vector:v)*/
  get(&r); pop(); /*h#i(int:r)Row index into the matrix*/
 
  nr  = m->nr;
  nc  = m->nc;
  n   = v->np;

  if(r>=nr){
     printm("Attempt to access a row of a matrix which is out of range.");
     dostop(); return;
  }

  mpt = (m->data)+r;
  vx  = v->x;
  vy  = v->y;

  if (n>nc) n = nc;

  for(i=0; i<n; i++){
     *mpt  = *vx++;
      mpt += nr;
  }
  /*
  for(i=n; i<nc; i++){
     *mpt  = 0.0;
      mpt += nr;
  }
  */

  Result(doomatrix,m); /* h#=(matrix:m)*/

}

/*h#f*/ void omtrxVMcopycy()
/*h# Copy from the "y" portion of a vector to a column of a matrix.  If the
  h# vector dimension is smaller than the row dimension of the matrix, then
  h# the remainder of the matrix column will be filled with zeroes. If the
  h# vector is larger, then only enough entries from the vector to fill the
  h# matrix column will be copied.*/

{ OMatrixP m;
  VectorP v;
  DoubleP mpt,vx,vy;
  Long    c,i,nr,nc,n;

  if (AssertStack(3,doint,dovector,doomatrix)) 
     StackError("matrix","copycy");

  get(&m); pop(); /*h#i(matrix:m)*/
  get(&v); pop(); /*h#i(vector:v)*/
  get(&c); pop(); /*h#i(int:c)Column index into the matrix.*/

  nr  = m->nr;
  nc  = m->nc;
  n   = v->np;

  if(c>=nc){
     printm("Attempt to access a column of a matrix which is out of range.");
     dostop(); return;
  }

  mpt = (m->data)+(c*nr);
  vx  = v->x;
  vy  = v->y;

  if(n>nr) n=nr;

  for(i=0; i<n;  i++) *mpt++ = *vy++;
  /*
  for(i=n; i<nr; i++) *mpt++ = 0.0;
  */

  Result(doomatrix,m); /* h#=(matrix:m)*/

}

/*h#f*/ void omtrxVMcopyry()
/*h# Copy from the "y" portion of a vector to a row of a matrix.  If the
  h# vector is smaller than the matrix, then the remainder of the matrix
  h# row will be filled with zeroes. If it is larger, then only enough
  h# entries from the vector to fill the matrix row will be copied.*/

{ OMatrixP m;
  VectorP v;
  DoubleP mpt,vx,vy;
  Long    r,i,nr,nc,n;

  if (AssertStack(3,doint,dovector,doomatrix))
     StackError("matrix","copyrx");

  get(&m); pop(); /*h#i(matrix:m)*/
  get(&v); pop(); /*h#i(vector:v)*/
  get(&r); pop(); /*h#i(int:r)Row index into the matrix*/
 
  nr  = m->nr;
  nc  = m->nc;
  n   = v->np;

  if(r>=nr){
     printm("Attempt to access a row of a matrix which is out of range.");
     dostop(); return;
  }

  mpt = (m->data)+r;
  vx  = v->x;
  vy  = v->y;

  if(n>nc) n=nc;

  for(i=0; i<nc; i++){
     *mpt = *vy++; 
     mpt += nr;
  }

  Result(doomatrix,m); /* h#=(matrix:m)*/

}

/*h#f*/ void omtrxVMcopycxy()
/*h# Copy from the "x" and "y" portions of a vector to two columns of a
  h# matrix. If the vector is smaller than the row dimension of the matrix,
  h# then the remainder of the matrix columns will be filled with
  h# zeroes. If it is larger, then only enough entries to fill the matrix
  h# columns will be copied.*/

{ OMatrixP m;
  VectorP v;
  DoubleP mptx,mpty,vx,vy;
  Long    cx,cy,i,nr,nc,n;

  if (AssertStack(4,doint,doint,dovector,doomatrix)) 
     StackError("matrix","copycxy");

  get(&m);  pop(); /*h#i(matrix:m)*/
  get(&v);  pop(); /*h#i(vector:v)*/
  get(&cy); pop(); /*h#i(int:cy)Column index into the matrix for "y"*/
  get(&cx); pop(); /*h#i(int:cx)Column index into the matrix for "x"*/

  nr  = m->nr;
  nc  = m->nc;
  n   = v->np;

  if((cx>=nc)||(cy>=nc)){
     printm("Attempt to access a column of a matrix which is out of range.");
     dostop(); return;
  }

  mptx = (m->data)+(cx*nr);
  mpty = (m->data)+(cy*nr);
  vx   = v->x;
  vy   = v->y;
 
  if (n>nr) n = nr;

  for(i=0; i<n;  i++){
     *mptx++ = *vx++;
     *mpty++ = *vy++;
  }
  /*
  for(i=n; i<nr; i++){
     *mptx++ = 0.0;
     *mpty++ = 0.0;
  }
  */

  Result(doomatrix,m); /* h#=(matrix:m)*/

}

/*h#f*/ void omtrxVMcopyrxy()
/*h# Copy from the "x" and "y" portions of a vector into two rows of a
  h# matrix. If the vector is smaller than the matrix, then the remainder
  h# of the matrix rows will be filled with zeroes. It it is larger, then
  h# only enough entries from the vector to fill the matrix rows will be
  h# copied.*/

{ OMatrixP m;
  VectorP v;
  DoubleP mptx,mpty,vx,vy;
  Long    rx,ry,i,nr,nc,n;

  if (AssertStack(3,doint,dovector,doomatrix))
     StackError("matrix","copyrx");

  get(&m);  pop(); /*h#i(matrix:m)*/
  get(&v);  pop(); /*h#i(vector:v)*/
  get(&ry); pop(); /*h#i(int:ry)Row index into the matrix for "y"*/
  get(&rx); pop(); /*h#i(int:rx)Row index into the matrix for "x"*/
 
  nr  = m->nr;
  nc  = m->nc;
  n   = v->np;

  if((rx>=nr)||(ry>=nr)){
     printm("Attempt to access a row of a matrix which is out of range.");
     dostop(); return;
  }

  mptx = (m->data)+rx;
  mpty = (m->data)+ry;
  vx   = v->x;
  vy   = v->y;

  if (n>nc) n = nc;

  for(i=0; i<n; i++){ 
     *mptx = *vx++;
     *mpty = *vy++;
     mptx += nr;
     mpty += nr;
  }
  /*
  for(i=n; i<nc; i++){
     *mptx = 0.0;
     *mpty = 0.0;
     mptx += nr;
     mpty += nr;
  }
  */

  Result(doomatrix,m); /* h#=(matrix:m)*/

}

/*h#f*/ void omtrxSMcopyc()
/*h# Copy from a signal to a column of a matrix. If the length of the signal
  h# is greater than the row dimension of the matrix, then only enough entries
  h# from the signal to fill the matrix column will be copied.*/

{ OMatrixP m;
  SignalP s;
  DoubleP mpt,sp;
  Long    c,i,nr,nc,n;

  if (AssertStack(3,doint,dosignal,doomatrix)) 
     StackError("matrix","copyc");

  get(&m); pop(); /*h#i(matrix:m)*/
  get(&s); pop(); /*h#i(signal:s)*/
  get(&c); pop(); /*h#i(int:c)Column index of the matrix*/

  nr  = m->nr;
  nc  = m->nc;
  n   = s->np;

  if(c>=nc){
     printm("Attempt to access a column of a matrix which is out of range.");
     dostop(); return;
  }

  mpt = (m->data)+(c*nr);
  sp  = s->data;

  if (n>nr) n = nr;

  for(i=0; i<n;  i++) *mpt++ = *sp++;
  /*
  for(i=n; i<nr; i++) *mpt++ = 0.0;
  */

  Result(doomatrix,m); /* h#=(matrix:m)*/

}

/*h#f*/ void omtrxSMcopyr()
/*h# Copy from a signal to a row of a matrix. If the length of the signal is
  h# greater than the column dimension of the matrix, then only enough entries
  h# from the signal to fill the matrix row will be copied.*/

{ OMatrixP m;
  SignalP s;
  DoubleP mpt,sp;
  Long    r,i,nr,nc,n;

  if (AssertStack(3,doint,dosignal,doomatrix)) 
     StackError("matrix","copyr");

  get(&m); pop(); /*h#i(matrix:m)*/
  get(&s); pop(); /*h#i(signal:s)*/
  get(&r); pop(); /*h#i(int:r)Row index into the matrix*/

  nr  = m->nr;
  nc  = m->nc;
  n   = s->np;

  if(r>=nr){
     printm("Attempt to access a row of a matrix which is out of range.");
     dostop(); return;
  }

  mpt = (m->data)+r;
  sp  = s->data;

  if (n>nc) n = nc;

  for(i=0; i<n; i++){
    *mpt = *sp++;
    mpt += nr;
  }
  /*
  for(i=n; i<nc; i++){
    *mpt = 0.0;
    mpt += nr;
  }
  */

  Result(doomatrix,m); /* h#=(matrix:m)*/

}

/*###*/ double pythag(a,b)
double a,b;
{ double absa,absb;

  absa = fabs(a);
  absb = fabs(b);
  if(absa>absb) return absa*sqrt(1.0+SQR(absb/absa));
  else return(absb == 0.0 ? 0.0 : absb*sqrt(1.0+SQR(absa/absb)));
}

/*###*/ void msvdcmp(a,m,n,w,v)
double **a;
Long     m,n;
double **w;
double **v;
{ Long flag,i,its,j,jj,k,l,nm;
  double anorm,c,f,g,h,s,scale,x,y,z,*rv1,p;

  rv1 = vector(1,n);
  g = scale = anorm = 0.0;

  for(i=1; i<=n; i++){
     for(j=1; j<=n; j++){
        w[j][i] = 0.0;
     }
  }

  for(i=1; i<=n; i++){
     l      = i+1;
     rv1[i] = scale*g;
     g      = s = scale = 0.0;
     if(i<=m){
        for(k=i; k<=m; k++) scale += fabs(a[i][k]);
        if(scale){
           for(k=i; k<=m; k++){
              a[i][k] /= scale;
              s       += a[i][k]*a[i][k];
           }
           f       = a[i][i];
           g       = -SIGN(sqrt(s),f);
           h       = f*g-s;
           a[i][i] = f-g;
           for(j=l; j<=n; j++){
              for(s=0.0,k=i; k<=m; k++) s += a[i][k]*a[j][k];
              f = s/h;
              for(k=i; k<=m; k++) a[j][k] += f*a[i][k];
           }
           for(k=i; k<=m; k++) a[i][k] *= scale;
        }
     }
     w[i][i] = scale*g;
     g    = s = scale = 0.0;
     if((i<=m)&&(i!=n)){
        for(k=l; k<=n; k++) scale += fabs(a[k][i]);
        if(scale){
           for(k=l; k<=n; k++){
              a[k][i] /= scale;
              s       += a[k][i]*a[k][i];
           }
           f = a[l][i];
           g = -SIGN(sqrt(s),f);
           h = f*g-s;
           a[l][i] = f-g;
           for(k=l; k<=n; k++) rv1[k] = a[k][i]/h;
           for(j=l; j<=m; j++){
              for(s=0.0,k=l; k<=n; k++) s       += a[k][j]*a[k][i];
              for(k=l; k<=n; k++)       a[k][j] += s*rv1[k];
           }
           for(k=l; k<=n; k++) a[k][i] *= scale;
        }
     }
     anorm = DMAX(anorm,(fabs(w[i][i])+fabs(rv1[i])));
  }

  for(i=n; i>=1; i--){
     if(i<n){
        if(g){
           for(j=l; j<=n; j++) v[i][j] = (a[j][i]/a[l][i])/g;
           for(j=l; j<=n; j++){
              for(s=0.0,k=l; k<=n; k++) s       += a[k][i]*v[j][k];
              for(k=l; k<=n; k++)       v[j][k] += s*v[i][k];
           }
        }
        for(j=l; j<=n; j++) v[j][i] = v[i][j] = 0.0;
     }
     v[i][i] = 1.0;
     g = rv1[i];
     l = i;
  }
  for(i=IMIN(m,n); i>=1; i--){
     l = i+1;
     g = w[i][i];
     for(j=l; j<=n; j++) a[j][i] = 0.0;
     if(g){
        g = 1.0/g;
        for(j=l; j<=n; j++){
           for(s=0.0,k=l; k<=m; k++) s += a[i][k]*a[j][k];
           f = (s/a[i][i])*g;
           for(k=i; k<=m; k++) a[j][k] += f*a[i][k];
        }
        for(j=i; j<=m; j++) a[i][j] *= g;
     }else for(j=i; j<=m; j++) a[i][j]=0.0;
     ++a[i][i];
  }

  for(k=n; k>=1; k--){
     for(its=1; its<=30; its++){
        flag = 1;
        for(l=k; l>=1; l--){
           nm = l-1;
           if((double)(fabs(rv1[l])+anorm) == anorm){
              flag = 0;
              break;
           }
           if((double)(fabs(w[nm][nm])+anorm) == anorm)break;
        }
        if(flag){
           c = 0.0;
           s = 1.0;
           for(i=l; i<=k; i++){
              f = s*rv1[i];
              rv1[i] = c*rv1[i];
              if((double)(fabs(f)+anorm) == anorm) break;
              g       = w[i][i];
              h       = pythag(f,g);
              w[i][i] = h; 
              h       = 1.0/h;
              c       = g*h;
              s       = -f*h;
              for(j=1; j<=m; j++){
                 y        = a[nm][j];
                 z        = a[ i][j];
                 a[nm][j] = y*c + z*s;
                 a[ i][j] = z*c - y*s;
              }
           }
        }
        z = w[k][k];
        if(l==k){
           if(z<0.0){
              w[k][k] = -z;
              for(j=1; j<=n; j++) v[k][j] = -v[k][j];
           }
           break;
        }
        if(its==60){
           printf("No convergence in 30 svdcmp iterations.\n");
           dostop();
           return;
        }
        x  = w[l][l];
        nm = k-1;
        y  = w[nm][nm];
        g  = rv1[nm];
        h  = rv1[k];
        f  = ((y-z)*(y+z)+(g-h)*(g+h))/(2.0*h*y);
        g  = pythag(f,1.0);
        f  = ((x-z)*(x+z)+h*((y/(f+SIGN(g,f)))-h))/x;
        c  = s = 1.0;
        for(j=l; j<=nm; j++){
           i       = j+1;
           g       = rv1[i];
           y       = w[i][i];
           h       = s*g;
           g       = c*g;
           z       = pythag(f,h);
           rv1[j]  = z;
           c       = f/z;
           s       = h/z;
           f       = x*c + g*s;
           g       = g*c - x*s;
           h       = y*s;
           y      *= c;
           for(jj=1; jj<=n; jj++){
              x        = v[j][jj];
              z        = v[i][jj];
              v[j][jj] = x*c + z*s;
              v[i][jj] = z*c - x*s;
           }
           z       = pythag(f,h);
           w[j][j] = z;
           if(z){
              z = 1.0/z;
              c = f*z;
              s = h*z;
           }
           f = c*g + s*y;
           x = c*y - s*g;
           for(jj=1; jj<=m; jj++){
              y        = a[j][jj];
              z        = a[i][jj];
              a[j][jj] = y*c + z*s;
              a[i][jj] = z*c - y*s;
           }
        }
        rv1[l]  = 0.0;
        rv1[k]  = f;
        w[k][k] = x;
     }
  }

  /*** sort ***/

  for(i=1; i<n; i++){
     k = i;
     p = w[k][k];
     for(j=i+1; j<=n; j++){
        if(w[j][j]>=p){ k=j; p = w[k][k]; }
     }
     if(k!=i){
        w[k][k] = w[i][i];
        w[i][i] = p;
        for(j=1; j<=m; j++){
           p       = a[i][j];
           a[i][j] = a[k][j];
           a[k][j] = p;
        }
        for(j=1; j<=n; j++){
           p       = v[i][j];
           v[i][j] = v[k][j];
           v[k][j] = p;
        }
     }
  }

  free_vector(rv1,1,n);
}
  
/* h#f*/ void omtrxsvd()
/* h# Singular value decomposition of a real-valued matrix.
   h#
   h#     A = U * W * V'
   h#
   h# where U and V are unitary matrices, eigenvectors of AA' and A'A. And W is
   h# a diagonal matrix with the square root of the eigenvalues. */

{ OMatrixP a,w,v;
  Long    i,m,n;
  DoubleP *am,*vm,*wm;
 
  get(&a); pop(); /*h#i(matrix:A)OMatrix to be decomposed. Overwritten by U */
  get(&v); pop(); /*h#i(matrix:V)Space to receive V */
  get(&w); pop(); /*h#i(matrix:W)Space to receive W */

  m = a->nr;
  n = a->nc;

  am = (double**)malloc((n+1)*sizeof(double*));
  vm = (double**)malloc((n+1)*sizeof(double*));
  wm = (double**)malloc((n+1)*sizeof(double*));

  w->nc = n;
  w->nr = n;
  v->nr = n;
  v->nc = n;

  for(i=1; i<=n; i++) am[i] = (a->data) + (i-1)*m - 1;
  for(i=1; i<=n; i++) vm[i] = (v->data) + (i-1)*n - 1;
  for(i=1; i<=n; i++) wm[i] = (w->data) + (i-1)*n - 1;

  msvdcmp(am,m,n,wm,vm);

  free(am);
  free(vm);
  free(wm);

  push   (doomatrix,w); /*h#o(matrix:W)*/
  push   (doomatrix,v); /*h#o(matrix:V)*/
  Resultp(doomatrix,a); /*h#o(matrix:U)*/

}

SignalP  dels;
MessageP c;
ppointer d;

double funk(x,n)
double x[];
Long   n;
{ Long i;
  double r;
  double  *dp;

  dp = dels->data-1;
  dels->np = n;
  for(i=1; i<=n; i++){
     dp[i] = x[i];
  }
  push(dosignal,dels);
  (c->exc)(c,d,NULL);
  get(&r); pop();
  return(r);
}
 

/*h#f*/ void omtrxamoeba()
/*h# Optimize a multi-dimensional function with the Nelder-Mead simplex
  h# method. This is a greedy algorithm, so if there are multiple minima,
  h# it will find some local minimum which may not be the true optimum. The
  h# algorithm searches for the parameters that minimize the objective
  h# function F. This needs to be written so that it accepts the input
  h# parameters in a signal (initially "params") and returns a single real
  h# value.*/

{ SignalP  params;
  double **mr,*pp,*dp,*y,r,tol;
  Long     i,j,n,nfunk;

  get(&tol);    pop(); /*h#i(real:tol)Tolerance on the objective function*/
  get(&dels);   pop(); /*h#i(signal:dels)Initial deltas (overwritten)*/
  get(&params); pop(); /*h#i(signal:params)Initial guess of the parameters.*/

  c = (MessageP)(*spc(sp)); /*h#i(xlist:F)Executable function.*/
  d = spd(sp);
  pop();

  dp = dels->data-1;
  pp = params->data-1;
  n  = params->np;

  mr = (double**)malloc((n+2)*sizeof(double*))-1;
  for(i=1; i<=(n+1); i++) mr[i] = (double*)malloc((n+2)*sizeof(double))-1;
  y  = (double*)malloc((n+2)*sizeof(double))-1;

  for(i=1; i<=n; i++){
     for(j=1; j<=n; j++){
        mr[i][j] = pp[j];
     }
     mr[i][i] += dp[i];
  }
  for(j=1; j<=n; j++){
     mr[n+1][j] = pp[j];
  }

  for(i=1; i<=(n+1); i++){
     for(j=1; j<=n; j++){
        dp[j] = mr[i][j];
     }
     push(dosignal,dels);
     (c->exc)(c,d,NULL);
     get(&r); pop();
     y[i] = r;
  }

  amoeba(mr,y,n,tol,funk,&nfunk);

  for(i=1; i<=n; i++) pp[i] = mr[1][i];

  Result(dosignal,params); /* h#=(signal:params)The optimized parameters.*/

  free(y+1);

  for(i=1; i<=(n+1); i++) free(mr[i]+1);
  free(mr+1);

}

#define GET_PSUM					\
  for(j=1; j<=ndim; j++){				\
     for(sum=0.0,i=1; i<=mpts; i++) sum += p[i][j];	\
        psum[j] = sum;}

void amoeba(p,y,ndim,ftol,funk,nfunk)
double **p;
double y[];
Long   ndim;
double ftol;
double (*funk)();
Long   *nfunk;
{ Long i,ihi,ilo,inhi,j,mpts,ifunk;
  double rtol,sum,swap,ysave,ytry,*psum,tempr;

  mpts = ndim+1;

  psum = (double*)malloc((ndim+1)*sizeof(double))-1;

  *nfunk = 0;
  GET_PSUM;
  for(ifunk=1; ifunk<=amoeba_nmax; ifunk++){
     ilo=1;
     if(y[1]>y[2]){
        ihi  = 1;
        inhi = 2;
     }
     else{
        ihi  = 2;
        inhi = 1;
     }
     for(i=1; i<=mpts; i++){
        if(y[i]<=y[ilo]) ilo=i;
        if(y[i]>y[ihi]){
           inhi=ihi;
           ihi=i;
        }else if(y[i]>y[inhi]&& i!=ihi) inhi=i;
     }
     rtol = 2.0*fabs(y[ihi]-y[ilo])/(fabs(y[ihi])+fabs(y[ilo]));
     rtol = fabs(fabs(y[ihi]) - fabs(y[ilo]));
/* printf("%ld:  rtol ftol = %lf %lf\n",ifunk,rtol,ftol); */
     if(rtol<ftol){
        SWAP(y[1],y[ilo]);
        for(i=1; i<=ndim; i++) SWAP(p[1][i],p[ilo][i]);
        break;
     }
  
     if((*nfunk) >= amoeba_nmax){
        printf("amoeba: NMAX exceeded\n");
/*        dostop(); */
        return;
     }
     *nfunk +=2;
     ytry = amotry(p,y,psum,ndim,funk,ihi,-1.0);

     if(ytry <= y[ilo]){
        ytry = amotry(p,y,psum,ndim,funk,ihi,2.0);
     }
     else if(ytry >= y[inhi]){
        ysave = y[ihi];
        ytry = amotry(p,y,psum,ndim,funk,ihi,0.5);
        if(ytry >= ysave){
           for(i=1; i<=mpts; i++){
              if(i != ilo){
                 for(j=1; j<=ndim; j++){
                    p[i][j] = psum[j] = 0.5*(p[i][j]+p[ilo][j]);
                 }
                 y[i] = (*funk)(psum,ndim);
              }
           }
           *nfunk += ndim;
           GET_PSUM;
        }
     }
     else --(*nfunk);
  }
  free(psum+1);
}

double amotry(p,y,psum,ndim,funk,ihi,fac)
double **p;
double   y[];
double   psum[];
Long     ndim;
double   (*funk)();
Long     ihi;
double   fac;
{ Long j;
  double fac1,fac2,ytry,*ptry;

  ptry = (double*)malloc(ndim*sizeof(double))-1;
  fac1 = (1.0 - fac)/ndim;
  fac2 = fac1-fac;
  for(j=1; j<=ndim; j++){
     ptry[j] = psum[j]*fac1-p[ihi][j]*fac2;
  }
  ytry = (*funk)(ptry,ndim);
  if(ytry<y[ihi]){
     y[ihi] = ytry;
     for(j=1; j<=ndim; j++){
        psum[j] += ptry[j]-p[ihi][j];
        p[ihi][j] = ptry[j];
     }
  }
  free(ptry+1);
  return(ytry);
}

/*h#f*/ void omtrxop4dimensions()
/*h# This command is waiting for further documentation.*/
{ char    Fname[KSTR];
  Long    nrows,ncols;
  int     precision;
  int     header[5];
  FILE    *fp;
 
  if (AssertStack(1,dostr)) StackError("root","op4dimensions");

  get(Fname); pop(); /*h#i(string:Fname)File name*/

  if((fp=fopen(Fname,"rb"))==NULL){
     sprintf(S,"Unable to open op4 file (%s)",Fname); printm(S);
     dostop();
  }

  fread(&header,sizeof(int),5,fp);

  if(ifswab){
     swab4(&header[0]);
     swab4(&header[1]);
     swab4(&header[2]);
     swab4(&header[3]);
     swab4(&header[4]);
  }

  ncols     = header[1];
  nrows     = header[2];
  precision = header[4];

  Resultpi(doint,&nrows); /*h#o(int:nrows)Number of rows*/
  Resultpi(doint,&ncols); /*h#o(int:ncols)Number of columns*/

  if(precision==1) Resultps(dostr,"single precision");
              else Resultps(dostr,"double precision");

}


/*h#f*/ void omtrxop4read()
/*h# This command is waiting for further documentation.*/
{ OMatrixP a;
  char    Fname[KSTR],Mname[KSTR],S[KSTR];
  Long    i,j,mrows,mcols,nrows,ncols,irow,icol,iwords;
  DoubleP am,dcol;
  FloatP  fcol;
  char     *col;
  FILE    *fp;
  int     precision;
  int     header[5],mheader[5];
 
  get(&a);    pop(); /*h#i(matrix:A)OMatrix to be receive the data.*/
  get(Fname); pop(); /*h#i(string:Fname)File name*/

  am    = a->data;
  mrows = a->nr;
  mcols = a->nc;

  if((fp=fopen(Fname,"rb"))==NULL){
     sprintf(S,"Unable to open op4 file (%s)",Fname); printm(S);
     dostop();
  }

  fread(&header,sizeof(int),5,fp);

  if(ifswab){
     swab4(&header[0]);
     swab4(&header[1]);
     swab4(&header[2]);
     swab4(&header[3]);
     swab4(&header[4]);
  }

  ncols     = header[1];
  nrows     = header[2];
  precision = header[4];

  fread(&Mname,8,1,fp); Mname[8]=0;

  if((nrows*ncols)>(a->mp)){
     free(am);
     a->data = (DoubleP)malloc(nrows*ncols*sizeof(double));
     a->mp   = nrows*ncols;
  }

  col  = (char*)malloc(nrows*sizeof(double));
  fcol = (float*)col;
  dcol = (double*)col;

  for(i=0; i<(mrows*mcols); i++) *am++ = 0.0;
  am = a->data;

  for(j=0; j<=ncols; j++){
     fread(&mheader,sizeof(int),5,fp);
     if(ifswab){
        swab4(&mheader[0]);
        swab4(&mheader[1]);
        swab4(&mheader[2]);
        swab4(&mheader[3]);
        swab4(&mheader[4]);
     }

     icol   = mheader[2]-1;
     irow   = mheader[3]-1;
     iwords = mheader[4]  ;

     if(icol>=ncols) break;
     fread(col,sizeof(float),iwords,fp);

     if(ifswab){
/*
        for(i=0; i< iwords;    i++) swab4(&fcol[i]); 
*/
        if(precision==1) for(i=0; i< iwords;    i++) swab4(&fcol[i]); 
        else             for(i=0; i<(iwords/2); i++) swab8(&dcol[i]); 
     }

     if(precision==1) for(i=irow; i<(irow+ iwords   ); i++) *omptr(am,i,icol,nrows) = fcol[i-irow];
     else             for(i=irow; i<(irow+(iwords/2)); i++) *omptr(am,i,icol,nrows) = dcol[i-irow];
  }

  a->nr = nrows;
  a->nc = ncols;

  Result(doomatrix,a); /*h#o(matrix:a)OMatrix result*/

  fclose(fp);
  free(col);

}


/*h#f*/ void omtrxop4readcol()
/*h# This command is waiting for further documentation.*/
{ OMatrixP a;
  SignalP s;
  char    Fname[KSTR],Mname[KSTR],S[KSTR];
  Long    i,j,kcol,mrows,mcols,nrows,ncols,irow,icol,iwords,pos,Mp;
  DoubleP am,dcol;
  FloatP  fcol;
  char     *col;
  FILE    *fp;
  int     precision,sreal,signal;
  int     header[5],mheader[5];
 
       if(!AssertStack(3,doint,dostr,doomatrix)) signal=0;
  else if(!AssertStack(3,doint,dostr,dosignal)) signal=1;

  if(signal){
     get(&s);    pop(); /*h#i(signal:s)Signal to be receive the data.*/
     get(Fname); pop(); /*h#i(string:Fname)File name*/
     get(&kcol); pop(); /*h#i(int:kcol)OMatrix column to read*/
     am = s->data;
     Mp = s->mp;
  }else{
     get(&a);    pop(); /*h#i(matrix:A)OMatrix to be receive the data.*/
     get(Fname); pop(); /*h#i(string:Fname)File name*/
     get(&kcol); pop(); /*h#i(int:kcol)OMatrix column to read*/
     am = a->data;
     Mp = a->mp;
  }

  if((fp=fopen(Fname,"rb"))==NULL){
     sprintf(S,"Unable to open op4 file (%s)",Fname); printm(S);
     dostop();
  }

  fread(&header,sizeof(int),5,fp);

  if(ifswab){
     swab4(&header[0]);
     swab4(&header[1]);
     swab4(&header[2]);
     swab4(&header[3]);
     swab4(&header[4]);
  }

  ncols     = header[1];
  nrows     = header[2];
  precision = header[4];

  fread(&Mname,8,1,fp); Mname[8]=0;

  if(nrows>Mp){
     if(signal){
        free(am);
        am = s->data = (DoubleP)malloc(nrows*sizeof(double));
        s->mp = nrows;
     }else{
        free(am);
        am = a->data = (DoubleP)malloc(nrows*sizeof(double));
        a->mp = nrows;
     }
  }

  col  = (char*)malloc(nrows*sizeof(double));
  fcol = (float*)col;
  dcol = (double*)col;

  for(i=0; i<nrows; i++) *am++ = 0.0;

  if(signal) am = s->data; else am = a->data;
  if(precision==1) sreal = sizeof(float); else sreal = sizeof(double);

  icol = -1;
  do{
     do{
        fread(&mheader,sizeof(int),5,fp);
        if(ifswab){
           swab4(&mheader[0]);
           swab4(&mheader[1]);
           swab4(&mheader[2]);
           swab4(&mheader[3]);
           swab4(&mheader[4]);
        }
        icol   = mheader[2]-1;
        iwords = mheader[4];
        if(icol<kcol) fseek(fp,iwords*sizeof(float),SEEK_CUR);
     }while(icol<kcol);

     if(icol==kcol){
        irow   = mheader[3]-1;

        fread(col,sizeof(float),iwords,fp);
        if(ifswab){
           if(precision==1) for(i=0; i< iwords;    i++) swab4(&fcol[i]); 
           else             for(i=0; i<(iwords/2); i++) swab8(&dcol[i]); 
        }

        if(signal) am = s->data; else am = a->data;
        if(precision==1) for(i=irow; i<(irow+ iwords   ); i++) am[i] = fcol[i-irow];
        else             for(i=irow; i<(irow+(iwords/2)); i++) am[i] = dcol[i-irow];
     }
  }while(icol==kcol);

  if(signal){
     s->np = nrows;
     Result(dosignal,s); /*h#o(signal:s)Signal result*/
  }else{
     a->nr = nrows;
     a->nc = 1;
     Result(doomatrix,a); /*h#o(matrix:a)OMatrix result*/
  }
  fclose(fp);
  free(col);
}


/*h#f*/ void omtrxpartition()
/*h# This command is waiting for further documentation.*/
{ if(!AssertStack(4,dooary,dooary,doomatrix,doomatrix)){
     omtrxLpartition();
                      /*h#ia4(matrix:m2)*/
                      /*h#ia3(matrix:m1)*/
                      /*h#ia2(list:Lcols)*/
                      /*h#ia1(list:Lrows)*/
                      /*h#=a1(matrix:m2)*/
  }
  else if(!AssertStack(4,dosignal,dosignal,doomatrix,doomatrix)){
     omtrxSpartition();
                      /*h#ib4(matrix:m2)*/
                      /*h#ib3(matrix:m1)*/
                      /*h#ib2(signal:Scols)*/
                      /*h#ib1(signal:Srows)*/
                      /*h#=b1(matrix:m2)*/
  }
  else if(!AssertStack(6,doint,doint,doint,doint,doomatrix,doomatrix)){
     omtrxIpartition();
                      /*h#ic6(matrix:m2)*/
                      /*h#ic5(matrix:m1)*/
                      /*h#ic4(int:j2)*/
                      /*h#ic3(int:j1)*/
                      /*h#ic2(int:i2)*/
                      /*h#ic1(int:i1)*/
  }
  else{
     StackError("matrix","partition");
  }
}

/*###*/ void omtrxLpartition()
{ OMatrixP m1,m2;
  ListP   Lrows,Lcols,L1,L2;
  DoubleP m1p,m2p;
  Long    i,j,nr,nc,nrows,ncols,ir,ic;

  get(&m2);    pop();
  get(&m1);    pop();
  get(&Lcols); pop();
  get(&Lrows); pop();

  m1p = m1->data;
  m2p = m2->data;
 
  nr  = m1->nr;
  nc  = m1->nc;

  L1 = Lrows;
  L2 = Lcols;

  ncols=0; if(L2->c!=NULL) while(L2!=NULL) { L2=L2->n; ncols++; }
  nrows=0; if(L1->c!=NULL) while(L1!=NULL) { L1=L1->n; nrows++; }

  if((nrows*ncols) > (m2->mp)){
     printf("OMatrix::partition - Receiving matrix too small.\n");
     dostop();
     return; 
  }
  m2->nr = nrows;
  m2->nc = ncols;

  L1 = Lrows;
  L2 = Lcols;

  for(i=0; i<nrows; i++){
     if(L1->c==doxary) (L1->c->exc)(L1->c,L1->d,NULL);
     else              (L1->c->exc)(L1->c,L1->d);
     if(AssertStack(1,doint)) StackError("matrix","partition");
     get(&ir); pop();

     if(ir>=nr){
        printf("matrix::partition row index out of range\n");
        dostop();
        return;
     }

     L2 = Lcols;
     for(j=0; j<ncols; j++){
        if(L2->c==doxary) (L2->c->exc)(L2->c,L2->d,NULL);
        else              (L2->c->exc)(L2->c,L2->d);
        if(AssertStack(1,doint)) StackError("matrix","partition");
        get(&ic); pop();
        if(ic>=nc){
           printf("matrix::partition column index out of range\n");
           dostop();
           return;
        }

        if((ir>=0)&&(ic>=0)){
           *omptr(m2p,i,j,nrows) = *omptr(m1p,ir,ic,nr);
        }

        L2 = L2->n;
     }
     L1 = L1->n;
  }
  Result(doomatrix,m2);

}

/*###*/ void omtrxSpartition()
{ OMatrixP m1,m2;
  SignalP Srows,Scols;
  DoubleP m1p,m2p;
  DoubleP srp,scp;
  Long    i,j,nr,nc,nrows,ncols,ir,ic;

  get(&m2);    pop();
  get(&m1);    pop();
  get(&Scols); pop();
  get(&Srows); pop();

  m1p = m1->data;
  m2p = m2->data;
  srp = Srows->data;
  scp = Scols->data;
 
  nr    = m1->nr;
  nc    = m1->nc;
  ncols = Scols->np;
  nrows = Srows->np;

  if((nrows*ncols) > (m2->mp)){
     printf("OMatrix::partition - Receiving matrix too small.\n");
     dostop();
     return; 
  }
  m2->nr = nrows;
  m2->nc = ncols;

  for(i=0; i<nrows; i++){
     ir = nint(srp[i]);
     if(ir>=nr){
        printf("matrix::partition row index out of range\n");
        dostop();
        return;
     }

     for(j=0; j<ncols; j++){
        ic = nint(scp[j]);
        if(ic>=nc){
           printf("matrix::partition column index out of range\n");
           dostop();
           return;
        }

        if((ir>=0)&&(ic>=0)){
           *omptr(m2p,i,j,nrows) = *omptr(m1p,ir,ic,nr);
        }
     }
  }
  Result(doomatrix,m2);
}

/*###*/ void omtrxIpartition()
{ OMatrixP m1,m2;
  DoubleP m1p,m2p;
  Long     i1,i2,j1,j2;
  Long     ii1,ii2,jj1,jj2;
  Long     i,j,nr,nc,nrows,ncols,ir,ic;

  get(&m2); pop();
  get(&m1); pop();
  get(&j2); pop();
  get(&j1); pop();
  get(&i2); pop();
  get(&i1); pop();

  m1p = m1->data;
  m2p = m2->data;
 
  nr    = m1->nr;
  nc    = m1->nc;

  if(i1<=i2){ ii1 = i1; ii2 = i2; }
  else      { ii1 = i2; ii2 = i1; }
  if(j1<=j2){ jj1 = j1; jj2 = j2; }
  else      { jj1 = j2; jj2 = j1; }

  ncols = jj2-jj1+1;
  nrows = ii2-ii1+1;

  if((i1<0)||(i2>(nr-1))){
     printf("OMatrix::partition - row index out of range.\n");
     dostop();
     return;
  }

  if((j1<0)||(j2>(nc-1))){
     printf("OMatrix::partition - column index out of range.\n");
     dostop();
     return;
  }

  if((nrows*ncols) > (m2->mp)){
     printf("OMatrix::partition - Receiving matrix too small.\n");
     dostop();
     return; 
  }
  m2->nr = nrows;
  m2->nc = ncols;

  for(ir=ii1; ir<=ii2; ir++){
     if(i1<=i2) i = ir-i1; else i = (i1-i2)-(ir-i2);
     for(ic=jj1; ic<=jj2; ic++){
        if(j1<=j2) j = ic-j1; else j = (j1-j2)-(ic-j2);
        *omptr(m2p,i,j,nrows) = *omptr(m1p,ir,ic,nr);
     }
  }
  Result(doomatrix,m2);
}

/*h#f*/ void omtrxpartrows()
/*h# This command is waiting for further documentation.*/
{ if(!AssertStack(3,dooary,doomatrix,doomatrix)){
     omtrxLpartrows();
                      /*h#ia3(matrix:m2)*/
                      /*h#ia2(matrix:m1)*/
                      /*h#ia1(list:Lrows)*/
                      /*h#=a1(matrix:m2)*/
  }
  else if(!AssertStack(3,dosignal,doomatrix,doomatrix)){
     omtrxSpartrows();
                      /*h#ib3(matrix:m2)*/
                      /*h#ib2(matrix:m1)*/
                      /*h#ib1(signal:Srows)*/
                      /*h#=b1(matrix:m2)*/
  }
  else if(!AssertStack(4,doint,doint,doomatrix,doomatrix)){
     omtrxIpartrows();
                      /*h#ic4(matrix:m2)*/
                      /*h#ic3(matrix:m1)*/
                      /*h#ic2(int:i2)*/
                      /*h#ic1(int:i1*/
                      /*h#=c1(matrix:m2)*/
  }
  else{
     StackError("matrix","partrows");
  }
}

/*###*/ void omtrxLpartrows()
{ OMatrixP m1,m2;
  ListP   Lrows,L1;
  DoubleP m1p,m2p;
  Long    i,j,nr,nc,nrows,ncols,ir,ic;

  get(&m2);    pop();
  get(&m1);    pop();
  get(&Lrows); pop();

  m1p = m1->data;
  m2p = m2->data;
 
  nr  = m1->nr;
  nc  = m1->nc;

  L1 = Lrows;

  nrows=0; if(L1->c!=NULL) while(L1!=NULL) { L1=L1->n; nrows++; }
  ncols=nc;

  if((nrows*ncols) > (m2->mp)){
     printf("OMatrix::partrows - Receiving matrix too small.\n");
     dostop();
     return; 
  }
  m2->nr = nrows;
  m2->nc = ncols;

  L1 = Lrows;

  for(i=0; i<nrows; i++){
     if(L1->c==doxary) (L1->c->exc)(L1->c,L1->d,NULL);
     else              (L1->c->exc)(L1->c,L1->d);
     if(AssertStack(1,doint)) StackError("matrix","partition");
     get(&ir); pop();
     if((ir<0)||(ir>=nr)){
        printf("matrix::partrows row index out of range\n");
        dostop();
        return;
     }

     for(j=0; j<ncols; j++){
        *omptr(m2p,i,j,nrows) = *omptr(m1p,ir,j,nr);
     }
     L1 = L1->n;
  }
  Result(doomatrix,m2);

}

/*###*/ void omtrxSpartrows()
{ OMatrixP m1,m2;
  SignalP Srows;
  DoubleP m1p,m2p;
  DoubleP srp;
  Long    i,j,nr,nc,nrows,ncols,ir,ic;

  get(&m2);    pop();
  get(&m1);    pop();
  get(&Srows); pop();

  m1p = m1->data;
  m2p = m2->data;
  srp = Srows->data;
 
  nr    = m1->nr;
  nc    = m1->nc;
  nrows = Srows->np;
  ncols = nc;

  if((nrows*ncols) > (m2->mp)){
     printf("OMatrix::partrows - Receiving matrix too small.\n");
     dostop();
     return; 
  }
  m2->nr = nrows;
  m2->nc = ncols;

  for(i=0; i<nrows; i++){
     ir = nint(srp[i]);
     if((ir<0)||(ir>=nr)){
        printf("matrix::partrows row index out of range\n");
        dostop();
        return;
     }
     for(j=0; j<ncols; j++){
        *omptr(m2p,i,j,nrows) = *omptr(m1p,ir,j,nr);
     }
  }
  Result(doomatrix,m2);
}

/*###*/ void omtrxIpartrows()
{ OMatrixP m1,m2;
  DoubleP m1p,m2p;
  Long    i1,i2;
  Long    ii1,ii2;
  Long    i,j,nr,nc,nrows,ncols,ir,ic;

  get(&m2); pop();
  get(&m1); pop();
  get(&i2); pop();
  get(&i1); pop();

  m1p = m1->data;
  m2p = m2->data;
 
  nr    = m1->nr;
  nc    = m1->nc;

  if(i1<=i2){ ii1 = i1; ii2 = i2; }
  else      { ii1 = i2; ii2 = i1; }

  nrows = ii2-ii1+1;
  ncols = nc;

  if((ii1<0)||(ii2>(nr-1))){
     printf("OMatrix::partrows - row index out of range.\n");
     dostop();
     return;
  }

  if((nrows*ncols) > (m2->mp)){
     printf("OMatrix::partrows - Receiving matrix too small.\n");
     dostop();
     return; 
  }

  m2->nr = nrows;
  m2->nc = ncols;

  for(ir=ii1; ir<=ii2; ir++){
     if(i1<=i2) i = ir-i1; else i = (i1-i2)-(ir-i2);
     for(j=0; j<ncols; j++){
        *omptr(m2p,i,j,nrows) = *omptr(m1p,ir,j,nr);
     }
  }
  Result(doomatrix,m2);
}

/*h#f*/ void omtrxpartcols()
/*h# Partition the columns of a matrix.*/
{ if(!AssertStack(3,dooary,doomatrix,doomatrix)){
     omtrxLpartcols();
                      /*h#ia3(matrix:m2)*/
                      /*h#ia2(matrix:m1)*/
                      /*h#ia1(list:Lcols)*/
                      /*h#=a1(matrix:m2)*/
  }
  else if(!AssertStack(3,dosignal,doomatrix,doomatrix)){
     omtrxSpartcols();
                      /*h#ib3(matrix:m2)*/
                      /*h#ib2(matrix:m1)*/
                      /*h#ib1(signal:Scols)*/
                      /*h#=b1(matrix:m2)*/
  }
  else if(!AssertStack(4,doint,doint,doomatrix,doomatrix)){
     omtrxIpartcols();
                      /*h#ic4(matrix:m2)*/
                      /*h#ic3(matrix:m1)*/
                      /*h#ic2(int:j2)*/
                      /*h#ic1(int:j1*/
                      /*h#=c1(matrix:m2)*/
  }
  else{
     StackError("matrix","partcols");
  }
}

/*###*/ void omtrxLpartcols()
{ OMatrixP m1,m2;
  ListP   Lcols,L1;
  DoubleP m1p,m2p;
  Long    i,j,nr,nc,nrows,ncols,ir,ic;

  get(&m2);    pop();
  get(&m1);    pop();
  get(&Lcols); pop();

  m1p = m1->data;
  m2p = m2->data;
 
  nr  = m1->nr;
  nc  = m1->nc;

  L1 = Lcols;

  nrows=nr;
  ncols=0; if(L1->c!=NULL) while(L1!=NULL) { L1=L1->n; ncols++; }

  if((nrows*ncols) > (m2->mp)){
     printf("OMatrix::partcols - Receiving matrix too small.\n");
     dostop();
     return; 
  }
  m2->nr = nrows;
  m2->nc = ncols;

  for(i=0; i<nrows; i++){
     L1 = Lcols;
     for(j=0; j<ncols; j++){
        if(L1->c==doxary) (L1->c->exc)(L1->c,L1->d,NULL);
        else              (L1->c->exc)(L1->c,L1->d);
        if(AssertStack(1,doint)) StackError("matrix","partition");
        get(&ic); pop();

        if((ic<0)||(ic>=nc)){
           printf("matrix::partition column index out of range\n");
           dostop();
           return;
        }

        *omptr(m2p,i,j,nrows) = *omptr(m1p,i,ic,nr);

        L1 = L1->n;
     }
  }
  Result(doomatrix,m2);

}

/*###*/ void omtrxSpartcols()
{ OMatrixP m1,m2;
  SignalP Scols;
  DoubleP m1p,m2p;
  DoubleP scp;
  Long    i,j,nr,nc,nrows,ncols,ir,ic;

  get(&m2);    pop();
  get(&m1);    pop();
  get(&Scols); pop();

  m1p = m1->data;
  m2p = m2->data;
  scp = Scols->data;
 
  nr  = m1->nr;
  nc  = m1->nc;

  nrows = nr;
  ncols = Scols->np;

  if((nrows*ncols) > (m2->mp)){
     printf("OMatrix::partcols - Receiving matrix too small.\n");
     dostop();
     return; 
  }
  m2->nr = nrows;
  m2->nc = ncols;

  for(i=0; i<nrows; i++){
     for(j=0; j<ncols; j++){
        ic = nint(scp[j]);
        if((ic<0)||(ic>=nc)){
           printf("matrix::partition column index out of range\n");
           dostop();
           return;
        }
        *omptr(m2p,i,j,nrows) = *omptr(m1p,i,ic,nr);
     }
  }
  Result(doomatrix,m2);
}

/*###*/ void omtrxIpartcols()
{ OMatrixP m1,m2;
  DoubleP m1p,m2p;
  Long    j1,j2;
  Long    jj1,jj2;
  Long    i,j,nr,nc,nrows,ncols,ir,ic;

  get(&m2); pop();
  get(&m1); pop();
  get(&j2); pop();
  get(&j1); pop();

  m1p = m1->data;
  m2p = m2->data;
 
  nr    = m1->nr;
  nc    = m1->nc;

  if(j1<=j2){ jj1 = j1; jj2 = j2; }
  else      { jj1 = j2; jj2 = j1; }

  nrows = nr;
  ncols = jj2-jj1+1;

  if((j1<0)||(j2>(nc-1))){
     printf("OMatrix::partrows - column index out of range.\n");
     dostop();
     return;
  }

  if((nrows*ncols) > (m2->mp)){
     printf("OMatrix::partcols - Receiving matrix too small.\n");
     dostop();
     return; 
  }
  m2->nr = nrows;
  m2->nc = ncols;

  for(i=0; i<nrows; i++){
     for(ic=jj1; ic<=jj2; ic++){
        if(j1<=j2) j = ic-j1; else j = (j1-j2)-(ic-j2);
        *omptr(m2p,i,j,nrows) = *omptr(m1p,i,ic,nr);
     }
  }
  Result(doomatrix,m2);
}

/*h#f*/ void omtrxzero()
/*h# Set the contents of a matrix to zero.*/
{ OMatrixP m;
  Long    i,j,nr,nc,n;
  DoubleP xp;

  get(&m); pop(); /*h#i(matrix:m)*/

  nr = m->nr;
  nc = m->nc;
  xp = m->data;

  n = nr; if (nc<nr) n = nc;

  for(i=0; i<nr; i++){
     for(j=0; j<nc; j++){
        *omptr(xp,i,j,nr) = 0.0;
     }
  }
  Result(doomatrix,m); /*h#=(matrix:m)*/
}



