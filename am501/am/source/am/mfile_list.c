/***************************************
 Copyright 2015, by Greg Lobser as an
 unpublished work. All rights reserved.
 ***************************************/

#include <stdio.h>
#include <sys/param.h>
#include <sys/types.h>
#include <ctype.h>
#include <stdlib.h>
// #include <malloc.h>
#include <math.h>
#include <string.h>
#include "errormsg.h"
#include "error.h"
#include "amtypes.h"
#include "global.h"
#include "ClassList.h"
#include "ClassMatrixP.h"
#include "ClassOMatrixP.h"
#include "ClassRoot.h"
#include "ClassSignal.h"
#include "ClassString.h"
#include "ClassVector.h"
#include "lex.h"
#include "mfile.h"
#include "mfile_list.h"
#include "am.h"

extern ListP *LOLD;

/*********************************************/

char mListnext(ListP *LL,FILE *fp)
{ char   c;
  Int    i,b;
  double r;
  char   s[KSTR];
  ListP  L,L1;

  L = *LL;

  if(L == NULL) return(0);

  if(L->c == doreal){
     memcpy(&r,L->d,sizeof(r));
     c = LISTREAL;
     mPutc(&c,fp);
     mPutd(&r,fp);
  }
  else if(L->c == doint    ){
     memcpy(&i,L->d,sizeof(i));
     c = LISTINT;
     mPutc(&c,fp);
     mPutl(&i,fp);
  }
  else if(L->c == dostr    ){
     strcpy(s,(char*)(L->d));
     c = LISTSTR;
     mPutc(&c,fp);
     mPuts(s,strlen(s),fp);
     c = '\n';
     mPutc(&c,fp);
  }
  else if(L->c == doname   ){
     strcpy(s,(char*)(L->d));
     c = LISTNAME;
     mPutc(&c,fp);
     mPuts(s,strlen(s),fp);
     c = '\n';
     mPutc(&c,fp);
  }
  else if(L->c == doboolean){
     memcpy(&b,L->d,sizeof(b));
     c = LISTBOOLEAN;
     mPutc(&c,fp);
     if(b) c=1; else c=0;
     mPutc(&c,fp);
  }
  else if(L->c == dooary   ){
     c = LISTOPEN;
     mPutc(&c,fp);
  }
  else if(L->c == doxary   ){
     c = LISTSTR;
     fencepush();
     (L->c->exc)(L->c,L->d,NULL);
     strcpy(s,(char*)(prn()));
     if(*s == '"'){
        strcpy(s,(char*)(prn()+1));
        s[strlen(s)-1] = '\0';
     }
     sp = fence();
     fencepop();
     mPutc(&c,fp);
     mPuts(s,strlen(s),fp);
     c = '\n';
     mPutc(&c,fp);
  }
  else if(L->c == NULL){ }
  else                      {
     c = -1;
     *LL = L->n;
     return(c);
  }

  if(L->c == dooary){ 
     L1 = (struct list *)L->d;
     if(L1 == NULL){
        L->n = NULL;
     }
     else{
        while((c=mListnext(&L1,fp))>0); 
        if(c<0) return(c);
     }
  }

  if(L->n == NULL) {
     c = LISTCLOSE;
     mPutc(&c,fp);
  }

  *LL = L->n;
  if(*LL == NULL) c=0; else c=1;
  return(c);
}

char mListSizenext(ListP *LL,LongP Size)
{ char c;
  Int   i,b;
  double r;
  char s[KSTR];
  ListP L,L1;
  Long   size;

  size = *Size;

  L = *LL;

  if(L == NULL){
     return(0);
  }

  if(L->c == doreal   ){
     c = LISTREAL;
     size++;
     size += sizeof(r);
  }
  else if(L->c == doint    ){
     c = LISTINT;
     size++;
     size += sizeof(i);
  }
  else if(L->c == dostr    ){
     c = LISTSTR;
     size++;
     size += strlen((char*)(L->d))+1;
  }
  else if(L->c == doname   ){
     c = LISTNAME;
     size++;
     size += strlen((char*)(L->d))+1;
  }
  else if(L->c == doboolean){
     c = LISTBOOLEAN;
     size += 2;
  }
  else if(L->c == dooary   ){
     c = LISTOPEN;
     size += 2;
  }
  else if(L->c == doxary   ){
     c = LISTSTR;
     fencepush();
     (L->c->exc)(L->c,L->d,NULL);
     strcpy(s,(char*)(prn()));
     if(*s == '"'){
        strcpy(s,(char*)(prn()+1));
        s[strlen(s)-1] = '\0';
     }
     sp = fence();
     fencepop();
     size++;
     size += strlen(s)+1;
  }
  else                      {
     c = -1;
     *Size = size;
     return(0);
  }

  if(L->c == dooary){ 
     c = LISTOPEN;
     size++;
     L1 = (struct list *)L->d;
     while((c=mListSizenext(&L1,&size))>0); 
     if(c<0){
        *Size = size;
        return(c);
     }
  }
  if(L->n == NULL) {
     c = LISTCLOSE;
     size++;
  }

  *LL = L->n;
  if(*LL == NULL) c=0; else c=1;
  *Size = size;
  return(c);
}

