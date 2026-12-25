/***************************************************************
 Copyright 2015, Greg Lobser as an unpublished work. All rights
 reserved.
 ***************************************************************/

#include <stdio.h>
#include <ctype.h>
#include <stdlib.h>
#include <string.h>
#include <memory.h>
#include <math.h>

#include "errormsg.h"
#include "global.h"

#include "ClassMatrixP.h"
#include "ClassMatrixP.h"
#include "ClassMatrix.h"
#include "ClassInt.h"
#include "ClassSignal.h"
#include "ClassVector.h"
#include "ClassRoot.h"
#include "ClassRootP.h"
#include "ClassList.h"

#include "eispack.h"
#include "must.h"
#include "amtypes.h"
#include "fitexy.h"

#define SQR(x) ((x)*(x))

int    iminarg1,iminarg2;
double maxarg1,maxarg2;
double sqrarg;
int    matrixid=0;

char   s[KSTR+1];
LongP  indx;

#define IMIN(a,b)(iminarg1=(a),iminarg2=(b),(iminarg1)<(iminarg2) \
                            ? (iminarg1) :  (iminarg2))
#define DMAX(a,b)( maxarg1=(a), maxarg2=(b),(maxarg1)>(maxarg2) \
                            ? ( maxarg1) :  (maxarg2))

#define TINY 1.0e-20;

DictP    dictmatrix;
MessageP domatrix;

MatrixP  *tmats;
Long      itmat,tmemory,ntmatrices,maxtmatrix,maxtmemory,maxntmatrices;

void ClassMatrixInit()
{ MatrixP m;
  int      i;

  domatrix    = (MessageP)malloc(sizeof(*doclass));

  domatrix->get = getmatrix;
  domatrix->put = putmatrix;
  domatrix->prn = prnmatrix;
  domatrix->id  = idmatrix;
  domatrix->exc = excmatrix;
  domatrix->ctx = ctxmatrix;
  domatrix->cmp = cmpmatrix;

  dictmatrix = dcobj1(NULL,NULL,NULL);

  tmemory       = TMEMORY;
  ntmatrices    = NTMATRICES;
  maxtmatrix    = tmemory / ntmatrices;
  maxtmemory    = MAXTMEMORY;
  maxntmatrices = MAXNTMATRICES;

  tmats  = (MatrixP*)malloc(ntmatrices*sizeof(struct matrix));

  for(i=0; i<ntmatrices; i++){
     m = tmats[i] = matobject(1);
     m->nr        = 0;
     m->nc        = 0;
     m->id        = i;
     m->temp      = 1;
     m->t1        = 0.0;
     m->dt        = 1.0;
  }

  dcinstall("+"              ,doexec,mtrxadd           ,dictmatrix);
  dcinstall("-"              ,doexec,mtrxsub           ,dictmatrix);
  dcinstall("*"              ,doexec,mtrxmul           ,dictmatrix);
  dcinstall("appendcols"     ,doexec,mtrxappendcols    ,dictmatrix);
  dcinstall("appendrows"     ,doexec,mtrxappendrows    ,dictmatrix);
  dcinstall("cholesky"       ,doexec,mtrxcholesky      ,dictmatrix);
  dcinstall("clear"          ,doexec,mtrxclear         ,dictmatrix);
  dcinstall("copyc"          ,doexec,mtrxcopyc         ,dictmatrix);
  dcinstall("copyr"          ,doexec,mtrxcopyr         ,dictmatrix);
  dcinstall("diagonal"       ,doexec,mtrxdiagonal      ,dictmatrix);
  dcinstall("dt"             ,doexec,mtrxgetdt         ,dictmatrix);
  dcinstall("eye"            ,doexec,mtrxeye           ,dictint);
  dcinstall("function"       ,doexec,mtrxfunction      ,dictmatrix);
  dcinstall("index"          ,doexec,mtrxindex         ,dictmatrix);
  dcinstall("inv"            ,doexec,mtrxinverse       ,dictmatrix);
  dcinstall("max"            ,doexec,mtrxmax           ,dictmatrix);
  dcinstall("maxtmatrix"     ,doexec,varmaxtmatrix     ,dictexec);
  dcinstall("mean"           ,doexec,mtrxmean          ,dictmatrix);
  dcinstall("min"            ,doexec,mtrxmin           ,dictmatrix);
  dcinstall("mp"             ,doexec,mtrxgetmp         ,dictmatrix);
  dcinstall("mustwritef"     ,doexec,matmustwritef     ,dictmatrix);
  dcinstall("nc"             ,doexec,mtrxgetnc         ,dictmatrix);
  dcinstall("nr"             ,doexec,mtrxgetnr         ,dictmatrix);
  dcinstall("ntmatrices"     ,doexec,varntmatrices     ,dictexec);
  dcinstall("partcol"        ,doexec,mtrxpartcol       ,dictmatrix);
  dcinstall("partcols"       ,doexec,mtrxpartcols      ,dictmatrix);
  dcinstall("partrow"        ,doexec,mtrxpartrow       ,dictmatrix);
  dcinstall("partrows"       ,doexec,mtrxpartrows      ,dictmatrix);
  dcinstall("rmmean"         ,doexec,mtrxrmmean        ,dictmatrix);
  dcinstall("sdev"           ,doexec,mtrxsdev          ,dictmatrix);
  dcinstall("show"           ,doexec,mtrxshow          ,dictmatrix);
  dcinstall("showtime"       ,doexec,mtrxshowtime      ,dictmatrix);
  dcinstall("sum"            ,doexec,mtrxsum           ,dictmatrix);
  dcinstall("svd"            ,doexec,mtrxsvd           ,dictmatrix);
  dcinstall("svdnull"        ,doexec,mtrxsvdnull       ,dictmatrix);
  dcinstall("t1"             ,doexec,mtrxgett1         ,dictmatrix);
  dcinstall("tmemory"        ,doexec,vartmemory        ,dictexec);
  dcinstall("transpose"      ,doexec,mtrxtranspose     ,dictmatrix);
  dcinstall("zeroes"         ,doexec,mtrxzeroes        ,dictint);
  dcinstall("`"              ,doexec,mtrxtranspose     ,dictmatrix);

}
/********** Class Methods **********/

/*###*/ void getmatrix(m)
MatrixP *m;
{ *m = (MatrixP)(spd(sp)); }

void putmatrix()
{  }

CharP prnmatrix()
{ MatrixP m;

  m = (MatrixP)(spd(sp));

  if(m->ifnan){
     if(m->temp){sprintf(s,"<t%u:%s (%dx%d)/%ld>",m->id,m->tag,m->nr,m->nc,m->mp);}
     else       {sprintf(s,"<m%u:%s (%dx%d)/%ld>",m->id,m->tag,m->nr,m->nc,m->mp);}
  }else{
     if(m->temp){sprintf(s,"<T%u:%s (%dx%d)/%ld>",m->id,m->tag,m->nr,m->nc,m->mp);}
     else       {sprintf(s,"<M%u:%s (%dx%d)/%ld>",m->id,m->tag,m->nr,m->nc,m->mp);}
  }

  return(s);
}

CharP idmatrix()
{ return("matrix"); }

