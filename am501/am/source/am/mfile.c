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
#include "amtypes.h"
#include "ClassList.h"
#include "ClassOMatrixP.h"
#include "ClassMatrixP.h"
#include "ClassSignal.h"
#include "ClassString.h"
#include "ClassVector.h"
#include "ClassRootP.h"
#include "mfile.h"
#include "mfile_list.h"

extern ListP *LOLD;

char   SP[KSTR+1];

struct mheader mh;
Int    header_first_pos,header_current_pos;
Int    mh_next;
int    ifmswab;

char mrec_blank[] = "                                       ";

short int Nmrecs = NMRECS;
short int Nmstr  = NMSTR ;

void (*mPuts)();
void (*mPutc)();
void (*mPuti)();
void (*mPutl)();
void (*mPutf)();
void (*mPutd)();
void (*mGets)();
void (*mGetc)();
void (*mGeti)();
void (*mGetl)();
void (*mGetf)();
void (*mGetd)();

/*--------------
  Initialization
  --------------*/

void mfileInit()
{ unsigned char *cptr;
  short int      i;

  header_first_pos = NMAGIC + 2*sizeof(short int);

  cptr = (unsigned char *)(&i); cptr[0]=1;  cptr[1]=0; ifmswab=(i==1);

  ifswab = ifmswab;

  dcinstall("mheader"    ,doexec,m_mheader   ,dictstr   ); /*HELP*/
  dcinstall("mlist"      ,doexec,m_mlist     ,dictstr   );
  dcinstall("mread"      ,doexec,m_vread     ,dictvector);
  dcinstall("mread"      ,doexec,m_xread     ,dictsignal);
  dcinstall("mread"      ,doexec,m_mread     ,dictmatrix);
  dcinstall("mread"      ,doexec,m_omread    ,dictomatrix);
  dcinstall("mread"      ,doexec,mListread   ,dictstr   ); /*HELP*/
  dcinstall("mread"      ,doexec,m_mreadPos  ,dictoary  ); /*HELP*/
  dcinstall("mwrited"    ,doexec,m_mwritedom ,dictomatrix);
  dcinstall("mwrited"    ,doexec,m_mwritedm  ,dictmatrix);
  dcinstall("mwrited"    ,doexec,m_mwritedx  ,dictsignal);
  dcinstall("mwrited"    ,doexec,m_mwritedv  ,dictvector);
  dcinstall("mwritef"    ,doexec,m_mwritefom ,dictomatrix);
  dcinstall("mwritef"    ,doexec,m_mwritefm  ,dictmatrix);
  dcinstall("mwritef"    ,doexec,m_mwritefx  ,dictsignal);
  dcinstall("mwritef"    ,doexec,m_mwritefv  ,dictvector);
  dcinstall("mwrite"     ,doexec,mListwrite  ,dictoary  ); /*HELP*/

  if(ifmswab){ mPuts = revPuts;     mPutc = revPutc;     mPuti = revPuti;
               mPutl = revPutl;     mPutf = revPutf;     mPutd = revPutd;
               mGets = revGets;     mGetc = revGetc;     mGeti = revGeti;
               mGetl = revGetl;     mGetf = revGetf;     mGetd = revGetd; }

  else{        mPuts = fwdPuts;     mPutc = fwdPutc;     mPuti = fwdPuti;
               mPutl = fwdPutl;     mPutf = fwdPutf;     mPutd = fwdPutd;
               mGets = fwdGets;     mGetc = fwdGetc;     mGeti = fwdGeti;
               mGetl = fwdGetl;     mGetf = fwdGetf;     mGetd = fwdGetd; }

}

/*---------------------------------------------------------
  Utility functions - reading and writing with binary files
  ---------------------------------------------------------*/

void fwdPuts(char*c,int n,FILE *fp){ fwrite(c,1,n,fp);                 }
void fwdPutc(char      *c,FILE *fp){ fwrite(c,1,1,fp);                 }
void fwdPuti(short int *i,FILE *fp){ fwrite(i,sizeof(short int),1,fp); }
void fwdPutl(Int       *i,FILE *fp){ fwrite(i,sizeof(Int      ),1,fp);  }
void fwdPutf(float     *r,FILE *fp){ fwrite(r,sizeof(float    ),1,fp); }
void fwdPutd(double    *r,FILE *fp){ fwrite(r,sizeof(double   ),1,fp); }

void revPuts(char*c,int n,FILE *fp){ fwrite(c,1,n,fp);                 }
void revPutc(char      *c,FILE *fp){ fwrite(c,1,1,fp);                 }
void revPuti(short int *k,FILE *fp)
{ unsigned char *cptr;
  int i;
  cptr = (unsigned char *)k;
  for(i=(sizeof(short int)-1); i>=0; i--){
    fputc(*(cptr+i),fp);
  }
}

void revPutl(Int *k,FILE *fp)
{ unsigned char *cptr;
  int i;
  cptr = (unsigned char *)k;
  for(i=(sizeof(Int)-1); i>=0; i--){
    fputc(*(cptr+i),fp);
  }
}

void revPutf(float *r,FILE *fp)
{ unsigned char *cptr;
  int i;
  cptr = (unsigned char *)r;
  for(i=(sizeof(float)-1); i>=0; i--){
    fputc(*(cptr+i),fp);
  }
}

void revPutd(double *r,FILE *fp)
{ unsigned char *cptr;
  int i;
  cptr = (unsigned char *)r;
  for(i=(sizeof(double)-1); i>=0; i--){
    fputc(*(cptr+i),fp);
  }
}

void fwdGets(char *c,int n,FILE *fp){ fread(c,1,n,fp);                 }
void fwdGetc(char       *c,FILE *fp){ fread(c,1,1,fp);                 }
void fwdGeti(short int  *i,FILE *fp){ fread(i,sizeof(short int),1,fp); }
void fwdGetl(Int        *i,FILE *fp){ fread(i,sizeof(Int      ),1,fp); }
void fwdGetf(float      *r,FILE *fp){ fread(r,sizeof(float    ),1,fp); }
void fwdGetd(double     *r,FILE *fp){ fread(r,sizeof(double   ),1,fp); }

void revGets(char *c,int n,FILE *fp){ fread(c,1,n,fp);                 }
void revGetc(char       *c,FILE *fp){ fread(c,1,1,fp);                 }
void revGeti(short int *k,FILE *fp)
{ unsigned char *cptr;
  int i;
  cptr = (unsigned char *)k;
  for(i=(sizeof(short int)-1); i>=0; i--){
    *(cptr+i) = fgetc(fp);
  }
}

void revGetl(Int *k,FILE *fp)
{ unsigned char *cptr;
  int i;
  cptr = (unsigned char *)k;

  for(i=(sizeof(Int)-1); i>=0; i--){
    *(cptr+i) = fgetc(fp);
  }
}

void revGetf(float *r,FILE *fp)
{ unsigned char *cptr;
  int i;
  cptr = (unsigned char *)r;
  for(i=(sizeof(float)-1); i>=0; i--){
    *(cptr+i) = fgetc(fp);
  }
}