Int mListsize(ListP L,IntP nrows)
{ char c;  
  Long size;

  size = 1;
  *nrows = 1;
  while((c=mListSizenext(&L,&size))>0) (*nrows)++;
  return(size);
}

/*h#f*/ void mListwrite()
/*h# This command is waiting for further documentation.*/
{ OMatrixP m;
  DoubleP dp,mp,Lbuff;
  CharP   s;
  int     found;
  Int     i,j,k;
  Long    position;
  Int     nr,nc,np,nrec,nread,nmat,nfrec,nfwrd;
  Int     currentrec,nbytes,type,nrows;
  char    runno[KSTR],mname[KSTR],fname[KSTR],card[KSTR];
  char    Frunno[KSTR],Fmname[KSTR];
  char    Fname[KSTR+1],Mname[KSTR+1],Magic[KSTR+1];
  int     NewFile,Add,nword;
  Int     imat,n;
  Long    hposition,mposition,msize,eposition;
  Int     Mrec,Mwrd,Wrec,Wwrd,nextrec;
  char    Lbuffer[4096];
  ListP   L;
  char    c;
  FILE   *fp;
  int     ifnew;

  if (AssertItem(0,1,dooary)) StackError("list","mListwrite");
  if (AssertItem(1,1,dostr))  StackError("list","mListwrite");
  if (AssertItem(2,1,dostr))  StackError("list","mListwrite");

  if (!notstopped) return;

/*******************
 * Open Forma File
 *******************/

  get(&L);    pop(); /*h#i(list:L)      */
  get(Mname); pop(); /*h#i(string:Mname)*/
  get(Fname); pop(); /*h#i(string:Fname)*/

  msize = mListsize(L,&nr);

  fp    = fopen(Fname,"rb+");
  ifnew = (fp==NULL);

  if(ifnew){
     if((fp=fopen(Fname,"wb"))==NULL){
        sprintf(card,"Unable to open forma file \"%s\"",fname);
        printm(card);
        dostop(); return;
     }
     write_newHeader(Mname,nr,1,'L',msize,fp);
     fseek(fp,mh.mrecs[0].mptr,0);
  }
  else{

     fread(Magic,1,NMAGIC,fp);
     mGeti(&Nmrecs,fp);
     mGeti(&Nmstr ,fp);

     if((k=get_imatrix(fp,msize,Mname))>=0){

        mh.mrecs[k].msize = msize;
        mh.mrecs[k].type  = 'L';
        mh.mrecs[k].nr    = nr;
        mh.mrecs[k].nc    = 1;

        fseek(fp,header_current_pos,0);
        mwriteHeader(fp);

        fseek(fp,mh.mrecs[k].mptr,0);
     }
  }

  c = LISTOPEN;  mPutc(&c,fp);
    while((c=mListnext(&L,fp))>0);
  c = LISTEND;   mPutc(&c,fp);
  fclose(fp); fp=NULL;

}