void excmatrix(c,d)
MessageP  c;
MatrixP  *d;
{ MatrixP m,m2;
  SignalP s;
  VectorP v;
  Long n,n2,nsize,nsize1;

  push(c,d);
  if (storing){
          if(test(1,doreal   )) mtrxputvalue();
     else if(test(1,domatrix )) mtrxcpy     ();
     else if(test(1,dosignal )){
        get(&m); pop();
        get(&s); pop();
        n  = s->np;

        if(n>m->mp) apply_getmp(m,n);

        if((m->nr == 0)||(n != m->nr)){
           if(n>m->mp) apply_getmp(m,n);
   
           m->nr = n;
           m->nc = 1;
           m->t1 = s->t1;
           m->dt = s->dt;
           memcpy(m->data,s->data,n*sizeof(double));
        }
        else if(n==m->nr){
           n2 = n + (m->nr * m->nc);
           m2 = tmatobject(n2,"copy",m->t1,m->dt);

           memcpy(m2->data,m->data,m->nr*m->nc*sizeof(double));
           memcpy(m2->data+(m->nr*m->nc),s->data,s->np*sizeof(double));

           m2->t1 = m->t1;
           m2->dt = m->dt;
           m2->nr = m->nr;
           m2->nc = m->nc+1;

           apply_getmp(m,m2->nr*m2->nc);
           memcpy(m->data,m2->data,m2->nr*m2->nc*sizeof(double));
           m->nr = m2->nr;
           m->nc = m2->nc;

        }
        else{
           nsize  = m->nr * m->nc;
           nsize1 = nsize + m->nr;
           if(nsize1 <= m->mp){
              (m->nc)++;
              memcpy((m->data)+nsize,s->data,n*sizeof(double));
           }
        }
        Result(domatrix,m);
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
        Result(domatrix,m);
     }
     if(rstoring) push(c,d);
  }
  storing  = 0;
  rstoring = 0;
  Result(c,d);
}

DictP ctxmatrix()
{ return(dictmatrix); }

Long  cmpmatrix()
{ return(0); } 

/*######################################################*/

void apply_getmp(MatrixP mat, long mp)
{ DoubleP d;
  double  t;
  long    mpold;

  mpold = mat->mp;
  mat->nr   = 0;
  mat->nc   = 0;
  if (mp > mat->mp){
     d = mat->data;
     free(d);
     mat->data = (DoubleP)malloc(mp*sizeof(t));
     mat->mp   = mp;
  }
}

void apply_mtrxcpy(MatrixP m1, MatrixP m2)
{ long nr,nc;

  nr = m1->nr;
  nc = m1->nc;

  apply_getmp(m2,nr*nc);

  m2->nr    = nr;
  m2->nc    = nc;
  m2->ifnan = m1->ifnan;
  m2->t1    = m1->t1;
  m2->dt    = m1->dt;

  memcpy(m2->data,m1->data,nr*nc*sizeof(double));
}

/*###*/ int ludcmp(a,n,indx,d)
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

/*###*/ void lubksb(a,n,indx,b)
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

/*###*/ int matinverse(a,y,d,col,n)
DoubleP *a,*y,d,col;
Long n;
{ static Long i,j;
  indx = (LongP)malloc((n+1)*sizeof(Long));
  if (ludcmp(a,n,indx,d)){
     free(indx);
     return(1);
  }
  for(j=1; j<=n; j++){
     for(i=1; i<=n; i++) col[i]=0.0;
     col[j]=1.0;
     lubksb(a,n,indx,col);
     for(i=1; i<=n; i++) y[i][j]=col[i];
  }
  free(indx);
  return(0);
}

/*###*/ int matsolve(a,b,d,m,n)
DoubleP *a,*b,d;
Long m,n;
{ static Long i,j;
  DoubleP *am;

  indx = (LongP  )malloc((m+1)*sizeof(Long));

  if (ludcmp(a,m,indx,d)){
     free(indx);
     return(1);
  }
  for(j=1; j<=n; j++) lubksb(a,m,indx,b[j]);
  free(indx);
  return(0);
}

/*######################################################*/

/*###*/ MatrixP matobject(mp)
  Long mp;
{ MatrixP m;
  DoubleP d;

  if( ((m=(MatrixP)(malloc(       sizeof(*m))))!=NULL)
    &&((d=(DoubleP )(malloc((mp+1)*sizeof(*d))))!=NULL)
  ){
     m->nr    = 0;
     m->nc    = 0;
     m->mp    = mp;
     m->temp  = 0;
     m->ifnan = 0;
     m->id    = (++matrixid);
     m->data  = d;
     m->t1    = 0.0;
     m->dt    = 1.0;
     strcpy(m->tag,"");
     return(m);}
  else {
     printa("unable to allocate memory for this matrix.\n");
     return(NULL); }
}

/*###*/ MatrixP tmatobject(Long mp,char *Name,double t1, double dt)
{ MatrixP m;
  DoubleP d;

  m = tmats[itmat];

  if(mp>maxtmatrix){
     printf("Attempting to resize temp matrix larger than the maximum of %ld. Stopping.\n",maxtmatrix);
     dostop();
     return(m);
  }

  apply_getmp(m,mp);

  m->nr   = 0;
  m->nc   = 0;
  m->t1   = t1;
  m->dt   = dt;
  strcpy(m->tag,Name);
  itmat = (itmat+1)%ntmatrices;

  return(m);

}

/*h#f*/ void matrx()
/*h# Create a new matrix object.*/
{ MatrixP m;
  Long mp;

//get(&mp);   pop(); /*h#i(int:mp)Maximum matrix size.*/

  m = matobject(1);

  Resultp(domatrix,m); /*h#o(matrix:m)*/
}

/*h#f*/ void mtrxputvalue()
/*h# Append a real value to the end of a matrix, if there is space for
  h# it. The matrix is dimensioned as an nx1 vector, and the size
  h# size of the matrix is incremented by one.*/

{ MatrixP m;
  double  r;
  long    i,msize,n,nr,nc;

  
  if (AssertStack(2,doreal,domatrix)) StackError("matrix","putvalue");
  
  get(&m); pop(); /*h#i(matrix:s)Matrix to receive the data*/
  get(&r); pop(); /*h#i(real:r)Real data value*/

  nr    = m->nr;
  nc    = m->nc; 
  msize = m->mp;
  n     = nr*nc;

  if(n>=msize){
     printf("Matrix is full\n");
     dostop();
     return;
  }

  *((m->data)+n) = r;
   m->nr = n+1;
   m->nc = 1;

  Result(domatrix,m); /*h#=(matrix:m)*/
}

/*h#f*/ void mtrxcpy()
/*h# Copy from one matrix to another. Matrix "m2" is overwritten by "m1".*/

{ MatrixP m1,m2;
  Long nr,nc;

  if (AssertStack(2,domatrix,domatrix)) StackError("matrix","copy");

  get(&m2); pop(); /*h#i(matrix:m2)*/
  get(&m1); pop(); /*h#i(matrix:m1)*/

  apply_mtrxcpy(m1,m2);

  Result(domatrix,m2); /* h#=(matrix:m2)*/
}

/*######################################################*/

/*h#f*/ void mtrxadd()
/*h# Add two matrices.*/
{ MatrixP m1,m2,m3;
  Long     i,mp,np;
  Long     nr1,nr2,nc1,nc2;
  DoubleP  m1p,m2p,m3p;

  if (AssertStack(2,domatrix,domatrix)) StackError("matrix","+");

  get(&m2); pop(); /*h#i(matrix:m2)*/
  get(&m1); pop(); /*h#i(matrix:m1)*/

  nr1 = (m1->nr);
  nc1 = (m1->nc);
  nr2 = (m2->nr);
  nc2 = (m2->nc);
  np  = nr1*nc1;

  if((nr1!=nr2)||(nc1!=nc2)){
     printa("These matrices are not compatible in size!\n");
     push(domatrix,m1);
     Resultp(domatrix,m2);
     dostop(); return;
  }
  else{

     m3 = tmatobject(nr1*nc1,"+",m2->t1,m2->dt);

     if(m1->ifnan || m2->ifnan) m3->ifnan=1; else m3->ifnan=0;

     m1p = m1->data;
     m2p = m2->data;
     m3p = m3->data;
     m3->nr = nr1;
     m3->nc = nc1;

     for(i=0; i<np; i++){
        *m3p = (*m1p)+(*m2p);
        m1p++;
        m2p++;
        m3p++;
     }
     Resultp(domatrix,m3); /* h#=(matrix:m3)Matrix result*/
  }
}