void revGetd(double *r,FILE *fp)
{ unsigned char *cptr;
  int i;
  cptr = (unsigned char *)r;
  for(i=(sizeof(double)-1); i>=0; i--){
    *(cptr+i) = fgetc(fp);
  }
}

/*--------------------------------------------------
  Utility functions - reading and writing the header
  --------------------------------------------------*/

void mwriteHeader(FILE *fp)
{ int i;
  mPutl(&(mh.next),fp);
  for(i=0; i<Nmrecs; i++){

     mPuts(  mh.mrecs[i].Mname ,Nmstr,fp);
     mPutc(&(mh.mrecs[i].type ),fp);
     mPutl(&(mh.mrecs[i].nr   ),fp);
     mPutl(&(mh.mrecs[i].nc   ),fp);
     mPutl(&(mh.mrecs[i].mptr ),fp);
     mPutl(&(mh.mrecs[i].msize),fp);
     mPutl(&(mh.mrecs[i].ksize),fp);
  }
}

void clearmh()
{ int i;
  mh.next = 0;
  for(i=0; i<Nmrecs; i++){
     strcpy(mh.mrecs[i].Mname,"                                          ");
     mh.mrecs[i].type  = 0;
     mh.mrecs[i].nr    = 0;
     mh.mrecs[i].nc    = 0;
     mh.mrecs[i].mptr  = 0;
     mh.mrecs[i].msize = 0;
     mh.mrecs[i].ksize = 0;
  }
}

void mreadHeader(FILE *fp)
{ int i;
  clearmh();
  mGetl(&(mh.next),fp);
  for(i=0; i<Nmrecs; i++){
     mGets(  mh.mrecs[i].Mname ,Nmstr,fp);
     mGetc(&(mh.mrecs[i].type ),fp);
     mGetl(&(mh.mrecs[i].nr   ),fp);
     mGetl(&(mh.mrecs[i].nc   ),fp);
     mGetl(&(mh.mrecs[i].mptr ),fp);
     mGetl(&(mh.mrecs[i].msize),fp);
     mGetl(&(mh.mrecs[i].ksize),fp);
  }
}

/*---------------------------------------------------------
  Utility functions - reading and writing with binary files
  ---------------------------------------------------------*/

void rev_dwrite(double *dp,int size,long n,FILE *fp)
{ unsigned char *cptr;
  double r;
  Int i,j;

  cptr = (unsigned char *)(&r);

  for(i=0; i<n; i++){
     r = *dp++;
     for(j=(size-1); j>=0; j--) fputc(*(cptr+j),fp);
  }
}

void rev_dread(double *dp,int size,long n,FILE *fp)
{ unsigned char *cptr;
  double r;
  Int i,j;

  cptr = (unsigned char *)(&r);

  for(i=0; i<n; i++){
     for(j=(size-1); j>=0; j--) *(cptr+j) = fgetc(fp);
     *dp++ = r;
  }
}

void fwd_fwrite(double *dp,Int size,Int n,FILE *fp)
{ unsigned char *cptr;
  float r;
  Int  i,j;

  cptr = (unsigned char *)(&r);

  for(i=0; i<n; i++){
     r = (float)(*dp++);
     fwrite(&r,sizeof(float),1,fp);
  }
}

void fwd_fread(double *dp,Int size,Int n,FILE *fp)
{ unsigned char *cptr;
  float r;
  Int  i,j;

  cptr = (unsigned char *)(&r);

  for(i=0; i<n; i++){
     fread(&r,sizeof(float),1,fp);
     *dp++ = r;
  }
}

void rev_fwrite(double *dp,Int size,Int n,FILE *fp)
{ unsigned char *cptr;
  float r;
  Int  i,j;

  cptr = (unsigned char *)(&r);

  for(i=0; i<n; i++){
     r = (float)(*dp++);
     for(j=(size-1); j>=0; j--) fputc(*(cptr+j),fp);
  }
}

void rev_fread(double *dp,Int size,Int n,FILE *fp)
{ unsigned char *cptr;
  float r;
  Int  i,j;

  cptr = (unsigned char *)(&r);

  for(i=0; i<n; i++){
     for(j=(size-1); j>=0; j--) *(cptr+j) = fgetc(fp);
     *dp++ = (double)r;
  }
}

void mFwrite(double *dp,Int size,Int n,FILE *fp)
{
  if(ifmswab) rev_fwrite(dp,size,n,fp);
  else        fwd_fwrite(dp,size,n,fp);
}

void mFread(double *dp,Int size,Int n,FILE *fp)
{
  if(ifmswab) rev_fread(dp,size,n,fp);
  else        fwd_fread(dp,size,n,fp);
}

void mDwrite(double *dp,int size,Int n,FILE *fp)
{ if(ifmswab) rev_dwrite(dp,size,n,fp);
  else            fwrite(dp,size,n,fp);
}

void mDread(double *dp,int size,Int n,FILE *fp)
{ if(ifmswab) rev_dread(dp,size,n,fp);
  else            fread(dp,size,n,fp);
}

/*---------------------------
  Utility functions - Headers
  ---------------------------*/

void write_nextHeader(char *Mname,Int nr,Int nc,char Type,Int msize,FILE *fp)
{ Int i,mhsize,p1;

  mhsize = sizeof(struct mheader);

  mh.next   = 0;
  for(i=0; i<Nmrecs; i++){
    mh.mrecs[i].type     = 0;
    mh.mrecs[i].nr       = 0;
    mh.mrecs[i].nc       = 0;
    strcpy(mh.mrecs[i].Mname,mrec_blank);
    mh.mrecs[i].Mname[0] = 0;
    mh.mrecs[i].mptr     = 0;
    mh.mrecs[i].msize    = 0;
    mh.mrecs[i].ksize    = 0;
  }

  header_current_pos = ftell(fp);

  strcpy(mh.mrecs[0].Mname,Mname);
  mh.mrecs[0].mptr  = header_current_pos+mhsize;
  mh.mrecs[0].msize = msize;
  mh.mrecs[0].ksize = msize;
  mh.mrecs[0].type  = Type;
  mh.mrecs[0].nr    = nr;
  mh.mrecs[0].nc    = nc;

  mwriteHeader(fp);
}