void readlist(FILE *fp)
{ Int     lp;
  char    c,clast;
  ListP   L,Lmain,Lold,L1;
  int     Lsize,Dsize,Isize,Bsize;
  char    s[KSTR];
  Long    cl;

  Lsize = sizeof(struct list);
  Dsize = sizeof(double);
  Isize = sizeof(Int);
  Bsize = 1;
  c     = 0;

/***************************
 *  Read in matrix data
 ***************************/


  lp = 0;

  mGetc(&c,fp);
  Lmain      = (struct list *)(malloc(Lsize));
  Lmain->c   = NULL;
  Lmain->d   = NULL;
  Lmain->n   = NULL;
  LOLD[lp++] = Lmain;
  Lold       = Lmain;

  while(!feof(fp)){
     clast = c;
     c     = LISTEND;
     mGetc(&c,fp);
     switch(c){
        case(LISTREAL):
           L    = (struct list *)(malloc(Lsize));
           L->c = doreal;
           L->d = (ppointer *)(malloc(Dsize));
           L->n = NULL;
           mGetd(L->d,fp);
           if(Lold->d == NULL) Lold->d = (ppointer *)L;
           Lold->n = L;
           Lold    = L;
           break;
        case(LISTCOMPLEX):
           break;
        case(LISTINT):
           L    = (struct list *)(malloc(Lsize));
           L->c = doint;
           L->d = (ppointer *)(malloc(Isize));
           L->n = NULL;
           *(L->d) = 0;
           mGetl(L->d,fp);
           if(Lold->d == NULL) Lold->d = (ppointer *)L;
           Lold->n = L;
           Lold    = L;
           break;
        case(LISTSTR):
           fgets(s,KSTR,fp);
           s[strlen(s)-1] = '\0';
           L = (struct list *)(malloc(Lsize));
           L->c = dostr;
           L->d = (ppointer *)(malloc(strlen(s)+1));
           L->n = NULL;
           strcpy((char*)(L->d),s);
           if(Lold->d == NULL) Lold->d = (ppointer *)L;
           Lold->n = L;
           Lold    = L;
           break;
        case(LISTNAME):
           fgets(s,KSTR,fp);
           s[strlen(s)-1] = '\0';
           L = (struct list *)(malloc(Lsize));
           L->c = doname;
           L->d = (ppointer *)(malloc(strlen(s)+1));
           L->n = NULL;
           strcpy((char*)(L->d),s);
           if(Lold->d == NULL) Lold->d = (ppointer *)L;
           Lold->n = L;
           Lold    = L;
           break;
        case(LISTBOOLEAN):
           L    = (struct list *)(malloc(Lsize));
           L->c = doboolean;
           L->d = (ppointer *)(malloc(Isize));
           L->n = NULL;
           mGetc(&c,fp);
           cl = c;
           *(L->d) = (ppointer)cl;
           if(Lold->d == NULL) Lold->d = (ppointer *)L;
           Lold->n = L;
           Lold    = L;
           break;
        case(LISTOPEN):
           L    = (struct list *)(malloc(Lsize));
           L->c = dooary;
           L->d = NULL;
           L->n = NULL;
           if(Lold->d == NULL) Lold->d = (ppointer *)L;
           Lold->n    = L;
           Lold       = L;  
           LOLD[lp++] = Lold;
           break;
        case(LISTCLOSE):
           if(clast==LISTOPEN){
              if(Lold->d == NULL) Lold->d = (ppointer *)malloc(sizeof(ppointer*));
              *(Lold->d) = NULL;
           }
           Lold    = LOLD[--lp];
           Lold->n = NULL;
           break;
        case(LISTEND):
           Resultp(dooary,Lmain->d); /*h#o(list:L)*/
           return;
        default:
           printf("Not a proper list file! (c=%d at position %ld)\n",c,ftell(fp));
           if(fp){ fclose(fp); fp=NULL; }
           dostop();
           return;
     }
  }
}

/*h#f*/ void mListread()
/*h# This command is waiting for further documentation.*/
{ SignalP x;
  VectorP v;
  DoubleP dp,mp;
  int     i,j,k,b,found;
  Int     nr,nc,np,nrec,nread,nmat,nfrec,nfwrd;
  Int     nbytes,type;
  char    fname[KSTR],Mname[KSTR],S[KSTR];
  double  r;
  int     ifnew;
  Int     lp;
  FILE   *fp;
  char    Magic[KSTR+1];

  if (AssertStack(2,dostr,dostr))
     StackError("string","mread");

  if (!notstopped) return;

/*******************
 * Open Forma File
 *******************/

  get(Mname); pop(); /*h#i(string:mname)*/
  get(fname); pop(); /*h#i(string:fname)*/

  fp    = fopen(fname,"rb");
  ifnew = (fp==NULL);

  fread(Magic,1,NMAGIC,fp);
  mGeti(&Nmrecs,fp);
  mGeti(&Nmstr ,fp);

  if(ifnew){
    sprintf(S,"Unable to open m-file (%s).",fname); printm(S);
    dostop();
    fclose(fp); fp=NULL;
    return;
  }

  if((k=get_imatrix(fp,0,Mname))>=0){
     fseek(fp,mh.mrecs[k].mptr,0);
  }
  else{
    sprintf(S,"Unable to find matrix (%s).",Mname); printm(S);
    fclose(fp); fp=NULL;
    dostop();
    return;
  }

/***************************
 *  Read in matrix data
 ***************************/

  readlist(fp);
  fclose(fp); fp=NULL;
}