/*###*/ void mtrxappendcols()
/*h# Append the columns of two matrices.*/
{ MatrixP m1,m2,m3;
  Long     i,mp,np1,np2;
  Long     nr1,nr2,nc1,nc2;
  DoubleP  m1p,m2p,m3p;

  if (AssertStack(2,domatrix,domatrix)) StackError("matrix","+");

  get(&m2); pop(); /*h#i(matrix:m2)*/
  get(&m1); pop(); /*h#i(matrix:m1)*/

  nr1 = (m1->nr);
  nc1 = (m1->nc);
  nr2 = (m2->nr);
  nc2 = (m2->nc);
  np1 = nr1*nc1;
  np2 = nr2*nc2;

  if(nr1!=nr2){
     printa("These matrices do not have the same row dimension.\n");
     push(domatrix,m1);
     Resultp(domatrix,m2);
     dostop(); return;
  }
  else{

     m3 = tmatobject(nr1*(nc1+nc2),"append",m2->t1,m2->dt);

     if(m1->ifnan || m2->ifnan) m3->ifnan=1; else m3->ifnan=0;

     m1p = m1->data;
     m2p = m2->data;
     m3p = m3->data;
     m3->nr = nr1;
     m3->nc = nc1+nc2;

     memcpy(m3->data,m1->data,nr1*nc1*sizeof(double));
     memcpy(m3->data+(nr1*nc1),m2->data,nr2*nc2*sizeof(double));

     Resultp(domatrix,m3); /* h#=(matrix:m3)Matrix result*/
  }
}

/*###*/ void mtrxappendrows()
/*h# Append the rows of two matrices.*/
{ MatrixP m1,m2,m3;
  Long     i,mp,np1,np2;
  Long     nr1,nr2,nc1,nc2;
  DoubleP  m1p,m2p,m3p;

  if (AssertStack(2,domatrix,domatrix)) StackError("matrix","+");

  get(&m2); pop(); /*h#i(matrix:m2)*/
  get(&m1); pop(); /*h#i(matrix:m1)*/

  nr1 = (m1->nr);
  nc1 = (m1->nc);
  nr2 = (m2->nr);
  nc2 = (m2->nc);
  np1 = nr1*nc1;
  np2 = nr2*nc2;

  if(nc1!=nc2){
     printa("These matrices do not have the same row column.\n");
     push(domatrix,m1);
     Resultp(domatrix,m2);
     dostop(); return;
  }
  else{

     m3 = tmatobject((nr1+nr2)*nc1,"append",m2->t1,m2->dt);

     if(m1->ifnan || m2->ifnan) m3->ifnan=1; else m3->ifnan=0;

     m1p = m1->data;
     m2p = m2->data;
     m3p = m3->data;
     m3->nr = nr1+nr2;
     m3->nc = nc1;

     for(i=0; i<m3->nc; i++){
        memcpy(m3p,m1p,nr1*sizeof(double)); m3p += nr1; m1p += nr1;
        memcpy(m3p,m2p,nr2*sizeof(double)); m3p += nr2; m2p += nr2;
     }

     Resultp(domatrix,m3); /* h#=(matrix:m3)Matrix result*/
  }
}

/*###*/ void choldc(b,n,a)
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
  
/*h#f*/ void mtrxcholesky()
/*h# Cholesky decomposition of a matrix. For this to be successful, the
  h# matrix must be 1) square, 2) symmetric, and 3) positive definite.
  h# The following equation will be satisfied: a = v*t(v)*/

{ MatrixP a,v;
  Long    i,m,n;
  DoubleP *am,*vm;

  get(&a); pop(); /*h#i(matrix:a)*/

  m = a->nr;
  n = a->nc;

  v = tmatobject(m*n,"cholesky",a->t1,a->dt);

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

  choldc(am,n,vm);

  v->nr = n;
  v->nc = n;

  free(am);
  free(vm);

  Resultp(domatrix,v); /* h#=(matrix:v)*/

}

/*h#f*/ void mtrxclear()
/*h# Clear the matrix. */
{ MatrixP mat;

  get(&mat); pop(); /*h#i(matrix:mat)Matrix*/

  mat->nr = 0;
  mat->nc = 0;

  Result(domatrix,mat); /*h#o(matrix:mat)empty matrix*/
} 

/*h#f*/ void mtrxcopyc()
/*h# Copy from a signal to a column of a matrix. If the length of the signal
  h# is greater than the row dimension of the matrix, then only enough entries
  h# from the signal to fill the matrix column will be copied.*/

{ MatrixP m;
  SignalP s;
  DoubleP mpt,sp;
  Long    c,i,nr,nc,n;

  if (AssertStack(3,doint,dosignal,domatrix)) 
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
  for(i=n; i<nr; i++) *mpt++ = 0.0;
  
  Result(domatrix,m); /* h#=(matrix:m)*/

}

/*h#f*/ void mtrxcopyr()
/*h# Copy from a signal to a row of a matrix. If the length of the signal
  h# is greater than the row dimension of the matrix, then only enough entries
  h# from the signal to fill the matrix column will be copied.*/

{ MatrixP m;
  SignalP s;
  DoubleP mpt,sp;
  Long    r,i,nr,nc,n;

  if (AssertStack(3,doint,dosignal,domatrix)) 
     StackError("matrix","copyc");

  get(&m); pop(); /*h#i(matrix:m)*/
  get(&s); pop(); /*h#i(signal:s)*/
  get(&r); pop(); /*h#i(int:c)Column index of the matrix*/

  nr  = m->nr;
  nc  = m->nc;
  n   = s->np;

  if(r>=nr){
     printm("Attempt to access a row of a matrix which is out of range.");
     dostop(); return;
  }

  mpt = (m->data) + r;
  sp  = s->data;

  if (n>nc) n = nc;

  for(i=0; i<n;  i++){
     *mpt = *sp++;
     mpt += nr;
  }
  for(i=n; i<nc; i++){
    *mpt = 0.0;
    mpt += nr;
  }
  
  Result(domatrix,m); /* h#=(matrix:m)*/

}

/*h#f*/ void mtrxdiagonal()
/*h# Return the diagonal elements of a matrix in a vector.*/
{ MatrixP mat,tmat;
  Long    i,j,nr,nc,nd,n;
  DoubleP tmatp,matp;

  get(&mat); pop(); /*h#i(matrix:mat)Matrix*/

  matp = mat->data;
  nr   = mat->nr;
  nc   = mat->nc;
  n    = nr*nc;

  if((nr==1)||(nc==1)){
     nd = nr;
     if(nc>nr) nd = nc;
     tmat     = tmatobject(nd*nd,"D",mat->t1,mat->dt);
     tmatp    = tmat->data;
     tmat->nr = nd;
     tmat->nc = nd;

     for(i=0; i<(nd*nd); i++) *tmatp++ = 0.0;

     tmatp    = tmat->data;
     for(i=0; i<nd; i++){
        *mptr(tmatp,i,i,nd) = *mptr(matp,i,0,nr);
     }

     Resultp(domatrix,tmat); /*h#o(matrix:D)nx1 vector with the diagonal elements of mat*/
  }
  else{
     nd = nr;
     if(nc<nr) nd = nc;

     tmat     = tmatobject(nd,"D",mat->t1,mat->dt);
     tmatp    = tmat->data;
     tmat->nr = nd;
     tmat->nc = 1;

     for(i=0; i<nd; i++){
        *mptr(tmatp,i,0,1) = *mptr(matp,i,i,nr);
     }
     Resultp(domatrix,tmat); /*h#o(matrix:D)nx1 vector with the diagonal elements of mat*/
  }
}