void write_newHeader(char *Mname,Int nr,Int nc,char Type,Int msize,FILE *fp)
{ Int i,mhsize,p1;

  mhsize = sizeof(struct mheader);

  mh.next   = 0;
  for(i=0; i<Nmrecs; i++){
    mh.mrecs[i].type     = 0;
    mh.mrecs[i].nr       = 0;
    mh.mrecs[i].nc       = 0;
    strcpy(mh.mrecs[i].Mname,mrec_blank);
    mh.mrecs[i].Mname[0] = 0;
    mh.mrecs[i].mptr     = 0;
    mh.mrecs[i].msize    = 0;
    mh.mrecs[i].ksize    = 0;
  }

  p1 = ftell(fp);
  fwrite("aftermath",1,NMAGIC,fp);
  mPuti(&Nmrecs,fp);
  mPuti(&Nmstr ,fp);
/*  if(!p1) header_first_pos = ftell(fp); */
  header_current_pos = ftell(fp);

  strcpy(mh.mrecs[0].Mname,Mname);
  mh.mrecs[0].mptr  = header_current_pos+mhsize;
  mh.mrecs[0].msize = msize;
  mh.mrecs[0].ksize = msize;
  mh.mrecs[0].type  = Type;
  mh.mrecs[0].nr    = nr;
  mh.mrecs[0].nc    = nc;

  mwriteHeader(fp);
}

Int get_imatrix(FILE *fp,Int msize,char *Mname)
{ Long pos;
  Int  mhsize,i,j,k;
  int  done,found,jnext;
  int  iblock,jblock,inext;

  mhsize = sizeof(struct mheader);

  /***  Get the first header  ***/

  header_current_pos = header_first_pos;
  fseek(fp,header_current_pos,0);
  mreadHeader(fp);

  /***  Look for the matrix name in the file  ***/

  jnext   = -1;
  iblock  =  0;
  j       =  0;
  k       =  0;
  done    =  0;

  found = !strcmp(mh.mrecs[0].Mname,Mname);
  while(!done && !found && (k<Nmrecs)){
     j++;
     k++;
     if(k==Nmrecs){
        if(mh.next < 0){
           printf("get_imatrix - pointer to next block is negative. Stopping.\n");
           exit(0);
        }
        if(j>MAX_MFILE){
           printf("Runaway loop in get_imatrix\n");
           exit(0);
        }
        if(mh.next){
           header_current_pos = mh.next;
           fseek(fp,header_current_pos,0);
           mreadHeader(fp);
           iblock++;
           k = 0;
           found = !strcmp(mh.mrecs[k].Mname,Mname);  /* check size ??????? */
           if(!strcmp(mh.mrecs[k].Mname,"") && (msize<=mh.mrecs[k].ksize)){
              jblock = iblock;
              jnext  = k;
           }
/**************************************************************
 This section needs some work. When coming in with a new list
 with a name that is already in the database, and it is larger.
 **************************************************************/
           else if(found && (msize>mh.mrecs[k].ksize)){
              strcpy(mh.mrecs[k].Mname,"");
              mh.mrecs[k].nr    = 0;
              mh.mrecs[k].nc    = 0;
              mh.mrecs[k].msize = 0;
              found = 0;
              pos = ftell(fp);
              fseek(fp,header_current_pos,0);
              mwriteHeader(fp);
              fseek(fp,pos,0);
              found = 0;
           }
           if(mh.mrecs[k].ksize == 0) done = 1;
        }
        else{
           k = -1;
           done = 1;
        }
     }
     else{
        found = !strcmp(mh.mrecs[k].Mname,Mname);
        if(found && (msize<=mh.mrecs[k].ksize)){
           jblock = iblock;
           jnext  = k;
        }
        else if(found && (msize>mh.mrecs[k].ksize)){
           strcpy(mh.mrecs[k].Mname,"");
           mh.mrecs[k].nr    = 0;
           mh.mrecs[k].nc    = 0;
           mh.mrecs[k].msize = 0;
           found = 0;
           pos = ftell(fp);
           fseek(fp,header_current_pos,0);
           mwriteHeader(fp);
           fseek(fp,pos,0);
           found = 0;
        }
        if(mh.mrecs[k].ksize == 0) done = 1;
     }
  }

  if(!found){
     if(jnext >= 0){

  /***  If a space of sufficient size was found earlier, then use it  ***/

        iblock = 0;
        for(i=0; i<=jblock; i++){
           fseek(fp,iblock,0);
           mreadHeader(fp);
           iblock = mh.next;
        }
        k = jnext;
        strcpy(mh.mrecs[k].Mname,Mname);
        found = 1;
     }
     else{

  /***  Look for the next matrix space  ***/

        k = 0;
        while((k<Nmrecs)&&((mh.mrecs[k].mptr!=0)||(mh.mrecs[k].ksize!=0))) k++;
        if(k<Nmrecs){
           pos = ftell(fp);
           fseek(fp,0,2);
           mh_next = (Int)ftell(fp);
           fseek(fp,pos,0);

           strcpy(mh.mrecs[k].Mname,Mname);
           mh.mrecs[k].ksize = msize;
           mh.mrecs[k].mptr  = mh_next;
        }
        else{
           fseek(fp,0,2);
           mh.next = mh_next = (Int)ftell(fp);
           fseek(fp,header_current_pos,0);
           mwriteHeader(fp);
           fseek(fp,mh_next,0);
           header_current_pos = mh_next;
           write_nextHeader(Mname,1,msize/4,'m',msize,fp);

           fseek(fp,0,2);
           mh_next = (Int)ftell(fp);
           k = 0;
           strcpy(mh.mrecs[k].Mname,Mname);
           mh.mrecs[k].ksize = msize;
           mh.mrecs[k].mptr  = mh_next;
        }
     }
  }
  return(k);
}

/*------------------
  Aftermath commands
  ------------------*/

/*h#f*/ void m_mlist()
/*h# List the contents of an 'm' matrix file.
  h#
  h# Example:  "x.dat" mlist */
{ Int mhsize,i,j,k;
  int  done,found,jnext;
  int  iblock,jblock,inext;
  char Magic[KSTR+1],Fname[KSTR+1],ctype;
  FILE *fp;

  mhsize = sizeof(struct mheader);

  get(Fname); pop(); /*h#i(string:Fname)*/

  if((fp=fopen(Fname,"rb"))==NULL){
    sprintf(SP,"Unable to open m-file (%s).",Fname); printm(SP);
    dostop();
    return;
  }

/*--------------------
  Get the first header
  --------------------*/

  fread(Magic,1,NMAGIC,fp);
  mGeti(&Nmrecs,fp);
  mGeti(&Nmstr ,fp);

  header_current_pos = header_first_pos;

  mreadHeader(fp);

/*------------------------------------
  Look for the matrix name in the file
  ------------------------------------*/

  iblock  =  0;
  j       =  0;
  k       =  1;
  done = (mh.mrecs[0].ksize == 0);

  while((done==0) && (j<=Nmrecs)){
     if(j==Nmrecs){
       header_current_pos = mh.next;
       if(mh.next){
          fseek(fp,header_current_pos,0);
          mreadHeader(fp);
          j = 0;
       }
       else{
          done = 1;
       }
     }

     if(k>MAX_MFILE){
        printf("Runaway loop in mlist.\n");
        exit(0);
     }

     if(!done) done = (mh.mrecs[j].ksize==0);

     if(!done){
        ctype = mh.mrecs[j].type;

        if(strcmp(mh.mrecs[j].Mname,"")){
           printf("%5d: %6d %6d %8d %c %s\n",
                   k,
                   mh.mrecs[j].nr   ,
                   mh.mrecs[j].nc   ,
                   mh.mrecs[j].ksize,
                   ctype            ,
                   mh.mrecs[j].Mname);
        }
        else{
           printf("%5d:               %8d\n",
                   k,
                   mh.mrecs[j].ksize);
        }

        j++;
        k++;
        if(j<Nmrecs) done = (mh.mrecs[j].ksize==0);
     }
  }
  fclose(fp); fp=NULL;
}