/*h#f*/ void m_mreadPos()
/*h# This command is waiting for further documentation.*/
{ ListP     L;
  SignalP   x;
  VectorP   v;
  char      Fname[KSTR],mtype[KSTR];
  Long      mpos,nrow,ncol,msize;
  OMatrixP  mo;
  MatrixP   m;
  FILE     *fp;
  DoubleP   dp,dpx,dpy;
  double    t1,dt;
  float     rt1,rdt;

  if (AssertStack(2,dostr,dooary)) StackError("list","mread");

  lexExecString("{}forall");

  if (AssertStack(6,dostr,doint,dostr,doint,doint,doint)) StackError("list","mread");

  get(&msize); pop(); /*h#i(int:msize)Allocated space in the file*/
  get(&ncol);  pop(); /*h#i(int:ncol)Number of columns*/
  get(&nrow);  pop(); /*h#i(int:nrow)Number of rows*/
  get(mtype);  pop(); /*h#i(string:type)Type of item: D F L*/
  get(&mpos);  pop(); /*h#i(int:mpos)Position in the file*/
  get(Fname);  pop(); /*h#i(string:Fname)File name*/

  if(!strcmp(mtype,"M") || !strcmp(mtype,"m")){
     if (AssertStack(1,domatrix)) StackError("list","mread");
     get(&m); pop(); /*h#i(matrix:m)Matrix to receive the data.*/

     if((fp=fopen(Fname,"rb"))==NULL){
        printa("Unable to open mfile!\n");
        Resultp(domatrix,m);
        dostop();
        return;
     }

     dp = m->data;
     m->nr = nrow;
     m->nc = ncol;

     fseek(fp,mpos,0);
     if(!strcmp(mtype,"M")){
        mDread(&t1,sizeof(double),1,fp);
        mDread(&dt,sizeof(double),1,fp);
        mDread(dp ,sizeof(double),nrow*ncol,fp);
     }
     else{
        mDread(&t1,sizeof(double),1,fp); t1 = rt1;
        mDread(&dt,sizeof(double),1,fp); dt = rdt;
        mFread(dp ,sizeof(float ),nrow*ncol,fp);
     }

     fclose(fp); fp=NULL;

     m->t1 = t1;
     m->dt = dt;

     Result(domatrix,m);
     return;
  }
  else if(!strcmp(mtype,"W") || !strcmp(mtype,"w")){
     if (AssertStack(1,doomatrix)) StackError("list","mread");
     get(&mo); pop(); /*h#i(matrix:m)Matrix to receive the data.*/

     if((fp=fopen(Fname,"rb"))==NULL){
        printa("Unable to open mfile!\n");
        Resultp(doomatrix,mo);
        dostop();
        return;
     }

     dp = mo->data;
     mo->nr = nrow;
     mo->nc = ncol;

     fseek(fp,mpos,0);
     if(!strcmp(mtype,"W")) mDread(dp,sizeof(double),nrow*ncol,fp);
     else                   mFread(dp,sizeof(float ),nrow*ncol,fp);

     fclose(fp); fp=NULL;

     Result(doomatrix,mo);
     return;
  }
  else if(!strcmp(mtype,"S") || !strcmp(mtype,"s")){
     if (AssertStack(1,dosignal)) StackError("list","mread");
     get(&x); pop(); /*h#i(signal:x)Matrix to receive the data.*/

     if((fp=fopen(Fname,"rb"))==NULL){
        printa("Unable to open mfile!\n");
        Resultp(dosignal,x);
        dostop(); return;
     }

     dp = x->data;
     x->np = nrow;

     fseek(fp,mpos,0);
     mDread(&(x->t1),sizeof(double),1,fp);
     mDread(&(x->dt),sizeof(double),1,fp);
     if(!strcmp(mtype,"S")) mDread(dp,sizeof(double),nrow,fp);
     else                   mFread(dp,sizeof(float ),nrow,fp);

     fclose(fp); fp=NULL;

     Result(dosignal,x);
     return;
  }
  else if(!strcmp(mtype,"V") || !strcmp(mtype,"v")){
     if (AssertStack(1,dovector)) StackError("list","mread");
     get(&v); pop(); /*h#i(vector:v)Vector to receive the data.*/

     if((fp=fopen(Fname,"rb"))==NULL){
        printa("Unable to open mfile!\n");
        dostop(); return;
     }

     dpx = v->x;
     dpy = v->y;
     v->np = nrow;

     fseek(fp,mpos,0);
     if(!strcmp(mtype,"V")){ mDread(dpx,sizeof(double),nrow,fp); mDread(dpy,sizeof(double),nrow,fp); }
     else                  { mFread(dpx,sizeof(float ),nrow,fp); mFread(dpy,sizeof(float) ,nrow,fp); }

     fclose(fp); fp=NULL;

     Result(dovector,v);
     return;
  }
  else if(!strcmp(mtype,"L")){
     if((fp=fopen(Fname,"rb"))==NULL){
        printa("Unable to open mfile!\n");
        Resultp(doomatrix,m);
        dostop(); return;
     }

     fseek(fp,mpos,0);

     readlist(fp);

     if(fp){ fclose(fp); fp=NULL; }
     return;
  }
}