/*h#f*/ void mtrxeye()
/*h# Construct an identity matrix.*/
{ MatrixP mt;
  Long    i,j,nr,nc,n;
  DoubleP mtp;

  if (AssertStack(1,doint)) StackError("matrix","eye");

  get(&n); pop(); /*h#i(int:n)Matrix dimension = number of rows and columns*/

  mt = tmatobject(n*n,"I",0.0,1.0);

  mtp    = mt->data;
  mt->nr = n;
  mt->nc = n;

  if(n*n > mt->mp){
     printa("The matrix is not large enough to contain this identity matrix.\n");
     Resultp(domatrix,mt);
     dostop(); return;
  }

  mt->nr = n;
  mt->nc = n;

  mtp = mt->data;


  for(i=0; i<n; i++){
     for(j=0; j<n; j++){
        *mptr(mtp,i,j,n) = 0.0;
     }
  }

  for(i=0; i<n; i++){
     *mptr(mtp,i,i,n) = 1.0;
  }

  Resultp(domatrix,mt); /* h#=(matrix:mt)*/
}

/*h#f*/ void mtrxfunction()
/*h# Apply a function to each term of a matrix. The function must be
  h# programmed so that it accepts a single real number as input, and
  h# then returns a single real number as output. The following
  h# example squares each entry of a matrix:
  h#
  h# Example:  { dup * } A function */

{ MatrixP  m1,m2;
  MessageP c;
  ppointer d;
  DoubleP  mp1,mp2;
  Long     i,np,nr,nc;

  if (AssertStack(2,doxary,domatrix)) StackError("matrix","function");

  get(&m1); pop();            /*h#i(matrix:m1)*/
  c = (MessageP)(*spc(sp));   /*h#i(xlist:f)*/
  d = spd(sp); pop();

  nr = m1->nr;
  nc = m1->nc;

  m2 = tmatobject(nr*nc,"",m1->t1,m1->dt);
  m2->nr = nr;
  m2->nc = nc;

  mp1 = m1->data;
  mp2 = m2->data;
  np  = (m1->nr)*(m1->nc);

  for(i=0; i<np; i++){
     push(doreal,mp1);
     (c->exc)(c,d,NULL);
     get(mp2); pop();
     mp1++;
     mp2++;
  }
  Resultp(domatrix,m2);       /* h#=(matrix:m2)*/
}

/*h#f*/ void mtrxgetdt()
/*h# Get or set the delta time of a matrix.*/
{ MatrixP mat;
  Long mp,mr,mc,m;
  double dt;

  get(&mat); pop(); /*h#iA2b1(matrix:mat)*/
  if (storing) {

     if (AssertStack(1,doreal)) StackError("matrix","dt");

     get(&dt); pop(); /*h#iA1(real:dt)*/

     storing = 0;
     mat->dt = dt;

  }
  else {
     dt = mat->dt;
     push(doreal,&dt); /*h#ob1(real:dt)*/
  }
  Result(doreal,&dt);
}

/*h#f*/ void mtrxgetmp()
/*h# Read or set the maximum storage size of a matrix. The maximum
  h# storage size can be increased by writing to this variable. */
{ MatrixP mat;
  DoubleP d;
  Long m,nr,nc;
  double t;

  get(&mat); pop(); /*h#iA2b1(matrix:mat)*/

  if (storing) {
     if (AssertStack(1,doint)) StackError("matrix","m");
     get(&m); pop(); /*h#iA1(int:m)Max storage size*/
     apply_getmp(mat,m);
     storing = 0;
  }  
  else {
     m = mat->mp;
     push(doint,&m); /*h#o(int:m)Max storage size*/
  }
  Result(doint,&m);
}   
  
/*h#f*/ void mtrxgetnc()
/*h# Get or set the number of columns of a matrix.*/
{ MatrixP mat;
  Long mp,mr,mc,m;
  Long nc;

  get(&mat); pop(); /*h#iA2b1(matrix:mat)*/
  if (storing) {

     if (AssertStack(1,doint)) StackError("matrix","nc");

     get(&nc); pop(); /*h#iA1(int:nr)*/

     storing = 0;

     mp = mat->mp;
     mr = mat->nr;
     mc = mat->nc;
     m  = mr*mc;

     if(m==0) return;

     if(nc == 1){
        mat->nr = m;
        mat->nc = 1;
        return;
     }

     if(nc > m){
        mat->nr = 1;
        mat->nc = m;
        return;
     }

     if(nc < 0){
        nc = -nc;
        mat->nc = nc;
     }

     if(nc == 0){
        mat->nr = 0;
        mat->nc = 0;
        return;
     }

/*
     if(m%nc == 0){
        mat->nr = m/nc;
        mat->nc = nc;
        return;
     }
     else{
        printf("Matrix size is incompatible for requested column dimension of %ld. Stopping.\n",nc);
        push(domatrix,mat);
        dostop();
        return;
     }
*/

  }
  else {
     mc = mat->nc;
     push(doint,&mc); /*h#ob1(int:nc)*/
  }
  Result(doint,&mc);
}

/*h#f*/ void mtrxgetnr()
/*h# Get or set the number of rows of a matrix.*/
{ MatrixP mat;
  Long mp,mr,mc,m;
  Long nr,nc;

  get(&mat); pop(); /*h#iA2b1(matrix:mat)*/
  if (storing) {

     if (AssertStack(1,doint)) StackError("matrix","nr");

     get(&nr); pop(); /*h#iA1(int:nr)*/

     storing = 0;

     mp = mat->mp;
     mr = mat->nr;
     mc = mat->nc;
     m  = mr*mc;

     if(m==0) return;

     if(nr == 1){
        mat->nr = 1;
        mat->nc = m;
        return;
     }

     if(nr < m){
        nc = m/nr;
        mat->nr = nr;
        mat->nc = nc;
        return;
     }

     if(nr == 0){
        mat->nr = 0;
        mat->nc = 0;
        return;
     }

     if(nr < 0 ){
        nr = -nr;
        mat->nr = nr;
     }

/*
     if(m%nr == 0){
        mat->nr = nr;
        mat->nc = m/nr;
        return;
     }
     else{
        printf("Matrix size is incompatible for requested row dimension of %ld. Stopping.\n",nr);
        push(domatrix,mat);
        dostop();
        return;
     }
*/

  }
  else {
     mr = mat->nr;
     push(doint,&mr); /*h#ob1(int:nr)*/
  }
  Result(doint,&mr);
}

/*h#f*/ void mtrxgett1()
/*h# Get or set the start time of a matrix.*/
{ MatrixP mat;
  Long mp,mr,mc,m;
  double t1;

  get(&mat); pop(); /*h#iA2b1(matrix:mat)*/
  if (storing) {

     if (AssertStack(1,doreal)) StackError("matrix","t1");

     get(&t1); pop(); /*h#iA1(real:t1)*/

     storing = 0;
     mat->t1 = t1;

  }
  else {
     t1 = mat->t1;
     push(doreal,&t1); /*h#ob1(real:t1)*/
  }
  Result(doreal,&t1);
}

/*h#f*/ void mtrxindex()
/*h# Write to, or read from, a single entry of a matrix. For example, to
  h# access the second row and third column of a matrix, remembering that
  h# row/column number starts with zero,
  h# 
  h# Examples:
  h# 
  h#    Read:       1 2 A     index
  h#    Write:  2.5 1 2 A --> index */

{ MatrixP m;
  Long ir,ic,nr,nc,np;
  DoubleP xp;
  double  x;
  CharP use0 = "row col matrix --- x";
  CharP use1 = "real row col matrix --> ---";

  if (storing){

     Stack(4); AssertS(doreal,doint,doint,domatrix);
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
        Resultp(domatrix,m);
        dostop(); return;
     }
     pop();
     get(&ir);        /*h#iA2(int:ir)*/
     if(ir<0) ir+= nr;
     if ((ir>=nr)||(ir<0)){
        printa("The requested row index value is out of range.\n");
        push(domatrix,m);
        Resultpi(doint,&ir);
        dostop(); return;
     }
     pop();
     get(&x);  pop(); /*h#iA1(real:x)*/
     *mptr(xp,ir,ic,nr) = x;
     storing  = 0;
     if(isnan(x)) m->ifnan = 1;
  }
  else{
     if (AssertStack(2,doint,domatrix)) StackError("matrix","index");
     get(&m); pop(); /*h#ib3(matrix:m)*/
     xp = m->data;
     nr = m->nr;
     nc = m->nc;
     np = nr*nc;
     get(&ic);
     if(ic<0) ic += nc;
     if ((ic>=nc)||(ic<0)){    /*h#ib2(int:ic)*/
        printa("The requested column index value is out of range.\n");
        Resultp(domatrix,m);
        dostop(); return;
     }
     pop();
     get(&ir);
     if(ir<0) ir += nr;
     if ((ir>=nr)||(ir<0)){    /*h#ib1(int:ir)*/
        printa("The requested row index value is out of range.\n");
        push(domatrix,m);
        Resultpi(doint,&ic);
        dostop(); return;
     }
     pop();

     x = *mptr(xp,ir,ic,nr);

     Resultpr(doreal,&x); /*h#ob1(real:x)*/
  }
}