/*h#f*/ void m_mread()
/*h# Read a matrix from an 'm' matrix file.
  h#
  h# Example:  "x.dat" mwrited */
{ OMatrixP  m;
  DoubleP  dp;
  Int     i,nr,nc,n,zero,ksize;
  int      ws;
  Int     nr1,nc1;
  char     mname[KSTR+1];
  double   xo,dx;
  FILE    *fp;
  char     Fname[KSTR+1],Mname[KSTR+1],Magic[KSTR+1];
  Long     position,position1,position2;
  int      ifnew;
  int      found,inext;
  Int     mhsize,k;

printf("m_mread-1\n");

  if (AssertItem(0,1,domatrix)) StackError("matrix","mread");
  if (AssertItem(1,1,dostr))    StackError("matrix","mread");
  if (AssertItem(2,1,dostr))    StackError("matrix","mread");

  get(&m);    pop(); /*h#i(matrix:m)    */
  get(Mname); pop(); /*h#i(string:Mname)*/
  get(Fname); pop(); /*h#i(string:Fname)*/

  dp    = m->data;
  xo    = 0.0;
  dx    = 1.0;
  nr    = m->nr;
  nc    = m->nc;
  n     = nr*nc;

  mhsize = sizeof(struct mheader);

  fp    = fopen(Fname,"rb");
  ifnew = (fp==NULL);

  if(ifnew){
    sprintf(SP,"Unable to open m-file (%s).",Fname); printm(SP);
    dostop();
    fclose(fp); fp=NULL;
    return;
  }

  fread(Magic,1,NMAGIC,fp);
  mGeti(&Nmrecs,fp);
  mGeti(&Nmstr ,fp);

  if((k=get_imatrix(fp,0,Mname))>=0){
     m->nr = nr = mh.mrecs[k].nr;
     m->nc = nc = mh.mrecs[k].nc;
     fseek(fp,mh.mrecs[k].mptr,0);
     if(mh.mrecs[k].type=='W'){ mDread(dp,sizeof(double),nr*nc,fp); }
     else                     { mFread(dp,sizeof(float), nr*nc,fp); }
     fclose(fp); fp=NULL;
  }
  else{
    sprintf(SP,"Unable to find matrix (%s).",Mname); printm(SP);
    fclose(fp); fp=NULL;
    dostop();
    return;
  }

  Result(doomatrix,m); /* h#=(matrix:m)*/
}

/*h#f*/ void m_omread()
/*h# Read a matrix from a 'w' matrix file.
  h#
  h# Example:  "x.dat" mwrited */
{ OMatrixP  m;
  DoubleP  dp;
  Int     i,nr,nc,n,zero,ksize;
  int      ws;
  Int     nr1,nc1;
  char     mname[KSTR+1];
  double   xo,dx;
  FILE    *fp;
  char     Fname[KSTR+1],Mname[KSTR+1],Magic[KSTR+1];
  Long     position,position1,position2;
  int      ifnew;
  int      found,inext;
  Int     mhsize,k;

printf("m_omread-1\n");

  if (AssertItem(0,1,doomatrix)) StackError("omatrix","mread");
  if (AssertItem(1,1,dostr))     StackError("omatrix","mread");
  if (AssertItem(2,1,dostr))     StackError("omatrix","mread");

  get(&m);    pop(); /*h#i(matrix:m)    */
  get(Mname); pop(); /*h#i(string:Mname)*/
  get(Fname); pop(); /*h#i(string:Fname)*/

  dp    = m->data;
  xo    = 0.0;
  dx    = 1.0;
  nr    = m->nr;
  nc    = m->nc;
  n     = nr*nc;

  mhsize = sizeof(struct mheader);

  fp    = fopen(Fname,"rb");
  ifnew = (fp==NULL);

  if(ifnew){
    sprintf(SP,"Unable to open m-file (%s).",Fname); printm(SP);
    dostop();
    fclose(fp); fp=NULL;
    return;
  }

  fread(Magic,1,NMAGIC,fp);
  mGeti(&Nmrecs,fp);
  mGeti(&Nmstr ,fp);

  if((k=get_imatrix(fp,0,Mname))>=0){
     m->nr = nr = mh.mrecs[k].nr;
     m->nc = nc = mh.mrecs[k].nc;
     fseek(fp,mh.mrecs[k].mptr,0);
     if(mh.mrecs[k].type=='W'){ mDread(dp,sizeof(double),nr*nc,fp); }
     else                     { mFread(dp,sizeof(float), nr*nc,fp); }
     fclose(fp); fp=NULL;
  }
  else{
    sprintf(SP,"Unable to find matrix (%s).",Mname); printm(SP);
    fclose(fp); fp=NULL;
    dostop();
    return;
  }

  Result(doomatrix,m); /* h#=(matrix:m)*/
}

/*h#f*/ void m_vread()
/*h# Read a vector from an 'm' matrix file.
  h#
  h# Example:  "x.dat" "name" v mread */
{ VectorP  v;
  DoubleP  dpx,dpy;
  Int     i,nr,nc,n,zero,ksize;
  int      ws;
  Int     nr1,nc1;
  char     mname[KSTR+1];
  double   xo,dx;
  FILE    *fp;
  char     Fname[KSTR+1],Mname[KSTR+1],Magic[KSTR+1];
  Long     position,position1,position2;
  int      ifnew;
  int      found,inext;
  Int     mhsize,k;

  if (AssertItem(0,1,dovector)) StackError("vector","mread");
  if (AssertItem(1,1,dostr))    StackError("signal","mread");
  if (AssertItem(2,1,dostr))    StackError("signal","mread");

  get(&v);    pop(); /*h#i(vector:v)    */
  get(Mname); pop(); /*h#i(string:Mname)*/
  get(Fname); pop(); /*h#i(string:Fname)*/

  dpx   = v->x;
  dpy   = v->y;
  n     = v->np;

  mhsize = sizeof(struct mheader);

  fp    = fopen(Fname,"rb");
  ifnew = (fp==NULL);

  if(ifnew){
    sprintf(SP,"Unable to open m-file (%s).",Fname); printm(SP);
    dostop();
    fclose(fp); fp=NULL;
    return;
  }

  fread(Magic,1,NMAGIC,fp);
  mGeti(&Nmrecs,fp);
  mGeti(&Nmstr ,fp);

  if((k=get_imatrix(fp,0,Mname))>=0){
     v->np = n = mh.mrecs[k].nr;
     fseek(fp,mh.mrecs[k].mptr,0);
     if(mh.mrecs[k].type=='V'){ mDread(dpx,sizeof(double),n,fp); mDread(dpy,sizeof(double),n,fp); }
     else                     { mFread(dpx,sizeof(float), n,fp); mFread(dpy,sizeof(float),n,fp); }
     fclose(fp); fp=NULL;
  }
  else{
    sprintf(SP,"Unable to find signal (%s).",Mname); printm(SP);
    fclose(fp);
    dostop();
    return;
  }

  Result(dovector,v); /* h#=(vector:v)*/
}