/*h#f*/ void mtrxinverse()
/*h# Calculate the inverse of a matrix.*/
{ MatrixP  m1,m2;
  DoubleP  *am,*bm,col;
  double    d;
  Long      nra,nca;
  DoubleP   ta;
  Long      i,j,np;

  get(&m1); pop(); /*h#i(matrix:a)*/

  nra = m1->nr;
  nca = m1->nc;

  if (nra!=nca){
     printa("Matrix is not square.\n");
     dostop(); return;
  }
  if (nra==0){
     printa("This matrix is empty.\n");
     dostop(); return;
  }

  m2 = tmatobject(nra*nca,"inv",m1->t1,m1->dt);
  apply_mtrxcpy(m1,m2);

  nra = m2->nr;
  nca = m2->nc;

  am = (DoubleP *) malloc((unsigned)((nra+1)*sizeof(DoubleP)));
  bm = (DoubleP *) malloc((unsigned)((nra+1)*sizeof(DoubleP)));
  col= (DoubleP)   malloc((unsigned)((nra+1)*sizeof(double  )));

  for (i=1; i<=nca; i++) am[i] = (DoubleP)(((m2->data)-1)+(nra*(i-1)));
  for (i=1; i<=nca; i++) 
     bm[i] = (DoubleP)malloc((unsigned)((nra+1)*sizeof(double  )));

  if (matinverse(am,bm,&d,col,nra)) {
     printa("This matrix is singular (and may have been destroyed)!\n");
     dostop(); return;
  }
  //  pop();
  for(i=1; i<=nra; i++) for(j=1; j<=nra; j++) am[j][i] = bm[i][j];

  free(am);
  free(col);
  for (i=1; i<=nca; i++) free(bm[i]);
  free(bm);

  Resultp(domatrix,m2); /*h#=(matrix:m2)*/
}

/*h#f*/ void mtrxmax()
/*h# Find the maximum value in a matrix.*/
{ MatrixP m;
  DoubleP  t;
  double   r,rmax;
  Long     i,nr,nc,np;

  get(&m); pop(); /*h#i(matrix:m)*/

  nr = m->nr;
  nc = m->nc;
  np = nr*nc;
  t  = m->data;

  rmax = t[0];

  if(m->ifnan){
     for(i=1; i<np; i++){
        r = *t++;
        if(!isnan(r)){ if(r>rmax) rmax = r; }
     }
  }
  else{
     for(i=1; i<np; i++){
        r = *t++;
        if(r>rmax) rmax = r;
     }
  }
  Resultp(doreal,&rmax); /*h#o(real:rmax)*/
}

/*h#f*/ void mtrxmean()
/*h# Calculate the mean of a matrix.*/
{ MatrixP m;
  DoubleP  t;
  double   rsum,rmean;
  Long     i,k,nr,nc,np;

  get(&m); pop(); /*h#i(matrix:m)*/

  nr = m->nr;
  nc = m->nc;
  np = nr*nc;
  t  = m->data;

  rsum = 0.0;
  k    = 0;

  if(m->ifnan){
     for(i=0; i<np; i++){
        if(!isnan(*t)) rsum += *t;
        else           k++;
        t++;
     }
  }
  else{
     for(i=0; i<np; i++) rsum += *t++;
  }

  rmean = rsum/(np-k);

  Resultp(doreal,&rmean); /*h#o(real:rmean)*/
}

/*h#f*/ void mtrxmin()
/*h# Find the minimum value in a matrix.*/
{ MatrixP m;
  DoubleP  t;
  double   r,rmin;
  Long     i,nr,nc,np;

  get(&m); pop(); /*h#i(matrix:m)*/

  nr = m->nr;
  nc = m->nc;
  np = nr*nc;
  t  = m->data;

  rmin = t[0];

  if(m->ifnan){
     for(i=1; i<np; i++){
        r = *t++;
        if(!isnan(r)){ if(r<rmin) rmin = r; }
     }
  }
  else{
     for(i=1; i<np; i++){
        r = *t++;
        if(r<rmin) rmin = r;
     }
  }

  Resultp(doreal,&rmin); /*h#o(real:rmin)*/
}

/*h#f*/ void mtrxmul()
/*h# Multiplication of a matrix by another matrix or by a scalar.*/

{ MatrixP m1,m2,m3;
  CharP use = "matrix1 matrix2 matrix3 --- matrix3";
  Long    i,j,k,nr1,nc1,nr2,nc2,nr3,nc3,np;
  double  factor;
  DoubleP m1p,m2p,m3p,m3psave;
  DoubleP m1P,m2P;

  Stack(2);
  AssertI(1,2,domatrix,doreal);
  if(stkerror) StackError("matrix","*"); 

  get(&m2); pop(); /*h#ia2b2(matrix:m2)*/
  get(&m1); pop(); /*h#ia1(matrix:m1)matrix multiplier*/

  if((m1->nc)!=(m2->nr)){
     printa("These matrices are not compatible in size!\n");
     push(domatrix,m1);
     Resultp(domatrix,m2);
     dostop(); return;
  }

  nr1 = m1->nr;
  nc1 = m1->nc;
  nr2 = m2->nr;
  nc2 = m2->nc;
  nr3 = nr1;
  nc3 = nc2;

  np = nr3*nc3;

  m3 = tmatobject(np,"*",m2->t1,m2->dt);

  m1P = m1->data;
  m2P = m2->data;
  m3p = m3->data;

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

  m3->nr    = nr3;
  m3->nc    = nc3;
  m3->ifnan = 0;

  Resultp(domatrix,m3);

}

/*h#f*/ void mtrxpartcol()
/*h# Partition a single column from a matrix.*/
{ MatrixP m1,m2,mm;
  long    i;
  double  *m1p,*m2p;

  if (AssertStack(2,doint,domatrix)) StackError("matrix","partcol");

  get(&m1); pop(); /*h#i(matrix:m1) The matrix to be partitioned.*/
  get(&i);  pop(); /*h#i(int:i1) Column number*/

  m2  = tmatobject(m1->nr,"partition",m1->t1,m1->dt);

  m1p = m1->data;
  m2p = m2->data;

  m2->nr = m1->nr;
  m2->nc = 1;
  m2->t1 = m1->t1;
  m2->dt = m1->dt;

  m1p += m1->nr*i;

  memcpy(m2p,m1p,m1->nr*sizeof(double));

  Resultp(domatrix,m2); /*h#o(matrix:mat) The partitioned matrix*/
}

/*h#f*/ void mtrxpartcols()
/*h# Partition a matrix from column a to column b.*/
{ MatrixP m1,m2,mm;
  long    i1,i2;
  double  *m1p,*m2p;

  if (AssertStack(3,doint,doint,domatrix)) StackError("matrix","partcols");

  get(&m1); pop(); /*h#i(matrix:m1) The matrix to be partitioned.*/
  get(&i2); pop(); /*h#i(int:i2) Ending column*/
  get(&i1); pop(); /*h#i(int:i1) Starting column*/

  m2  = tmatobject(m1->nr*(i2-i1+1),"partition",m1->t1,m1->dt);

  m1p = m1->data;
  m2p = m2->data;

  m2->nr = m1->nr;
  m2->nc = i2-i1+1;
  m2->t1 = m1->t1;
  m2->dt = m1->dt;

  m1p += m1->nr*i1;

  memcpy(m2p,m1p,m1->nr*(i2-i1+1)*sizeof(double));

  Resultp(domatrix,m2); /*h#o(mmatrix:m2) The partitioned matrix*/
}

/*h#f*/ void mtrxpartrow()
/*h# Partition a single row from a matrix.*/
{ MatrixP m1,m2,mm;
  long    i,j;
  double  *m1p,*m2p;

  if (AssertStack(2,doint,domatrix)) StackError("matrix","partrow");

  get(&m1); pop(); /*h#i(matrix:m1) The matrix to be partitioned.*/
  get(&i);  pop(); /*h#i(int:i) Row number*/

  m2  = tmatobject(m1->nc,"partition",m1->t1,m1->dt);

  m1p = m1->data;
  m2p = m2->data;

  m2->nr = 1;
  m2->nc = m1->nc;
  m2->t1 = m1->t1;
  m2->dt = m1->dt;

  for(j=0; j<m1->nc; j++) *m2p++ = *mptr(m1p,i,j,m1->nr);

  Resultp(domatrix,m2); /*h#o(matrix:m2) The partitioned matrix*/
}

/*h#f*/ void mtrxpartrows()
/*h# Partition a matrix from row a to row b.*/
{ MatrixP m1,m2,mm;
  long    i,i1,i2,n;
  double  *m1p,*m2p;

  if (AssertStack(3,doint,doint,domatrix)) StackError("matrix","partrows");

  get(&m1); pop(); /*h#i(matrix:m1) The matrix to be partitioned.*/
  get(&i2); pop(); /*h#i(int:i2) Ending row*/
  get(&i1); pop(); /*h#i(int:i1) Starting row*/

  m2  = tmatobject(m1->nc*(i2-i1+1),"partition",m1->t1,m1->dt);

  m1p = m1->data;
  m2p = m2->data;

  m2->nr = i2-i1+1;
  m2->nc = m1->nc;
  m2->t1 = m1->t1;
  m2->dt = m1->dt;

  m1p += i1;

  for(i=0; i<m1->nc; i++){
     n = i2-i1+1;
     memcpy(m2p,m1p,n*sizeof(double));
     m1p += m1->nr;
     m2p += n;
  }

  Resultp(domatrix,m2); /*h#o(matrix:m2) The partitioned matrix*/
}

/*h#f*/ void mtrxrmmean()
/*h# Calculate the mean row of a matrix and subtract it.*/
{ MatrixP m1,m2,mm;
  DoubleP  m2d,mmd;
  long     i,j,n,nr,nc;
  double   rm;

  get(&m1); pop(); /*h#i(matrix:m1)The input matrix*/

  nr  = m1->nr;
  nc  = m1->nc;

  m2  = tmatobject(nr*nc,"",m1->t1,m1->dt);
  mm  = tmatobject(nc,"mean",0.0,1.0);

  apply_mtrxcpy(m1,m2);

  m2d = m2->data;
  mmd = mm->data;

  for(j=0; j<nc; j++){
     rm = 0.0;
     for(i=0; i<nr; i++) rm += *mptr(m2d,i,j,nr);
     rm /= (double)nr;
     *mmd++ = rm;     
     for(i=0; i<nr; i++) *mptr(m2d,i,j,nr) -= rm;
  }

  mm->nr = 1;
  mm->nc = nc;

  Resultp(domatrix,m2); /*h#o(mmatrix:mm)The matrix with the mean removed*/
  Resultp(domatrix,mm); /*h#o(mmatrix:rm)The mean row vector*/
}


/*h#f*/ void mtrxsdev()
/*h# Calculate the standard deviation of a matrix.*/
{ MatrixP m;
  DoubleP  t;
  double   r,rsum,rsum2,rsdev;
  Long     i,k,nr,nc,np;

  get(&m); pop(); /*h#i(mmatrix:m)*/

  nr = m->nr;
  nc = m->nc;
  np = nr*nc;
  t  = m->data;

  rsum  = 0.0;
  rsum2 = 0.0;
  k     = 0;

  if(m->ifnan){
     for(i=0; i<np; i++){
        r = *t++;
        if(!isnan(r)){ rsum += r; rsum2 += r*r; }
        else           k++;
     }
  }
  else{
     for(i=0; i<np; i++){ r = *t++; rsum += r; rsum2 += r*r; }
  }
  k = np-k;

  r = k*((rsum2/k)-(sq(rsum/k)))/(k-1);
  if(r>0.0) rsdev = sqrt(r); else rsdev=0.0;

  Resultp(doreal,&rsdev); /*h#o(real:rsdev)*/
}

/*h#f*/ void mtrxshow()
/*h# Display the contents of a matrix to the screen.*/
{ MatrixP m;
  DoubleP xp;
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

  get(&m); pop(); /*h#i(mmatrix:m)*/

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
        sprintf(st,form1,i,j,*mptr(xp,i,j,nr));
        jj = j+1;
        k  = 1;
        while((jj<nc)&&(k<nterms)){
           sprintf(stemp,form2,*mptr(xp,i,jj,nr));
           strcat(st,stemp);
           jj++; k++;
        }
        if(logging) fprintf(logfile,"     %s\n",st);
        if (printm(st)) return;
     }
  }
  if(logging) fprintf(logfile,"--------------------\n");
}

/*h#f*/ void mtrxshowtime()
/*h# Display the contents of a matrix with time to the screen.*/
{ MatrixP m;
  DoubleP xp;
  double  t1,dt;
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

  get(&m); pop(); /*h#i(mmatrix:m)*/

  xp = m->data;
  nr = m->nr;
  nc = m->nc;
  t1 = m->t1;
  dt = m->dt;
  np = nr*nc;

  if (AssertStack(1,doint)) ic=-1; else{ get(&ic); pop(); }
  if (AssertStack(1,doint)) ir= 0; else{ get(&ir); pop(); }

  if(logging) fprintf(logfile,"--------------------\n");
  for(i=ir; i<nr; i++){
     if ((nc-ic)>nterms) if(printm(" "))return;
     for(j=ic; j<nc; j+=nterms){
        if(j<0) sprintf(st,form1,i,j+1,t1 + (i-ir)*dt);
        else    sprintf(st,form1,i,j  ,*mptr(xp,i,j,nr));
        jj = j+1;
        k  = 1;
        while((jj<nc)&&(k<nterms)){
           sprintf(stemp,form2,*mptr(xp,i,jj,nr));
           strcat(st,stemp);
           jj++; k++;
        }
        if(logging) fprintf(logfile,"     %s\n",st);
        if (printm(st)) return;
     }
  }
  if(logging) fprintf(logfile,"--------------------\n");
}

/*h#f*/ void mtrxsub()
/*h# Subtract two matrices.*/
{ MatrixP m1,m2,m3;
  Long     i,mp,np;
  Long     nr1,nr2,nc1,nc2;
  DoubleP  m1p,m2p,m3p;

  if (AssertStack(2,domatrix,domatrix)) StackError("mmatrix","+");

  get(&m2); pop(); /*h#i(mmatrix:m2)*/
  get(&m1); pop(); /*h#i(mmatrix:m1)*/

  nr1 = (m1->nr);
  nc1 = (m1->nc);
  nr2 = (m2->nr);
  nc2 = (m2->nc);
  np  = nr1*nc1;

  if((nr1!=nr2)||(nc1!=nc2)){
     printa("These matrices are not compatible in size!\n");
     push(domatrix,m1);
     Resultp(domatrix,m2);
     dostop(); return;
  }
  else{

     m3 = tmatobject(nr1*nc1,"-",m2->t1,m2->dt);

     if(m1->ifnan || m2->ifnan) m3->ifnan=1; else m3->ifnan=0;

     m1p = m1->data;
     m2p = m2->data;
     m3p = m3->data;
     m3->nr = nr1;
     m3->nc = nc1;

     for(i=0; i<np; i++){
        *m3p = (*m1p)-(*m2p);
        m1p++;
        m2p++;
        m3p++;
     }
     Resultp(domatrix,m3); /* h#=(mmatrix:m3)Matrix result*/
  }
}