/*h#f*/ void m_xread()
/*h# Read a signal from an 'm' matrix file.
  h#
  h# Example:  "x.dat" "name" x mread */
{ SignalP  x;
  DoubleP  dp;
  Int     i,nr,nc,n,zero,ksize;
  int      ws;
  Int     nr1,nc1;
  char     mname[KSTR+1];
  double   xo,dx;
  FILE    *fp;
  char     Fname[KSTR+1],Mname[KSTR+1],Magic[KSTR+1];
  Long     position,position1,position2;
  int      ifnew;
  int      found,inext;
  Int     mhsize,k;

  if (AssertItem(0,1,dosignal)) StackError("signal","mread");
  if (AssertItem(1,1,dostr))    StackError("signal","mread");
  if (AssertItem(2,1,dostr))    StackError("signal","mread");

  get(&x);    pop(); /*h#i(signal:x)    */
  get(Mname); pop(); /*h#i(string:Mname)*/
  get(Fname); pop(); /*h#i(string:Fname)*/

  dp    = x->data;
  xo    = 0.0;
  dx    = 1.0;
  n     = x->np;

  mhsize = sizeof(struct mheader);

  fp    = fopen(Fname,"rb");
  ifnew = (fp==NULL);

  if(ifnew){
    sprintf(SP,"Unable to open m-file (%s).",Fname); printm(SP);
    dostop();
    fclose(fp); fp=NULL;
    return;
  }

  fread(Magic,1,NMAGIC,fp);
  mGeti(&Nmrecs,fp);
  mGeti(&Nmstr ,fp);

  if((k=get_imatrix(fp,0,Mname))>=0){
     x->np = n = mh.mrecs[k].nr;
     fseek(fp,mh.mrecs[k].mptr,0);
     mDread(&(x->t1),sizeof(double),1,fp);
     mDread(&(x->dt),sizeof(double),1,fp);
     if(mh.mrecs[k].type=='S'){ mDread(dp,sizeof(double),n,fp); }
     else                     { mFread(dp,sizeof(float), n,fp); }
     fclose(fp);
  }
  else{
    sprintf(SP,"Unable to find signal (%s).",Mname); printm(SP);
    fclose(fp);
    dostop();
    return;
  }

  Result(dosignal,x); /* h#=(signal:x)*/
}

/*h#f*/ void m_mwritedm()
/*h# Write a matrix to an 'm' matrix file as doubles.
  h#
  h# Example:  "x.dat" mwrited */
{ MatrixP  m;
  DoubleP  dp;
  double   t1,dt;
  Int     i,nr,nc,n;
  FILE    *fp;
  char     Fname[KSTR+1],Mname[KSTR+1],Magic[KSTR+1];
  int      ifnew;
  int      found,inext;
  Int     mhsize,k;

  if (AssertItem(0,1,domatrix)) StackError("matrix","mwrited");
  if (AssertItem(1,1,dostr))    StackError("matrix","mwrited");
  if (AssertItem(2,1,dostr))    StackError("matrix","mwrited");

  get(&m);    pop(); /*h#i(matrix:m)    */
  get(Mname); pop(); /*h#i(string:Mname)*/
  get(Fname); pop(); /*h#i(string:Fname)*/

  dp    = m->data;
  nr    = m->nr;
  nc    = m->nc;
  t1    = m->t1;
  dt    = m->dt;
  n     = nr*nc;

  mhsize = sizeof(struct mheader);

  fp    = fopen(Fname,"rb+");
  ifnew = (fp==NULL);

  if(ifnew){
     fp = fopen(Fname,"wb");
     write_newHeader(Mname,nr,nc,'M',sizeof(double)*(nr*nc+2),fp);
     mDwrite(&t1,sizeof(double),1,fp);
     mDwrite(&dt,sizeof(double),1,fp);
     mDwrite(dp,sizeof(double),nr*nc,fp);
     fclose(fp); fp=NULL;
     return;
  }

  fread(Magic,1,NMAGIC,fp);
  mGeti(&Nmrecs,fp);
  mGeti(&Nmstr ,fp);

  if((k=get_imatrix(fp,n*sizeof(double),Mname))>=0){

     mh.mrecs[k].msize = sizeof(double)*(nr*nc+2);
     mh.mrecs[k].type  = 'M';
     mh.mrecs[k].nr    = nr;
     mh.mrecs[k].nc    = nc;

     fseek(fp,header_current_pos,0);
     mwriteHeader(fp);

     fseek(fp,mh.mrecs[k].mptr,0);
     mDwrite(&t1,sizeof(double),1,fp);
     mDwrite(&dt,sizeof(double),1,fp);
     mDwrite(dp,sizeof(double),nr*nc,fp);
  }
  fclose(fp); fp=NULL;
  Result(domatrix,m); /* h#=(matrix:m)*/

}

/*h#f*/ void m_mwritedom()
/*h# Write a matrix to an 'm' matrix file as doubles.
  h#
  h# Example:  "x.dat" mwrited */
{ OMatrixP  m;
  DoubleP  dp;
  Int     i,nr,nc,n;
  FILE    *fp;
  char     Fname[KSTR+1],Mname[KSTR+1],Magic[KSTR+1];
  int      ifnew;
  int      found,inext;
  Int     mhsize,k;

  if (AssertItem(0,1,doomatrix)) StackError("omatrix","mwrited");
  if (AssertItem(1,1,dostr))     StackError("omatrix","mwrited");
  if (AssertItem(2,1,dostr))     StackError("omatrix","mwrited");

  get(&m);    pop(); /*h#i(matrix:m)    */
  get(Mname); pop(); /*h#i(string:Mname)*/
  get(Fname); pop(); /*h#i(string:Fname)*/

  dp    = m->data;
  nr    = m->nr;
  nc    = m->nc;
  n     = nr*nc;

  mhsize = sizeof(struct mheader);

  fp    = fopen(Fname,"rb+");
  ifnew = (fp==NULL);

  if(ifnew){
     fp = fopen(Fname,"wb");
     write_newHeader(Mname,nr,nc,'W',nr*nc*8,fp);
     mDwrite(dp,sizeof(double),nr*nc,fp);
     fclose(fp); fp=NULL;
     return;
  }

  fread(Magic,1,NMAGIC,fp);
  mGeti(&Nmrecs,fp);
  mGeti(&Nmstr ,fp);

  if((k=get_imatrix(fp,n*sizeof(double),Mname))>=0){

     mh.mrecs[k].msize = sizeof(double)*nr*nc;
     mh.mrecs[k].type  = 'W';
     mh.mrecs[k].nr    = nr;
     mh.mrecs[k].nc    = nc;

     fseek(fp,header_current_pos,0);
     mwriteHeader(fp);

     fseek(fp,mh.mrecs[k].mptr,0);
     mDwrite(dp,sizeof(double),nr*nc,fp);
  }
  fclose(fp); fp=NULL;
  Result(doomatrix,m); /* h#=(matrix:m)*/

}