/*h#f*/ void mtrxsum()
/*h# Calculate the sum of all elements in a matrix.*/
{ MatrixP m;
  DoubleP  t;
  double   r,rsum;
  Long     i,nr,nc,np;

  get(&m); pop(); /*h#i(mmatrix:m)*/

  nr = m->nr;
  nc = m->nc;
  np = nr*nc;
  t  = m->data;

  rsum = 0.0;

  if(m->ifnan){
     for(i=0; i<np; i++){
        r = *t++;
        if(!isnan(r)) rsum += r;
     }
  }
  else{
     for(i=0; i<np; i++) rsum += *t++;
  }
  Resultp(doreal,&rsum); /*h#o(real:rsum)*/
}

MatrixP apply_transpose(MatrixP m1)
{ MatrixP m2;
  Long i,j,nr,nc,np;
  DoubleP m1p,m2p;

  nr  = m1->nr;
  nc  = m1->nc;
  np  = nr*nc;

  m2 = tmatobject(np,"transpose",m1->t1,m1->dt);

  m1p = m1->data;
  m2p = m2->data;

  for (i=0; i<nr; i++){
     for (j=0; j<nc; j++){
        *mptr(m2p,j,i,nc) = *mptr(m1p,i,j,nr);
     }
  }
  m2->nr = nc;
  m2->nc = nr;
  return(m2);
}

/*h#f*/ void mtrxtranspose()
/*h# Return the transpose of a matrix.*/
{ MatrixP m1,m2;

  get(&m1); pop(); /*h#i(mmatrix:m1)*/

  m2 = apply_transpose(m1);

  Resultp(domatrix,m2); /*h#=(mmatrix:m2)*/
}

/*###################################################*/

/*###*/ double mpythag(a,b)
double a,b;
{ double absa,absb;

  absa = fabs(a);
  absb = fabs(b);
  if(absa>absb) return absa*sqrt(1.0+SQR(absb/absa));
  else return(absb == 0.0 ? 0.0 : absb*sqrt(1.0+SQR(absa/absb)));
}