/*h#f*/ void m_mwritefm()
/*h# Write a matrix to an 'm' matrix file as floats.
  h#
  h# Example:  "x.dat" mwritef */
{ MatrixP  m;
  DoubleP  dp;
  double   t1,dt;
  Int     i,nr,nc,n;
  FILE    *fp;
  char     Fname[KSTR+1],Mname[KSTR+1],Magic[KSTR+1];
  int      ifnew;
  int      found,inext;
  Int     mhsize,k;

  if (AssertItem(0,1,domatrix)) StackError("matrix","mwritef");
  if (AssertItem(1,1,dostr))    StackError("matrix","mwritef");
  if (AssertItem(2,1,dostr))    StackError("matrix","mwritef");

  get(&m);    pop(); /*h#i(matrix:m)    */
  get(Mname); pop(); /*h#i(string:Mname)*/
  get(Fname); pop(); /*h#i(string:Fname)*/

  dp    = m->data;
  nr    = m->nr;
  nc    = m->nc;
  t1    = m->t1;
  dt    = m->dt;
  n     = nr*nc;

  mhsize = sizeof(struct mheader);

  fp    = fopen(Fname,"rb+");
  ifnew = (fp==NULL);

  if(ifnew){
     fp = fopen(Fname,"wb");
     write_newHeader(Mname,nr,nc,'m',nr*nc*4,fp);
     mFwrite(&t1,sizeof(float),1,fp);
     mFwrite(&dt,sizeof(float),1,fp);
     mFwrite(dp,sizeof(float),nr*nc,fp);
     fclose(fp); fp=NULL;
     return;
  }

  fread(Magic,1,NMAGIC,fp);
  mGeti(&Nmrecs,fp);
  mGeti(&Nmstr ,fp);

  if((k=get_imatrix(fp,n*sizeof(float),Mname))>=0){

     mh.mrecs[k].msize = sizeof(float)*(nr*nc+2);
     mh.mrecs[k].type  = 'm';
     mh.mrecs[k].nr    = nr;
     mh.mrecs[k].nc    = nc;

     fseek(fp,header_current_pos,0);
     mwriteHeader(fp);

     fseek(fp,mh.mrecs[k].mptr,0);
     mFwrite(&t1,sizeof(float),1,fp);
     mFwrite(&dt,sizeof(float),1,fp);
     mFwrite(dp,sizeof(float),nr*nc,fp);
  }
  fclose(fp); fp=NULL;
  Result(doomatrix,m); /* h#=(matrix:m)*/

}

/*h#f*/ void m_mwritefom()
/*h# Write a matrix to an 'm' matrix file as floats.
  h#
  h# Example:  "x.dat" mwritef */
{ OMatrixP  m;
  DoubleP  dp;
  Int     i,nr,nc,n;
  FILE    *fp;
  char     Fname[KSTR+1],Mname[KSTR+1],Magic[KSTR+1];
  int      ifnew;
  int      found,inext;
  Int     mhsize,k;

  if (AssertItem(0,1,doomatrix)) StackError("omatrix","mwritef");
  if (AssertItem(1,1,dostr))     StackError("omatrix","mwritef");
  if (AssertItem(2,1,dostr))     StackError("omatrix","mwritef");

  get(&m);    pop(); /*h#i(matrix:m)    */
  get(Mname); pop(); /*h#i(string:Mname)*/
  get(Fname); pop(); /*h#i(string:Fname)*/

  dp    = m->data;
  nr    = m->nr;
  nc    = m->nc;
  n     = nr*nc;

  mhsize = sizeof(struct mheader);

  fp    = fopen(Fname,"rb+");
  ifnew = (fp==NULL);

  if(ifnew){
     fp = fopen(Fname,"wb");
     write_newHeader(Mname,nr,nc,'w',nr*nc*4,fp);
     mFwrite(dp,sizeof(float),nr*nc,fp);
     fclose(fp); fp=NULL;
     return;
  }

  fread(Magic,1,NMAGIC,fp);
  mGeti(&Nmrecs,fp);
  mGeti(&Nmstr ,fp);

  if((k=get_imatrix(fp,n*sizeof(float),Mname))>=0){

     mh.mrecs[k].msize = sizeof(float)*nr*nc;
     mh.mrecs[k].type  = 'w';
     mh.mrecs[k].nr    = nr;
     mh.mrecs[k].nc    = nc;

     fseek(fp,header_current_pos,0);
     mwriteHeader(fp);

     fseek(fp,mh.mrecs[k].mptr,0);
     mFwrite(dp,sizeof(float),nr*nc,fp);
  }
  fclose(fp); fp=NULL;
  Result(doomatrix,m); /* h#=(matrix:m)*/

}

/*h#f*/ void m_mwritefx()
/*h# Write a signal to an 'm' matrix file as floats.
  h#
  h# Example:  "x.dat" "name" x mwritef */
{ SignalP  x;
  DoubleP  dp;
  Int     i,nr,nc,n;
  FILE    *fp;
  char     Fname[KSTR+1],Mname[KSTR+1],Magic[KSTR+1];
  int      ifnew;
  int      found,inext;
  Int     mhsize,k;

  if (AssertItem(0,1,dosignal)) StackError("signal","mwritef");
  if (AssertItem(1,1,dostr))    StackError("signal","mwritef");
  if (AssertItem(2,1,dostr))    StackError("signal","mwritef");

  get(&x);    pop(); /*h#i(signal:x)    */
  get(Mname); pop(); /*h#i(string:Mname)*/
  get(Fname); pop(); /*h#i(string:Fname)*/

  dp    = x->data;
  n     = x->np;

  mhsize = sizeof(struct mheader);

  fp    = fopen(Fname,"rb+");
  ifnew = (fp==NULL);

  if(ifnew){
     fp = fopen(Fname,"wb");
     write_newHeader(Mname,n,1,'s',n*4 + 2*sizeof(double),fp);
     mDwrite(&(x->t1),sizeof(double),1,fp);
     mDwrite(&(x->dt),sizeof(double),1,fp);
     mFwrite(dp,sizeof(float),n,fp);
     fclose(fp); fp=NULL;
     return;
  }

  fread(Magic,1,NMAGIC,fp);
  mGeti(&Nmrecs,fp);
  mGeti(&Nmstr ,fp);

  if((k=get_imatrix(fp,n*sizeof(float)+2*sizeof(double),Mname))>=0){

     mh.mrecs[k].msize = sizeof(float)*nr*nc;
     mh.mrecs[k].type  = 's';
     mh.mrecs[k].nr    = n;
     mh.mrecs[k].nc    = 1;

     fseek(fp,header_current_pos,0);
     mwriteHeader(fp);

     fseek(fp,mh.mrecs[k].mptr,0);
     mDwrite(&(x->t1),sizeof(double),1,fp);
     mDwrite(&(x->dt),sizeof(double),1,fp);
     mFwrite(dp,sizeof(float),n,fp);
  }
  fclose(fp);
  Result(dosignal,x); /* h#=(signal:m)*/

}