/*###*/ void svdcmp(double **a,Long m,Long n,double **w,double **v)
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
              h       = mpythag(f,g);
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
        g  = mpythag(f,1.0);
        f  = ((x-z)*(x+z)+h*((y/(f+SIGN(g,f)))-h))/x;
        c  = s = 1.0;
        for(j=l; j<=nm; j++){
           i       = j+1;
           g       = rv1[i];
           y       = w[i][i];
           h       = s*g;
           g       = c*g;
           z       = mpythag(f,h);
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
           z       = mpythag(f,h);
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
  
/* h#f*/ void mtrxsvd()
/* h# Singular value decomposition of a real-valued matrix.
   h#
   h#     A = U * W * V'
   h#
   h# where U and V are unitary matrices, eigenvectors of AA' and A'A. And W is
   h# a diagonal matrix with the square root of the eigenvalues. */

{ MatrixP a,b,u,w,v;
  Long     i,j,m,n,nra,nca,nw;
  DoubleP *um,*vm,*wm;
  int      iftranspose;
 
  get(&a); pop(); /*h#i(mmatrix:A)Matrix to be decomposed. Overwritten by U */

  nra = a->nr;
  nca = a->nc;

  if(nra<nca) iftranspose=1; else iftranspose=0;

  if(iftranspose) b = apply_transpose(a); else b = a;

  nra = b->nr;
  nca = b->nc;

  u = tmatobject(nra*nca,"u",0.0,1.0);
  w = tmatobject(nca*nca,"w",0.0,1.0);
  v = tmatobject(nca*nca,"v",0.0,1.0);

  um = (double**)malloc((nca+1)*sizeof(double*));
  wm = (double**)malloc((nca+1)*sizeof(double*));
  vm = (double**)malloc((nca+1)*sizeof(double*));

  apply_mtrxcpy(b,u);

  u->nr = nra;  u->nc = nca;
  w->nr = nca;  w->nc = nca;
  v->nr = nca;  v->nc = nca;

  for(i=1; i<=nca; i++) um[i] = (u->data) + (i-1)*nra - 1;
  for(i=1; i<=nca; i++) wm[i] = (w->data) + (i-1)*nca - 1;
  for(i=1; i<=nca; i++) vm[i] = (v->data) + (i-1)*nca - 1;

  svdcmp(um,nra,nca,wm,vm);

  free(vm);
  free(wm);
  free(um);

  if(*mptr(w->data,nca-1,nca-1,nca) < epsilon ){
     nw = -1;
     for(i=0; i<nca; i++){
        if((*mptr(w->data,i,i,nca))>epsilon) nw = i;
     }
     nw++;
     u->nc = nw;
     v->nc = nw;
     for(j=0; j<nw; j++){
        for(i=0; i<nw; i++){
           *mptr(w->data,i,j,nw)  = *mptr(w->data,i,j,nca);
        }
     }
     w->nr = nw;
     w->nc = nw;
  }

  if(iftranspose){
     strcpy(u->tag,"v");
     strcpy(v->tag,"u");
     Resultp(domatrix,v);
     Resultp(domatrix,w);
     Resultp(domatrix,u);
  }
  else{
     Resultp(domatrix,u); /*h#o(mmatrix:U)*/
     Resultp(domatrix,w); /*h#o(mmatrix:W)*/
     Resultp(domatrix,v); /*h#o(mmatrix:V)*/
  }

}

/* h#f*/ void mtrxsvdnull()
/* h# Singular value decomposition of a real-valued matrix with the
   h# associated null space.
   h#
   h#     A = U * W * V'
   h#
   h# where U and V are unitary matrices, eigenvectors of AA' and A'A. And W is
   h# a diagonal matrix with the square root of the eigenvalues. */

{ MatrixP a,b,u,w,v;
  Long     i,m,n,nra,nca;
  DoubleP *um,*vm,*wm;
  int      iftranspose;
 
  get(&a); pop(); /*h#i(mmatrix:A)Matrix to be decomposed. Overwritten by U */

  nra = a->nr;
  nca = a->nc;

  if(nca<nra) iftranspose=1; else iftranspose=0;

  if(iftranspose) b = apply_transpose(a); else b = a;

  nra = b->nr;
  nca = b->nc;

  u = tmatobject(nra*nca,"u",0.0,1.0);
  w = tmatobject(nca*nca,"w",0.0,1.0);
  v = tmatobject(nca*nca,"v",0.0,1.0);

  um = (double**)malloc((nca+1)*sizeof(double*));
  vm = (double**)malloc((nca+1)*sizeof(double*));
  wm = (double**)malloc((nca+1)*sizeof(double*));

  apply_mtrxcpy(b,u);

  u->nr = nra;  u->nc = nca;
  w->nr = nca;  w->nc = nca;
  v->nr = nca;  v->nc = nca;

  for(i=1; i<=nca; i++) um[i] = (u->data) + (i-1)*nra - 1;
  for(i=1; i<=nca; i++) vm[i] = (v->data) + (i-1)*nca - 1;
  for(i=1; i<=nca; i++) wm[i] = (w->data) + (i-1)*nca - 1;

  svdcmp(um,nra,nca,wm,vm);

  free(vm);
  free(wm);
  free(um);

  if(iftranspose){
     strcpy(u->tag,"v");
     strcpy(v->tag,"u");
     Resultp(domatrix,v);
     Resultp(domatrix,w);
     Resultp(domatrix,u);
  }
  else{
     Resultp(domatrix,u); /*h#o(mmatrix:U)*/
     Resultp(domatrix,w); /*h#o(mmatrix:W)*/
     Resultp(domatrix,v); /*h#o(mmatrix:V)*/
  }

}

/* h#f*/ void mtrxzeroes()
/* h# Construct a matrix of zeroes.*/
{ MatrixP  z;
  DoubleP  d;
  Long     i,nr,nc;
  
  if (AssertStack(2,doint,doint)) StackError("mmatrix","zeroes");

  get(&nc); pop(); /*h#i(int:nc)Number of columns*/
  get(&nr); pop(); /*h#i(int:nr)Number of rows*/

  z = tmatobject(nr*nc,"zeroes",0.0,1.0);

  z->nr = nr;
  z->nc = nc;

  d = z->data;

  for(i=0; i<(nr*nc); i++) *d++ = 0.0;

  Resultp(domatrix,z); /*h#o(mmatrix:z)*/
}

/*h#f*/ void vartmemory()
/*h# Variable - maximum size of memory allotted for all temporary matrices which
  h# are assumed to share the allotted memory equally.
  h#
  h# This is one of three variables that work together:
  h#
  h#    ntmatrices - number of temporary matrices
  h#    tmemory    - maximum size of memory allotted for temporary matrices.
  h#    maxtmatrix - (readonly) maximum size of a temporary matrix (# of reals)
  h#
  h# Two of the variables (ntmatrices and tmemory) can be changed. The third (maxtmatrix)
  h# is calculated from the other two. */

{ char S[KSTR];
  long n;

  if (storing){

     if (AssertStack(1,doint)) StackError("root","tmemory");

     get(&n); pop();  /*h#iA1(int:n)*/

     if(n>MAXTMEMORY) n = MAXTMEMORY;

     tmemory = n;
     maxtmatrix = tmemory/ntmatrices;

     storing=0;
  }
  else Resultpi(doint,&tmemory); /*h#ob1(int:n)*/
}

/*h#f*/ void varmaxtmatrix()
/*h# Readonly variable - maximum size of each temporary matrix. This is determined
  h# by the number of temporary matrices (ntmatrices) and the maximum memory to be
  h# allocated to temporary memory use (tmemory).
  h#
  h#    maxtmatrix = tmemory / ntmatrices
  h#
  h# This is one of three variables that work together:
  h#
  h#    ntmatrices - number of temporary matrices
  h#    tmemory    - maximum size of memory allotted for temporary matrices.
  h#    maxtmatrix - (readonly) maximum size of a temporary matrix (# of reals)
  h#
  h# Two of the variables (ntmatrices and tmemory) can be changed. The third (maxtmatrix)
  h# is calculated from the other two. */
{ MatrixP m;
  Long    i,nmax;

  nmax = 0;
  for(i=0; i<ntmatrices; i++){
     m = tmats[i];
     if(m->mp > nmax) nmax = m->mp;
  }

  push(doint,&nmax);           /*h#ob1(int:nmax)       Actual max memory currently allocated*/
  Resultpi(doint,&maxtmatrix); /*h#ob2(int:maxtmatrix) Max memory allowable*/
}

/*h#f*/ void varntmatrices()
/*h# Variable - number of temporary matrices.
  h#
  h# This is one of three variables that work together:
  h#
  h#    ntmatrices - number of temporary matrices
  h#    tmemory    - maximum size of memory allotted for temporary matrices.
  h#    maxtmatrix - (readonly) maximum size of a temporary matrix (# of reals)
  h#
  h# Two of the variables (ntmatrices and tmemory) can be changed. The third (maxtmatrix)
  h# is calculated from the other two. */

{ char S[KSTR];
  long n;

  if (storing){

     if (AssertStack(1,doint)) StackError("root","ntmatrices");

     get(&n); pop();  /*h#iA1(int:n)*/

     if((n<1)||(n>maxntmatrices)){
        sprintf(S,"Number of temporary matrices must be between 1 and %ld. Stopping.\n",maxntmatrices);
        printa(S);
        dostop();
        return;
     }

     ntmatrices = n;
     maxtmatrix = tmemory/ntmatrices;

     storing=0;
  }
  else Resultpi(doint,&ntmatrices); /*h#ob1(int:n)*/
}

/*h#f*/ void matmustwritef()
/*h# Write a matrix to a file.
  h# format.  This format consists of an ascii header which defines timing,
  h# calibration factors, etc.  and a binary data portion. For the binary
  h# data portion, the data is written as floating point numbers.  */

{ char           S[KSTR];
  MatrixP        mat;
  DoubleP        t;
  CharP          tp;
  ListP          Keys,LS;                          /*keys*/
  MessageP       cc;                               /*keys*/
  char           S1[KSTR],S2[KSTR],fname[KSTR];    /*keys*/
  int            ifkeys;                           /*keys*/
  double         r,rmax,rmin,kmax,kmin;
  double         cal0,cal1;
  int            ntag;
  Long           i,nrows,ncols;
  char           form[20];
  char          *idata;
  float          dataf;
  
  if (AssertStack(2,dostr,domatrix,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL)) StackError("signal","mustwritef");
  
  get(&mat);  pop(); /*h#i(matrix:s)*/
  get(fname); pop(); /*h#i(string:fname)File name*/

  ifkeys = 0;                                      /*keys*/
  if (!AssertItem(0,1,dooary,NL,NL,NL,NL)){        /*keys*/
    ifkeys = 1;                                    /*keys*/
    get(&Keys); pop(); /*h#i(list:L)*/             /*keys*/
  }                                                /*keys*/

  if((filp=fopen(fname,"wb"))==NULL){
     sprintf(S,"Unable to open file (%s)\n",fname);
     printa(S);
  }
  else{
    t     = mat->data;
    nrows = mat->nr;
    ncols = mat->nc;
    ntag = 0;

    fprintf(filp,"dtype\t=\tfp\n");
    fprintf(filp,"nbytes\t=\t4\n");
    fprintf(filp,"np\t=\t%ld\n",nrows*ncols);
    fprintf(filp,"t1\t=\t%.15le\n",mat->t1);
    fprintf(filp,"dt\t=\t%.15le\n",mat->dt);
    fprintf(filp,"P0\t=\t%.15le\n",0.0);
    fprintf(filp,"P1\t=\t%.15le\n",1.0);
    fprintf(filp,"I0\t=\t%.15le\n",0.0);
    fprintf(filp,"I1\t=\t%.15le\n",1.0);

    if(ifkeys){                                    /*keys*/
      if(Keys->d != NULL)                          /*keys*/
      do{                                          /*keys*/
         LS = (struct list *)Keys->d;              /*keys*/
         if (LS->c!=NULL){                         /*keys*/
            cc = LS->c;                            /*keys*/
                                                   /*keys*/
            (cc->exc)(cc,LS->d,NULL);              /*keys*/
            get(S1); pop();                        /*keys*/
            LS=LS->n;                              /*keys*/
            cc=LS->c;                              /*keys*/
            (cc->exc)(cc,LS->d,NULL);              /*keys*/
            get(S2); pop();                        /*keys*/
            fprintf(filp,"%s\t=\t%s\n",S1,S2);     /*keys*/
         }                                         /*keys*/
         Keys = Keys->n;                           /*keys*/
      } while(Keys!=NULL);                         /*keys*/
    }                                              /*keys*/

    for (i=0; i<ntag;i++) fprintf(filp,"#tag%ld\t=\t\"%s\"\n",i,tagfield[i]);
    fprintf(filp,"end-of-header\n");

    t = mat->data;

    if(ifswab){
       for (i=0; i<(nrows*ncols); i++){
         dataf = *t++;
         swab4(&dataf);
         fwrite(&dataf,4,1,filp);
       }
    }
    else{
       for (i=0; i<(nrows*ncols); i++){
         dataf = *t++;
         fwrite(&dataf,4,1,filp);
       }
    }

    fclose(filp); filp=NULL;
  }
}