/*h#f*/ void m_mwritedx()
/*h# Write a signal to an 'm' matrix file as doubles.
  h#
  h# Example:  "x.dat" "name" x mwrited */
{ SignalP  x;
  DoubleP  dp;
  Int     i,nr,nc,n;
  FILE    *fp;
  char     Fname[KSTR+1],Mname[KSTR+1],Magic[KSTR+1];
  int      ifnew;
  int      found,inext;
  Int     mhsize,k;

  if (AssertItem(0,1,dosignal)) StackError("signal","mwrited");
  if (AssertItem(1,1,dostr))    StackError("signal","mwrited");
  if (AssertItem(2,1,dostr))    StackError("signal","mwrited");

  get(&x);    pop(); /*h#i(signal:x)    */
  get(Mname); pop(); /*h#i(string:Mname)*/
  get(Fname); pop(); /*h#i(string:Fname)*/

  dp    = x->data;
  n     = x->np;

  mhsize = sizeof(struct mheader);

  fp    = fopen(Fname,"rb+");
  ifnew = (fp==NULL);

  if(ifnew){
     fp = fopen(Fname,"wb");
     write_newHeader(Mname,n,1,'S',n*sizeof(double) + 2*sizeof(double),fp);
     mDwrite(&(x->t1),sizeof(double),1,fp);
     mDwrite(&(x->dt),sizeof(double),1,fp);
     mDwrite(dp,sizeof(double),n,fp);
     fclose(fp); fp=NULL;
     return;
  }

  fread(Magic,1,NMAGIC,fp);
  mGeti(&Nmrecs,fp);
  mGeti(&Nmstr ,fp);

  if((k=get_imatrix(fp,n*sizeof(float)+2*sizeof(double),Mname))>=0){

     mh.mrecs[k].msize = sizeof(float)*nr*nc;
     mh.mrecs[k].type  = 'S';
     mh.mrecs[k].nr    = n;
     mh.mrecs[k].nc    = 1;

     fseek(fp,header_current_pos,0);
     mwriteHeader(fp);

     fseek(fp,mh.mrecs[k].mptr,0);
     mDwrite(&(x->t1),sizeof(double),1,fp);
     mDwrite(&(x->dt),sizeof(double),1,fp);
     mDwrite(dp,sizeof(double),n,fp);
  }
  fclose(fp);
  Result(dosignal,x); /* h#=(signal:m)*/

}

/*h#f*/ void m_mwritefv()
/*h# Write a vector to an 'm' matrix file as floats.
  h#
  h# Example:  "x.dat" "name" x mwritef */
{ VectorP  v;
  DoubleP  dpx,dpy;
  Int     i,nr,nc,n;
  FILE    *fp;
  char     Fname[KSTR+1],Mname[KSTR+1],Magic[KSTR+1];
  int      ifnew;
  int      found,inext;
  Int     mhsize,k;

  if (AssertItem(0,1,dovector)) StackError("vector","mwritef");
  if (AssertItem(1,1,dostr))    StackError("vector","mwritef");
  if (AssertItem(2,1,dostr))    StackError("vector","mwritef");

  get(&v);    pop(); /*h#i(vector:v)    */
  get(Mname); pop(); /*h#i(string:Mname)*/
  get(Fname); pop(); /*h#i(string:Fname)*/

  dpx   = v->x;
  dpy   = v->y;
  n     = v->np;

  mhsize = sizeof(struct mheader);

  fp    = fopen(Fname,"rb+");
  ifnew = (fp==NULL);

  if(ifnew){
     fp = fopen(Fname,"wb");
     write_newHeader(Mname,n,1,'v',n*sizeof(float)*2,fp);
     mFwrite(dpx,sizeof(float),n,fp);
     mFwrite(dpy,sizeof(float),n,fp);
     fclose(fp); fp=NULL;
     return;
  }

  fread(Magic,1,NMAGIC,fp);
  mGeti(&Nmrecs,fp);
  mGeti(&Nmstr ,fp);

  if((k=get_imatrix(fp,n*sizeof(float)*2,Mname))>=0){

     mh.mrecs[k].msize = sizeof(float)*n*2;
     mh.mrecs[k].type  = 'v';
     mh.mrecs[k].nr    = n;
     mh.mrecs[k].nc    = 1;

     fseek(fp,header_current_pos,0);
     mwriteHeader(fp);

     fseek(fp,mh.mrecs[k].mptr,0);
     mFwrite(dpx,sizeof(float),n,fp);
     mFwrite(dpy,sizeof(float),n,fp);
  }
  fclose(fp);
  Result(dovector,v); /* h#=(vector:v)*/

}

/*h#f*/ void m_mwritedv()
/*h# Write a vector to an 'm' matrix file as doubles.
  h#
  h# Example:  "x.dat" "name" v mwritef */
{ VectorP  v;
  DoubleP  dpx,dpy;
  Int     i,nr,nc,n;
  FILE    *fp;
  char     Fname[KSTR+1],Mname[KSTR+1],Magic[KSTR+1];
  int      ifnew;
  int      found,inext;
  Int     mhsize,k;

  if (AssertItem(0,1,dovector)) StackError("vector","mwritef");
  if (AssertItem(1,1,dostr))    StackError("vector","mwritef");
  if (AssertItem(2,1,dostr))    StackError("vector","mwritef");

  get(&v);    pop(); /*h#i(vector:v)    */
  get(Mname); pop(); /*h#i(string:Mname)*/
  get(Fname); pop(); /*h#i(string:Fname)*/

  dpx   = v->x;
  dpy   = v->y;
  n     = v->np;

  mhsize = sizeof(struct mheader);

  fp    = fopen(Fname,"rb+");
  ifnew = (fp==NULL);

  if(ifnew){
     fp = fopen(Fname,"wb");
     write_newHeader(Mname,n,1,'V',n*sizeof(double)*2,fp);
     mDwrite(dpx,sizeof(double),n,fp);
     mDwrite(dpy,sizeof(double),n,fp);
     fclose(fp); fp=NULL;
     return;
  }

  fread(Magic,1,NMAGIC,fp);
  mGeti(&Nmrecs,fp);
  mGeti(&Nmstr ,fp);

  if((k=get_imatrix(fp,n*sizeof(double)*2,Mname))>=0){

     mh.mrecs[k].msize = sizeof(double)*n*2;
     mh.mrecs[k].type  = 'V';
     mh.mrecs[k].nr    = n;
     mh.mrecs[k].nc    = 1;

     fseek(fp,header_current_pos,0);
     mwriteHeader(fp);

     fseek(fp,mh.mrecs[k].mptr,0);
     mDwrite(dpx,sizeof(double),n,fp);
     mDwrite(dpy,sizeof(double),n,fp);
  }
  fclose(fp);
  Result(dovector,v); /* h#=(vector:v)*/

}

/************************************************************/

/*h#f*/ void m_mheader()
/*h# This command is waiting for further documentation.*/
{ ListP    L,Lmain,Lold,L1;
  Int     i,j,nr,nc,n,zero,ksize;
  int      ws;
  Int     nr1,nc1;
  char     mname[KSTR+1];
  double   xo,dx;
  FILE    *fp;
  char     Fname[KSTR+1],Mname[KSTR+1];
  int      ifnew;
  int      found,inext;
  Int     mhsize,k,lp;
  int      Lsize,Dsize,Isize,IIsize,Bsize;
  char     c,clast;
  char     s[KSTR];
  Int     cl;
  char     Magic[KSTR+1],ctype;
  int      iblock,jblock;
  int      done;
  Int      iint;
  Long     ilong;

  Lsize  = sizeof(struct list);
  Dsize  = sizeof(double);
  Isize  = sizeof(Int);
  IIsize = sizeof(Long);
  Bsize  = 1;

/*******************************************************/

  mhsize = sizeof(struct mheader);

  get(Fname); pop(); /*h#i(string:Fname)*/

  if((fp=fopen(Fname,"rb"))==NULL){
    sprintf(SP,"Unable to open m-file (%s).",Fname); printm(SP);
    dostop();
    return;
  }

/*--------------------
  Get the first header
  --------------------*/

  fread(Magic,1,NMAGIC,fp);
  mGeti(&Nmrecs,fp);
  mGeti(&Nmstr ,fp);

  header_current_pos = header_first_pos;

  mreadHeader(fp);

/*------------------------------------
  Look for the matrix name in the file
  ------------------------------------*/

  iblock  =  0;
  j       =  0;
  k       =  1;
  done = (mh.mrecs[0].ksize == 0);

  lp = 0;

  Lmain      = (struct list *)(malloc(Lsize));
  Lmain->c   = NULL;
  Lmain->d   = NULL;
  Lmain->n   = NULL;
  LOLD[lp++] = Lmain;
  Lold       = Lmain;

  while((done==0) && (j<=Nmrecs)){

     if(k>MAX_MFILE){
        printf("Runaway loop in mlist.\n");
        exit(0);
     }

     if(j==Nmrecs){
       header_current_pos = mh.next;
       if(mh.next){
          fseek(fp,header_current_pos,0);
          mreadHeader(fp);
          j = 0;
       }
       else{
          done = 1;
       }
     }

     if(!done) done = (mh.mrecs[j].ksize==0);

     if(!done){
        if(strcmp(mh.mrecs[j].Mname,"")){
           ctype = mh.mrecs[j].type;

           /*--- [ ------------------------------------*/
           L    = (struct list *)(malloc(Lsize));
           L->c = dooary;
           L->d = NULL;
           L->n = NULL;
           if(Lold->d == NULL) Lold->d = (ppointer *)L;
           Lold->n    = L;
           Lold       = L;  
           LOLD[lp++] = Lold;
           /*--- Mname --------------------------------*/
           strcpy(s,mh.mrecs[j].Mname);
           L = (struct list *)(malloc(Lsize));
           L->c = dostr;
           L->d = (ppointer *)(malloc(strlen(s)+1));
           L->n = NULL;
           strcpy((char*)(L->d),mh.mrecs[j].Mname);
           if(Lold->d == NULL) Lold->d = (ppointer *)L;
           Lold->n = L;
           Lold    = L;
           /*--- [ ------------------------------------*/
              L    = (struct list *)(malloc(Lsize));
              L->c = dooary;
              L->d = NULL;
              L->n = NULL;
              if(Lold->d == NULL) Lold->d = (ppointer *)L;
              Lold->n    = L;
              Lold       = L;  
              LOLD[lp++] = Lold;
           /*--- mptr ---------------------------------*/
              L     = (struct list *)(malloc(Lsize));
              L->c  = (MessageP)doint;
              L->d  = (ppointer *)(malloc(IIsize));
              L->n  = (ListP)NULL;
              ilong = (Long)mh.mrecs[j].mptr;
              memcpy(L->d,&ilong,IIsize);
              if(Lold->d == NULL) Lold->d = (ppointer *)L;
              Lold->n = L;
              Lold    = L;
           /*--- Mname --------------------------------*/
              sprintf(s,"%c",mh.mrecs[j].type);
              s[1] = '\0';
              L = (struct list *)(malloc(Lsize));
              L->c = dostr;
              L->d = (ppointer *)(malloc(strlen(s)+1));
              L->n = NULL;
              strcpy((char*)(L->d),s);
              if(Lold->d == NULL) Lold->d = (ppointer *)L;
              Lold->n = L;
              Lold    = L;
           /*--- nr -----------------------------------*/
              L    = (struct list *)(malloc(Lsize));
              L->c = doint;
              L->d = (ppointer *)(malloc(IIsize));
              L->n = NULL;
              ilong = (Long)mh.mrecs[j].nr;
              memcpy(L->d,&ilong,IIsize);
              if(Lold->d == NULL) Lold->d = (ppointer *)L;
              Lold->n = L;
              Lold    = L;
           /*--- nc -----------------------------------*/
              L    = (struct list *)(malloc(Lsize));
              L->c = doint;
              L->d = (ppointer *)(malloc(IIsize));
              L->n = NULL;
              ilong = (Long)mh.mrecs[j].nc;
              memcpy(L->d,&ilong,IIsize);
              if(Lold->d == NULL) Lold->d = (ppointer *)L;
              Lold->n = L;
              Lold    = L;
           /*--- ksize --------------------------------*/
              L    = (struct list *)(malloc(Lsize));
              L->c = doint;
              L->d = (ppointer *)(malloc(IIsize));
              L->n = NULL;
              ilong = (Long)mh.mrecs[j].ksize;
              memcpy(L->d,&ilong,IIsize);
              if(Lold->d == NULL) Lold->d = (ppointer *)L;
              Lold->n = L;
              Lold    = L;
           /*--- ] ------------------------------------*/
              Lold    = LOLD[--lp];
              Lold->n = NULL;
           /*--- ] ------------------------------------*/
           Lold    = LOLD[--lp];
           Lold->n = NULL;
           /*------------------------------------------*/
        }

        j++;
        k++;
        if(j<Nmrecs) done = (mh.mrecs[j].ksize==0);
     }
  }
  fclose(fp); fp=NULL;
  Resultp(dooary,Lmain->d); /*h#o(list:Lmain)*/
}
