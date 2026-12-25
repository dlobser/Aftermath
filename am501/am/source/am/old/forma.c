/***************************************
 Copyright 2015, by Greg Lobser as an
 unpublished work. All rights reserved.
 ***************************************/

#include <stdio.h>
#include <string.h>
#include <memory.h>
#include <sys/param.h>
#include <sys/types.h>
#include <time.h>
#include "errormsg.h"
#include "pkforma.h"
#include "error.h"
#include "global.h"
#include "amtypes.h"
#include "ClassString.h"
#include "ClassOMatrix.h"
#include "ClassReal.h"
#include "ClassInt.h"
#include "ClassBoolean.h"
#include "ClassList.h"
#include "ClassName.h"
#include "ClassXary.h"
#include "ClassRootP.h"
#include "ClassSignal.h"
#include "ClassVector.h"
#include "forma.h"

extern ListP *LOLD;

int lp;

struct FirstH header1;
struct Header header[64];

FILE *formap;

void formaInitFirst(h)
struct FirstH *h;
{ strncpy(h->runno,"DENS        ",8);
  h->nextrec = 0;
  h->Mrec    = 0;
  h->Mwrd    = 0;
  h->Wrec    = 0;
  h->Wwrd    = 0;
  h->dummy8  = 0;
  h->nmat    = 0;
  h->dummy10 = 0;
  h->dummy11 = 0;
  h->dummy12 = 0;
  h->dummy13 = 0;
  h->dummy14 = 0;
  h->dummy15 = 0;
  h->dummy16 = 0;
}

void formaInit(h)
struct Header *h;
{ strncpy(h->runno,"         ",8);
  strncpy(h->mname,"         ",8);
  strncpy(h->Date ,"         ",8);
  strncpy(h->Time ,"         ",8);

  h->nr      = 0;
  h->nc      = 0;
  h->nfrec   = 0;
  h->nfwrd   = 0;
  h->type    = 0;
  h->matno   = 0;
  h->dummy1  = 0;
  h->dummy2  = 0;
}

/*h#f*/ void PKwtape()
/*h# This command is waiting for further documentation.*/
{ OMatrixP m;
  DoubleP dp,mp;
  int     i,j,k,found;
  Long    nr,nc,np,nrec,nread,position,nmat,nfrec,nfwrd;
  Long    nbytes,type;
  char    runno[KSTR],mname[KSTR],fname[KSTR],card[KSTR];
  char    Frunno[KSTR],Fmname[KSTR],*s;
  int     NewFile,Add;
  Long    imat,n;
  Long    hposition,mposition,msize;
  Long    Mrec,Mwrd,Wrec,Wwrd,nextrec;
  char    Lbuffer[4096];

  Rmat   rm;
  File   F;

  if (AssertStack(4,dostr,dostr,dostr,doomatrix))
     StackError("matrix","wtape");

  if (!notstopped) return;

/*******************
 * Open Forma File
 *******************/

  get(&m);    pop(); /*h#i(matrix:m)*/
  get(mname); pop(); /*h#i(string:mname)*/
  get(runno); pop(); /*h#i(string:runno)*/
  get(fname); pop(); /*h#i(string:fname)*/


  strcat(runno,"         ");
  strcat(mname,"         ");

  strcpy(rm.runno,runno);
  strcpy(rm.name, mname);
  strcpy(rm.time, "new");
  rm.nr   = m->nr;
  rm.nc   = m->nc;
  rm.type = 3;
  rm.mat  = m->data;

  NewFile=0;
  if((formap=fopen(fname,"rb+"))==NULL){
     NewFile=1;
     if((formap=fopen(fname,"wb"))==NULL){
        sprintf(card,"Unable to open forma file \"%s\"",fname);
        printm(card);
        dostop(); return;
     }
  }
  F.fptr     = formap;
  F.name     = fname;
  F.type     = "FORMA";
  F.new      = NewFile;
  F.readonly = 0;

  PK_utape(&rm,&F);

  if(formap){ fclose(formap); formap=NULL; }
}

/*h#f*/ void PKsgnl_wtape()
/*h# This command is waiting for further documentation.*/
{ SignalP m;
  DoubleP dp,mp;
  int     i,j,k,found;
  Long    nr,nc,np,nrec,nread,position,nmat,nfrec,nfwrd;
  Long    nbytes,type;
  char    runno[KSTR],mname[KSTR],fname[KSTR],card[KSTR];
  char    Frunno[KSTR],Fmname[KSTR],*s;
  int     NewFile,Add;
  Long    imat,n;
  Long    hposition,mposition,msize;
  Long    Mrec,Mwrd,Wrec,Wwrd,nextrec;
  char    Lbuffer[4096];

  Rmat   rm;
  File   F;

  if (AssertStack(4,dostr,dostr,dostr,dosignal))
     StackError("signal","wtape");

  if (!notstopped) return;

/*******************
 * Open Forma File
 *******************/

  get(&m);    pop(); /*h#i(signal:m)*/
  get(mname); pop(); /*h#i(string:mname)*/
  get(runno); pop(); /*h#i(string:runno)*/
  get(fname); pop(); /*h#i(string:fname)*/

  strcat(runno,"         ");
  strcat(mname,"         ");

  if(*runno != 'S') strcpy(rm.runno,"S"); else strcpy(rm.runno,"");
  strcat(rm.runno,runno);
  strcpy(rm.name, mname);
  strcpy(rm.time, "new");
  rm.nr   = 1;
  rm.nc   = (m->np)+2;
  rm.type = 3;
  rm.mat  = (m->data)-2;

  *((m->data)-2)= m->t1;
  if(m->type == 0) *((m->data)-1)=   m->dt;
  else             *((m->data)-1)= -(m->dt);

  NewFile=0;
  if((formap=fopen(fname,"rb+"))==NULL){
     NewFile=1;
     if((formap=fopen(fname,"wb"))==NULL){
        sprintf(card,"Unable to open forma file \"%s\"",fname);
        printm(card);
        dostop(); return;
     }
  }
  F.fptr     = formap;
  F.name     = fname;
  F.type     = "FORMA";
  F.new      = NewFile;
  F.readonly = 0;

  PK_utape(&rm,&F);

  if(formap){ fclose(formap); formap=NULL; }
}

/*h#f*/ void PKvctor_wtape()
/*h# This command is waiting for further documentation.*/
{ VectorP m;
  DoubleP dp,mp;
  int     i,j,k,found;
  Long    nr,nc,np,nrec,nread,position,nmat,nfrec,nfwrd;
  Long    nbytes,type;
  char    runno[KSTR],mname[KSTR],fname[KSTR],card[KSTR];
  char    Frunno[KSTR],Fmname[KSTR],*s;
  int     NewFile,Add;
  Long    imat,n;
  Long    hposition,mposition,msize;
  Long    Mrec,Mwrd,Wrec,Wwrd,nextrec;
  char    Lbuffer[4096];

  Rmat   rm;
  File   F;

  if (AssertStack(4,dostr,dostr,dostr,dovector))
     StackError("vector","wtape");

  if (!notstopped) return;

/*******************
 * Open Forma File
 *******************/

  get(&m);    pop(); /*h#i(vector:m)*/
  get(mname); pop(); /*h#i(string:mname)*/
  get(runno); pop(); /*h#i(string:runno)*/
  get(fname); pop(); /*h#i(string:fname)*/

  n = m->np;
  dp = (DoubleP)malloc(2*n*sizeof(double));
  memcpy(dp  ,m->x,n*sizeof(double));
  memcpy(dp+n,m->y,n*sizeof(double));

  strcat(runno,"         ");
  strcat(mname,"         ");

  if(*runno != 'V') strcpy(rm.runno,"V"); else strcpy(rm.runno,"");
  strcat(rm.runno,runno);
  strcpy(rm.name, mname);
  strcpy(rm.time, "new");
  rm.nr   = m->np;
  rm.nc   = 2;
  rm.type = 3;
  rm.mat  = dp;

  NewFile=0;
  if((formap=fopen(fname,"rb+"))==NULL){
     NewFile=1;
     if((formap=fopen(fname,"wb"))==NULL){
        sprintf(card,"Unable to open forma file \"%s\"",fname);
        printm(card);
        dostop(); return;
     }
  }
  F.fptr     = formap;
  F.name     = fname;
  F.type     = "FORMA";
  F.new      = NewFile;
  F.readonly = 0;

  PK_utape(&rm,&F);

  if(formap){ fclose(formap); formap=NULL; }
  free(dp);
}

/*h#f*/ void PKrtape()
/*h# This command is waiting for further documentation.*/
{ OMatrixP m;
  DoubleP dp,mp;
  int     i,j,k,found;
  Long    nr,nc,np,nrec,nread,nread1,nread2;
  Long    position,nmat,nfrec,nfwrd;
  Long    nbytes,type;
  char    runno[KSTR],mname[KSTR],fname[KSTR],card[KSTR];
  char    Frunno[KSTR],Fmname[KSTR];
  Long    hpos,mpos;

  Rmat    rm;
  File    F;

  if (!notstopped) return;

/*******************
 * Open Forma File
 *******************/

  Stack(4); AssertS(dostr,dostr,dostr,doomatrix);
  if(!stkerror){

     get(&m);    pop(); /*h#i(matrix:m)*/
     get(mname); pop(); /*h#i(string:mname)*/
     get(runno); pop(); /*h#i(string:runno)*/
     get(fname); pop(); /*h#i(string:fname)*/

     hpos = -1;
     mpos = -1;

     if((formap=fopen(fname,"rb"))==NULL){
        sprintf(card,"Unable to open forma file \"%s\"",fname);
        printm(card);
        dostop(); return;
     }

     strcat(runno,"         ");
     strcat(mname,"         ");

     strcpy(rm.runno,runno);
     strcpy(rm.name, mname);
     rm.mat  = m->data;
     rm.nr   = 1;
     rm.nc   = m->mp;
   
     F.fptr     = formap;
     F.name     = fname;
     F.type     = "FORMA";
     F.new      = 0;
     F.readonly = 1;

     PK_rtape(&rm,&F,hpos,mpos);
     if(formap){ fclose(formap); formap=NULL; }

     m->nr = rm.nr;
     m->nc = rm.nc;

     Result(doomatrix,m);
  }
  else{ Stack(3); AssertS(dostr,doint,doomatrix);
     if(!stkerror){

        get(&m);    pop();
        get(&mpos); pop();
        get(fname); pop();

        hpos = -1;

        if((formap=fopen(fname,"rb"))==NULL){
           sprintf(card,"Unable to open forma file \"%s\"",fname);
           printm(card);
           dostop(); return;
        }

        strcat(runno,"         ");
        strcat(mname,"         ");

        strcpy(rm.runno,runno);
        strcpy(rm.name, mname);
        rm.mat  = m->data;
        rm.nr   = 1;
        rm.nc   = m->mp;
   
        F.fptr     = formap;
        F.name     = fname;
        F.type     = "FORMA";
        F.new      = 0;
        F.readonly = 1;

        if(!PK_rtape(&rm,&F,hpos,mpos)){
           strcpy(runno,"");
           strcpy(mname,"");
           m->nr = 0;
           m->nc = 0;
           push  (dostr,runno);
           push  (dostr,mname);
           Result(doomatrix,m);                     /*h#=(matrix:m)*/
        }
        else{
           m->nr = rm.nr;
           m->nc = rm.nc;
           push  (dostr,rm.runno); stringstrip();
           push  (dostr,rm.name ); stringstrip();
           Result(doomatrix,m);
        }
        if(formap){ fclose(formap); formap=NULL; }
     }
     else StackError("matrix","rtape"); 
  }
}

/*h#f*/ void PKsgnl_rtape()
/*h# This command is waiting for further documentation.*/
{ SignalP m;
  DoubleP dp,mp;
  int     i,j,k,found;
  Long    nr,nc,np,nrec,nread,nread1,nread2;
  Long    position,position1,nmat,nfrec,nfwrd;
  Long    nbytes,type;
  char    runno[KSTR],mname[KSTR],fname[KSTR],card[KSTR];
  char    Frunno[KSTR],Fmname[KSTR];
  Long    hpos,mpos;

  Rmat    rm;
  File    F;

  if (AssertStack(4,dostr,dostr,dostr,dosignal))
     StackError("signal","rtape");

  if (!notstopped) return;

/*******************
 * Open Forma File
 *******************/

  get(&m);    pop(); /*h#i(signal:m)*/
  get(mname); pop(); /*h#i(string:mname)*/
  get(runno); pop(); /*h#i(string:runno)*/
  get(fname); pop(); /*h#i(string:fname)*/

  hpos = -1;
  mpos = -1;

  if((formap=fopen(fname,"rb"))==NULL){
     sprintf(card,"Unable to open forma file \"%s\"",fname);
     printm(card);
     dostop(); return;
  }

  strcat(runno,"         ");
  strcat(mname,"         ");

  if(*runno != 'S') strcpy(rm.runno,"S"); else strcpy(rm.runno,"");
  strcat(rm.runno,runno);
  strcpy(rm.name, mname);
  rm.mat  =   (m->data)-2;
  rm.nr   = 1;
  rm.nc   = m->mp+2;

  F.fptr     = formap;
  F.name     = fname;
  F.type     = "FORMA";
  F.new      = 0;
  F.readonly = 1;

  PK_rtape(&rm,&F,hpos,mpos);
  if(formap){ fclose(formap); formap=NULL; }

  m->np = rm.nc-2;
  m->t1 = *((m->data)-2);
  m->dt = *((m->data)-1);

  if(m->dt < 0.0){
     m->dt  *= -1.0;
     m->type = 1;
  }
  else{
     m->type = 0;
  }
  Result(dosignal,m); /*h#=(signal:m)*/
  
}

/*h#f*/ void PKvctor_rtape()
/*h# This command is waiting for further documentation.*/
{ VectorP m;
  DoubleP dp,mp;
  int     i,j,k,found;
  Long    nr,nc,np,nrec,nread,nread1,nread2;
  Long    position,position1,nmat,nfrec,nfwrd;
  Long    nbytes,type;
  char    runno[KSTR],mname[KSTR],fname[KSTR],card[KSTR];
  char    Frunno[KSTR],Fmname[KSTR];
  Long    hpos,mpos;

  Rmat    rm;
  File    F;

  if (AssertStack(4,dostr,dostr,dostr,dovector))
     StackError("signal","rtape");

  if (!notstopped) return;

/*******************
 * Open Forma File
 *******************/

  get(&m);    pop(); /*h#i(vector:v)*/
  get(mname); pop(); /*h#i(string:mname)*/
  get(runno); pop(); /*h#i(string:runno)*/
  get(fname); pop(); /*h#i(string:fname)*/

  hpos = -1;
  mpos = -1;

  if((formap=fopen(fname,"rb"))==NULL){
     sprintf(card,"Unable to open forma file \"%s\"",fname);
     printm(card);
     dostop(); return;
  }

  strcat(runno,"         ");
  strcat(mname,"         ");

  np = m->mp;
  dp = (DoubleP)malloc(2*np*sizeof(double));

  if(*runno != 'V') strcpy(rm.runno,"V"); else strcpy(rm.runno,"");
  strcat(rm.runno,runno);
  strcpy(rm.name, mname);
  rm.mat  = dp;
  rm.nr   = 1;
  rm.nc   = 2*np;

  F.fptr     = formap;
  F.name     = fname;
  F.type     = "FORMA";
  F.new      = 0;
  F.readonly = 1;

  PK_rtape(&rm,&F,hpos,mpos);
  if(formap){ fclose(formap); formap=NULL; }

  if(rm.nc == 2){
     m->np = rm.nr;
     memcpy(m->x,dp      ,rm.nr*sizeof(double));
     memcpy(m->y,dp+rm.nr,rm.nr*sizeof(double));
     Result(dovector,m); /*h#=(vector:v)*/
     free(dp);
  }
  else{
     printa("vector rtape: Unsuccessful rtape!\n");
     m->np = 0;
     Resultp(dovector,m);
     free(dp);
     dostop();
  }
  
}

/*h#f*/ void formaltape()
/*h# This command is waiting for further documentation.*/
{ int    i,j,k,found;
  Long   nr,nc,np,nrec,nread,position,nmat,nfrec,nfwrd;
  Long   nbytes;
  char   runno[KSTR],mname[KSTR],fname[KSTR],card[KSTR];
  char   Frunno[KSTR],Fmname[KSTR],s[KSTR];

/*******************
 * Open Forma File
 *******************/

  get(fname); pop(); /*h#i(string:fname)*/

  if((formap=fopen(fname,"rb"))==NULL){
     sprintf(card,"Unable to open forma file \"%s\"",fname);
     printm(card);
     dostop(); return;
  }

/*****************************************
 * Search for run number and matrix name
 *****************************************/

  sprintf(card,"Ltape of file:  \"%s\"",fname); if(printm(card))return;

  if(printm(" "))return;
  if(printm(" #   Runno   Mname    nr    nc    Date    Time     T"))return;
  if(printm("--- ------  ------  ----  ----  ------  --------  --"))return;

  fread(&header1,64, 1,formap);
  fread( header ,64,63,formap);
  nmat = header1.nmat;
  nrec =63;
  k    = 1;

  do{
     for(i=0; i<nrec; i++){
        sprintf(s,"%3d %.6s",k  ,header[i].runno); strcpy(card,s);
        sprintf(s,"  %.6s"      ,header[i].mname); strcat(card,s);
        sprintf(s,"  %4ld"      ,header[i].nr);    strcat(card,s);
        sprintf(s,"  %4ld"      ,header[i].nc);    strcat(card,s);
        sprintf(s,"  %.6s"      ,header[i].Date);  strcat(card,s);
        sprintf(s,"  %.8s"      ,header[i].Time);  strcat(card,s);
        sprintf(s,"  %2ld"      ,header[i].type);  strcat(card,s);
        if(printm(card))return;
        nmat --;
        k++;
        if(nmat<=0) break;
     }

     position = 8*((512*(header[nrec-1].dummy2-1)));
     nrec = 64;

     fseek(formap,position,0);
     fread( header ,64,nrec,formap);
     j++;

  } while(nmat>0);

  if(formap){ fclose(formap); formap=NULL; }
  if(printm("----------------------------------------------------"))return;
}

/*h#f*/ void formastackltape()
/*h# This command is waiting for further documentation.*/
{ int    i,j,k,found;
  Long   nr,nc,np,nrec,nread,position,nmat,nfrec,nfwrd,mpos;
  Long   nbytes;
  char   fname[KSTR],card[KSTR];
  char   Frunno[KSTR],Fmname[KSTR],s[KSTR];

  Long   hposition,nextrec;
  /*
  FILE *nfile;
  FirstH header1;
  Header header[KHPR];
  */

  Long   Nr,Nc,Type;
  char   Runno[KSTR],Mname[KSTR],Date[KSTR],Time[KSTR];

/*******************
 * Open Forma File
 *******************/

  Stack(2); AssertS(doint,dostr);
  if(stkerror) StackError("string","stackltape"); 

  get(fname); pop(); /*h#i(string:fname)*/
  get(&mpos); pop(); /*h#i(int:mpos)*/

  /*#############################################################*/

  if((formap=fopen(fname,"rb"))==NULL){
     sprintf(card,"Unable to open forma file \"%s\"",fname);
     printm(card);
     dostop(); return;
  }

  fseek(formap,0,0);
  fread(&header1,KHPR,1,formap);
  nmat = header1.nmat;

  fseek(formap,0,0);
  fread( header ,KHPR,KHPR,formap);

  strcpy(Runno,"        ");
  strcpy(Mname,"        ");

  k = 0;
  for (i=0; i<mpos; i++) {

     k++;
     if ( k == KHPR ) {
        k = 0;
        nextrec = header[KHPR-1].dummy2 - 1;
        hposition = KBPRW*(KRWPR*nextrec);
        fseek (formap,hposition,0);
        fread( header ,KHPR,KHPR,formap);
     }
  }

  strncpy(Runno,header[k].runno,6); Runno[6] = '\0';
  strncpy(Mname,header[k].mname,6); Mname[6] = '\0';
  Nr = header[k].nr;
  Nc = header[k].nc;
  strncpy(Date,header[k].Date,6);   Date[6]  = '\0';
  strncpy(Time,header[k].Time,8);   Time[8]  = '\0';
  Type = header[k].type;
  if(formap){ fclose(formap); formap=NULL; }

  push(dostr,Runno);  stringstrip();
  push(dostr,Mname);  stringstrip();
  push(doint,&Nr);
  push(doint,&Nc);
  push(dostr,Date);   stringstrip();
  push(dostr,Time);   stringstrip();
  push(doint,&Type);
}

/*h#f*/ void formasizeltape()
/*h# This command is waiting for further documentation.*/
{ int    i,j,k,found;
  Long   nr,nc,np,nrec,nread,position,nmat,nfrec,nfwrd,mpos;
  Long   nbytes;
  char   fname[KSTR],card[KSTR];
  char   Frunno[KSTR],Fmname[KSTR],s[KSTR];

  Long   hposition,nextrec;

  Long   Nr,Nc,Type;
  char   Runno[KSTR],Mname[KSTR],Date[KSTR],Time[KSTR];

/*******************
 * Open Forma File
 *******************/

  get(fname); pop(); /*h#i(string:fname)*/

  if((formap=fopen(fname,"rb"))==NULL){
     sprintf(card,"Unable to open forma file \"%s\"",fname);
     printm(card);
     dostop(); return;
  }

  fseek(formap,0,0);
  fread(&header1,KHPR,1,formap);
  nmat = header1.nmat;

  if(formap){ fclose(formap); formap=NULL; }

  push(doint,&nmat);
}

/*********************************************/

#define LISTREAL     1
#define LISTCOMPLEX  2
#define LISTINT      3
#define LISTSTR      4
#define LISTNAME     5
#define LISTBOOLEAN  6
#define LISTOPEN     7
#define LISTCLOSE    8
#define LISTEND      9

char Listnext(LL)
ListP *LL;
{ char   c;
  Long   i,b;
  double r;
  char   s[KSTR];
  ListP  L,L1;
 
  L = *LL;

  if(L == NULL) return(0);

  if     (L->c == doreal   ){
     memcpy(&r,L->d,sizeof(r));
     c = LISTREAL;
     fwrite(&c,1,1,formap);
     fwrite(&r,sizeof(r),1,formap);
  }
  else if(L->c == doint    ){
     memcpy(&i,L->d,sizeof(i));
     c = LISTINT;
     fwrite(&c,1,1,formap);
     fwrite(&i,sizeof(i),1,formap);
  }
  else if(L->c == dostr    ){
     strcpy(s,(char*)(L->d));
     c = LISTSTR;
     fwrite(&c,1,1,formap);
     fwrite(s,strlen(s),1,formap);
     c = '\n';
     fwrite(&c,1,1,formap);
  }
  else if(L->c == doname   ){
     strcpy(s,(char*)(L->d));
     c = LISTNAME;
     fwrite(&c,1,1,formap);
     fwrite(s,strlen(s),1,formap);
     c = '\n';
     fwrite(&c,1,1,formap);
  }
  else if(L->c == doboolean){
     memcpy(&b,L->d,sizeof(b));
     c = LISTBOOLEAN;
     fwrite(&c,1,1,formap);
     if(b) c=1; else c=0;
     fwrite(&c,1,1,formap);
  }
  else if(L->c == dooary   ){
     c = LISTOPEN;
     fwrite(&c,1,1,formap);
  }
  else if(L->c == doxary   ){
     c = LISTSTR;
     fencepush();
     (L->c->exc)(L->c,L->d,NULL);
     strcpy(s,prn());
     if(*s == '"'){
        strcpy(s,(char*)(prn()+1));
        s[strlen(s)-1] = '\0';
     }
     sp = fence();
     fencepop();
     fwrite(&c,1,1,formap);
     fwrite(s,strlen(s),1,formap);
     c = '\n';
     fwrite(&c,1,1,formap);
  }
  else if(L->c == NULL){ }
  else                      {
/*
     printf("List: class not found!");
*/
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
        while((c=Listnext(&L1))>0); 
        if(c<0) return(c);
     }
  }

  if(L->n == NULL) {
     c = LISTCLOSE;
     fwrite(&c,1,1,formap);
  }

  *LL = L->n;
  if(*LL == NULL) c=0; else c=1;
  return(c);
}

char ListSizenext(LL,Size)
ListP *LL;
LongP Size;
{ char c;
  Long   i,b;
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
     while((c=ListSizenext(&L1,&size))>0); 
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

Long listsize(L,nrows)
  ListP L;
  LongP nrows;
{ char c;  
  Long size;

  size = 1;
  *nrows = 1;
  while((c=ListSizenext(&L,&size))>0) (*nrows)++;
  return(size);
}

/*h#f*/ void listwtape()
/*h# This command is waiting for further documentation.*/
{ OMatrixP m;
  DoubleP dp,mp,Lbuff;
  CharP   s;
  int     i,j,k,found;
  Long    nr,nc,np,nrec,nread,position,nmat,nfrec,nfwrd;
  Long    currentrec,nbytes,type,nrows;
  char    runno[KSTR],mname[KSTR],fname[KSTR],card[KSTR];
  char    Frunno[KSTR],Fmname[KSTR];
  int     NewFile,Add,nword;
  Long    imat,n;
  Long    hposition,mposition,msize,eposition;
  Long    Mrec,Mwrd,Wrec,Wwrd,nextrec;
  char    Lbuffer[4096];
  ListP   L;
  char    c;

  if (AssertStack(4,dostr,dostr,dostr,dooary))
     StackError("list","wtape");

  if (!notstopped) return;

/*******************
 * Open Forma File
 *******************/

  get(&L);    pop(); /*h#i(list:L)*/
  get(mname); pop(); /*h#i(string:mname)*/
  get(runno); pop(); /*h#i(string:runno)*/
  get(fname); pop(); /*h#i(string:fname)*/

  nmat  = 0;
  nrec  = 64;
  msize = listsize(L,&nrows);

  msize += (8-(msize%8))%8;

  NewFile=0;
  if((formap=fopen(fname,"rb+"))==NULL){
     NewFile=1;
     if((formap=fopen(fname,"wb"))==NULL){
        sprintf(card,"Unable to open forma file \"%s\"",fname);
        printm(card);
        dostop(); return;
     }
  }

  hposition = 0;
  if(NewFile){
     formaInitFirst(&header1);
     for(i=0; i<64; i++){
        formaInit(&(header[i]));
     }
     nmat  = 1;
     imat  = 1;
     nfrec = 1;
     nfwrd = 0;
     header1.nmat = nmat;
  }
  else{
     fread(&header1,64, 1,formap);
     imat = header1.nmat + 1;
     nmat = header1.nmat;

     fseek(formap,hposition,0);
     fread( header ,64,64,formap);

     currentrec = nextrec = header[63].dummy2-1;
     while(nextrec>0){
        imat -= 64;
        hposition = 8*(512*(nextrec));
        currentrec = nextrec;
        fseek(formap,hposition,0);
        fread(header,64,64,formap);
        nextrec = header[63].dummy2-1;
     }

     if(nmat<63){
        imat = nmat+1;
     }
     else if (imat>=64){
        header[63].dummy2 = header1.nextrec;
        fseek (formap,hposition,0);
        fwrite ( header ,64,64,formap);
        nextrec = header1.nextrec - 1;
        header1.nextrec += 1;
        hposition = 8*(512*(nextrec));
        fseek (formap,hposition,0);
        imat -= 64;
        for(i=0; i<64; i++) {
           formaInit(&(header[i]));
        }
     }

     nmat++;
     Wrec = header1.Wrec;
     Wwrd = header1.Wwrd;

     if ( Wwrd >= 512 ) {
        nfrec = header1.nextrec - 1;
        header1.nextrec += 1       ;
        nfwrd = 0                  ;
     }
     else {
        nfrec = Wrec - 1;
        nfwrd = Wwrd    ;
     }
  }

  if(nfrec==currentrec) nfrec++; 

  header1.Mrec = nfrec + 1;
  header1.Mwrd = nfwrd + 1;

  Mrec    = nfrec+1;
  Mwrd    = nfwrd+1;
  nextrec = Wrec+1;

  strcat(runno,"        "); runno[8] = '\0';
  strcat(mname,"        "); mname[8] = '\0';

  n = time(0);
  s = (char *)(ctime(&n));

  if((s[8]!='1')&&(s[8]!='2')&&(s[8]!='3')) s[8] = '0';
  if(islower(s[5])) s[5] = toupper(s[5]);

  strncpy(header[imat].Time  ,s+11 ,8);  
  strncpy(header[imat].Date  ,s+8  ,2);
  strncpy(header[imat].Date+2,s+4  ,2);
  strncpy(header[imat].Date+4,s+22 ,2);
  strncpy(header[imat].Date+6,"  " ,2); 
  strncpy(header[imat].runno ,runno,8);
  strncpy(header[imat].mname ,mname,8);

  header[imat].nr    = nrows;
  header[imat].nc    = 1;
  header[imat].nfrec = nfrec+1;
  header[imat].nfwrd = nfwrd+1;
  header[imat].type  = 99;
  header[imat].matno = nmat;

  fseek (formap,hposition,0);
  fwrite(header,64,64,formap);

  mposition = KBPRW*( (KRWPR*nfrec) + nfwrd );
  if(mposition<hposition) mposition = hposition + 4096;
  fseek (formap,mposition,0);

  header1.Mrec    = Mrec;
  header1.Mwrd    = Mwrd;
  header1.Wrec    = Wrec;
  header1.Wwrd    = Wwrd;
  header1.nmat    = nmat;
  header1.nextrec = Wrec+1;

  fseek(formap,mposition,0);

  c = LISTOPEN; fwrite(&c,1,1,formap);
  while((c=Listnext(&L))>0);
  c = LISTEND; fwrite(&c,1,1,formap);

  mposition = ftell(formap);
  Add = 4096-(mposition%4096);
  if(Add) fwrite(Lbuffer,1,Add,formap);

  eposition = ftell(formap);
  nword     = eposition/8 - 1;
  Wrec = nword/512 + 1;
  Wwrd = nword%512 + 1;
  header1.nmat = nmat;
  header1.Wrec = Wrec;
  header1.Wwrd = Wwrd;
  header1.nextrec = Wrec + 1;

  if ( Wwrd < 512 ) {
     Add = KRWPR - Wwrd;
     Lbuff = (double *) malloc(Add*sizeof(double));
     for (i=0;i<Add;i++) *(Lbuff+i) = 0.0;
     fwrite(Lbuff,8,Add,formap);
     free(Lbuff);
  }

  hposition = 0;
  fseek (formap,hposition,0);
  fwrite(&header1,64, 1,formap);

  if(formap){ fclose(formap); formap=NULL; }
}

/*h#f*/ void listrtape()
/*h# This command is waiting for further documentation.*/
{ ListP   L,Lmain,Lold,L1;
  DoubleP dp,mp;
  int     i,j,k,b,found;
  Long    nr,nc,np,nrec,nread,position,nmat,nfrec,nfwrd;
  Long    nbytes,type;
  Long    cl;
  char    runno[KSTR],mname[KSTR],fname[KSTR],card[KSTR];
  char    Frunno[KSTR],Fmname[KSTR],s[KSTR];
  char    c,clast;
  double  r;
  int     Lsize,Dsize,Isize,Bsize;

  if (AssertStack(3,dostr,dostr,dostr))
     StackError("string","rtape");

  if (!notstopped) return;

  Lsize = sizeof(struct list);
  Dsize = sizeof(double);
  Isize = sizeof(Long);
  Bsize = 1;
  c     = 0;

/*******************
 * Open Forma File
 *******************/

  get(mname); pop(); /*h#i(string:mname)*/
  get(runno); pop(); /*h#i(string:runno)*/
  get(fname); pop(); /*h#i(string:fname)*/

  if((formap=fopen(fname,"rb"))==NULL){
     push(dostr,fname);
     push(dostr,runno);
     Resultps(dostr,mname);
     return;
  }

/*****************************************
 * Search for run number and matrix name
 *****************************************/

  fread(&header1,64, 1,formap);
  fread( header ,64,63,formap);

  nmat = header1.nmat;

  strcat(mname,"        "); mname[8] = '\0';
  strcat(runno,"        "); runno[8] = '\0'; 

  i     = -1;
  k     = 0;
  nrec  = 63;
  found = 0;
  while((k<nmat)&&(!found)){
     i++;
     k++;
     strncpy(Frunno,header[i].runno,8); Frunno[8]='\0';
     strncpy(Fmname,header[i].mname,8); Fmname[8]='\0';
     found  = !strncmp(runno,Frunno,8);
     found &= !strncmp(mname,Fmname,8);
     if(!found) {
        if(i==(nrec-1)){
           position = 8*((512*(header[nrec-1].dummy2-1)));
           nrec = 64;
           fseek(formap,position,0);
           fread(header,64,nrec,formap);
           i = -1;
        }
     }
  }

  if(!found){
     push(dostr,fname);
     push(dostr,runno);
     Resultps(dostr,mname);
     if(formap){ fclose(formap); formap=NULL; }
     return;
  }

/***************************
 *  Read in matrix data
 ***************************/

  nfrec = header[i].nfrec - 1;
  nfwrd = header[i].nfwrd - 1;
  type  = header[i].type;
   
  position = 8*((512*nfrec)+nfwrd);
  fseek(formap,position,0);

  lp = 0;

  fread(&c,1,1,formap);
  Lmain      = (struct list *)(malloc(Lsize));
  Lmain->c   = NULL;
  Lmain->d   = NULL;
  Lmain->n   = NULL;
  LOLD[lp++] = Lmain;
  Lold       = Lmain;

  while(!feof(formap)){
     clast = c;
     c     = LISTEND;
     fread(&c,1,1,formap);
     switch(c){
        case(LISTREAL):
           L    = (struct list *)(malloc(Lsize));
           L->c = doreal;
           L->d = (ppointer *)(malloc(Dsize));
           L->n = NULL;
           fread(L->d,Dsize,1,formap);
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
           fread(L->d,Isize,1,formap);
           if(Lold->d == NULL) Lold->d = (ppointer *)L;
           Lold->n = L;
           Lold    = L;
           break;
        case(LISTSTR):
           fgets(s,KSTR,formap);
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
           fgets(s,KSTR,formap);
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
           fread(&c,Bsize,1,formap);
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
           if(formap){ fclose(formap); formap=NULL; }
           return;
        default:
           printf("Not a proper list file! (c=%d)\n",c);
           if(formap){ fclose(formap); formap=NULL; }
           dostop(); return;
     }
  }
  if(formap){ fclose(formap); formap=NULL; }
}

/************************************/

int ccount;

char WriteNext(LL)
ListP *LL;
{ char c;
  Long   i,b;
  double r;
  char s[KSTR];
  ListP L,L1;
 
  L = *LL;

  if(L == NULL) return(0);


  if(L->c == doreal   ){
     memcpy(&r,L->d,sizeof(r));
     sprintf(s," %le",r); ccount += strlen(s);
     fprintf(pltf,"%s",s);
  }
  else if(L->c == doint    ){
     memcpy(&i,L->d,sizeof(i));
     sprintf(s," %ld",i); ccount += strlen(s);
     fprintf(pltf,"%s",s);
  }
  else if(L->c == dostr    ){
     strcpy(s,(char*)(L->d));
     ccount += strlen(s)+2;
     if(ccount>70){
        fprintf(pltf,"\n"); 
        ccount = strlen(s)+2;
     }
     fprintf(pltf,"(%s)",s);
  }
  else if(L->c == doname   ){
     strcpy(s,(char*)(L->d));
     ccount += strlen(s)+1;
     fprintf(pltf," %s",s);
  }
  else if(L->c == doboolean){
     memcpy(&b,L->d,sizeof(b));
     if(b) c=1; else c=0;
     if(c) sprintf(s," true"); else sprintf(s," false");
     ccount += strlen(s);
     fprintf(pltf,"%s",s);
  }
  else if(L->c == dooary   ){
     ccount++;
     fprintf(pltf,"[");
  }
  else if(L->c == doxary   ){
     fencepush();
     (L->c->exc)(L->c,L->d,NULL);
     strcpy(s,(char*)(prn()));
     if(*s == '"'){
        strcpy(s,(char*)(prn()+1));
        s[strlen(s)-1] = '\0';
     }
     sp = fence();
     fencepop();
     ccount += strlen(s)+2;
     if(ccount>70){
        fprintf(pltf,"\n"); 
        ccount = strlen(s)+2;
     }
     fprintf(pltf,"(%s)",s);
  }
  else if(L->c == NULL){ }
  else                      {
/*
     printf("List: class not found!");
     printf("Pointer = %u\n",L->c);
*/
     c = -1;
     *LL = L->n;
     return(c);
  }

  if(L->c == dooary){ 
     L1 = (struct list *)L->d;
     while((c=WriteNext(&L1))>0); 

     if(c<0) return(c);

  }
  if(L->n == NULL) {
     ccount++;
     fprintf(pltf,"]");
  }

  if(ccount>60){ fprintf(pltf,"\n"); ccount = 0; }

  *LL = L->n;
  if(*LL == NULL) c=0; else c=1;
  return(c);
}

Long formasize(file)
File *file;
{ FILE *nfile; 
  Long   nmat;

/*------------------------------
     Test file strct to be dense
  ------------------------------*/

  nfile = file->fptr;

  if( strncmp(file->type,"FORMA",5) != 0 ) {
     return (-1);
  }
  if ( file->new == 1 ) {
     return (-1);
  }
  
/*-------------------------------------
     Set file position to the beginning
  -------------------------------------*/

  fseek(nfile,0,0);
  fread(&header1,KHPR, 1,nfile);

  nmat = header1.nmat;

  return(nmat);

}

int formafind(a,file,hpos,mpos,nr,nc)
Rmat *a   ;
File *file;
Long  hpos, mpos;
Long *nr,*nc;
{
  DoubleP dp,dr,drfree                    ;
  int    i,j,k,l,m,istr,jstr              ;
  int    found = 0                        ;
  Long   nextrec,nword,nleft              ;
  Long   nread,nsys,nmat,nfrec,nfwrd      ;
  Long   hposition,mposition,checkpos     ;
  Long   nbytes,type                      ;
  char   runno[9],name[9]                 ;
  FILE  *nfile                            ;
  FirstH header1     ;
  Header header[KHPR];

/*------------------------------
     Test file strct to be dense
  ------------------------------*/

  nfile = file->fptr;

  *nr = *nc = 0;

  if( strncmp(file->type,"FORMA",5) != 0 ) {
     return (0);
  }
  if ( file->new == 1 ) {
     return (0);
  }
  
/*-------------------------------------
     Set file position to the beginning
  -------------------------------------*/

  hposition = 0;
  checkpos  = 0;

  fseek(nfile,hposition,0);
  fread(&header1,KHPR, 1,nfile);

  k = 0;
  nmat = header1.nmat;

/*-----------------------------------
      Find header and matrix position
  -----------------------------------*/

  if ( hpos >= 0 ) {

    hposition = hpos;
    fseek (nfile,hposition,0);
    fread( header ,KHPR,KHPR,nfile);
    k = mpos;

  }
  else {

    fseek(nfile,hposition,0);
    fread( header ,KHPR,KHPR,nfile);
    strncpy(runno,a->runno,8);
    strncpy(name, a->name, 8);

/*----------------------------------------
     Search for run number and matrix name
  ----------------------------------------*/

    for (i=0;i<nmat&&(!found);i++) {
       k++;
       if ( k == KHPR ) {
          k = 0;
          nextrec = header[KHPR-1].dummy2 - 1;
          hposition = KBPRW*(KRWPR*nextrec);
          fseek (nfile,hposition,0);
          fread( header ,KHPR,KHPR,nfile);
       }
       found  = !strncmp(runno,header[k].runno,6);
       found &= !strncmp(name, header[k].name, 6);
    }
  }

  *nr = header[k].nr;
  *nc = header[k].nc;

  if(found) return(1); else return(0);
}

/*h#f*/ void getformasize()
/*h# This command is waiting for further documentation.*/
{ char    fname[KSTR];
  Long    size;
  File    F;

  if (!notstopped) return;

/*******************
 * Open Forma File
 *******************/

  get(fname); pop(); /*h#i(string:fname)*/

  if((formap=fopen(fname,"rb"))==NULL){
     size = -1;
     Resultpi(doint,&size);
     return;
  }

  F.fptr     = formap;
  F.name     = fname;
  F.type     = "FORMA";
  F.new      = 0;
  F.readonly = 1;

  size = formasize(&F);
  if(formap){ fclose(formap); formap=NULL; }

  Resultpi(doint,&size); /*h#o(int:size)*/
  
}

/*h#f*/ void ifforma()
/*h# This command is waiting for further documentation.*/
{ DoubleP dp,mp;
  int     i,j,k;
  Long    nr,nc,np,nrec,nread,nread1,nread2;
  Long    position,position1,nmat,nfrec,nfwrd;
  Long    nbytes,type;
  char    runno[KSTR],mname[KSTR],fname[KSTR],card[KSTR];
  char    Frunno[KSTR],Fmname[KSTR];
  Long    hpos,mpos,found;

  Rmat    rm;
  File    F;

  if (AssertStack(3,dostr,dostr,dostr))
     StackError("string","forma?");

  if (!notstopped) return;

/*******************
 * Open Forma File
 *******************/

  get(mname); pop(); /*h#i(string:mname)*/
  get(runno); pop(); /*h#i(string:runno)*/
  get(fname); pop(); /*h#i(string:fname)*/

  hpos = -1;
  mpos = -1;

  if((formap=fopen(fname,"rb"))==NULL){
     found = 0;
     Resultpi(doboolean,&found);
     return;
  }

  strcat(runno,"         ");
  strcat(mname,"         ");

  strcpy(rm.runno,runno);
  strcpy(rm.name, mname);

  F.fptr     = formap;
  F.name     = fname;
  F.type     = "FORMA";
  F.new      = 0;
  F.readonly = 1;

  found = formafind(&rm,&F,hpos,mpos,&nr,&nc);
  if(formap){ fclose(formap); formap=NULL; }

  Resultpi(doboolean,&found); /*h#o(boolean:found)*/
  
}

/*h#f*/ void formadimensions()
/*h# This command is waiting for further documentation.*/
{ DoubleP dp,mp;
  int     i,j,k;
  Long    nr,nc,np,nrec,nread,nread1,nread2;
  Long    position,position1,nmat,nfrec,nfwrd;
  Long    nbytes,type;
  char    runno[KSTR],mname[KSTR],fname[KSTR],card[KSTR];
  char    Frunno[KSTR],Fmname[KSTR];
  Long    hpos,mpos,found;

  Rmat    rm;
  File    F;

  if (!notstopped) return;

  if (AssertStack(3,dostr,dostr,dostr))
     StackError("string","forma?");


/*******************
 * Open Forma File
 *******************/

  get(mname); pop(); /*h#i(string:mname)*/
  get(runno); pop(); /*h#i(string:runno)*/
  get(fname); pop(); /*h#i(string:fname)*/

  hpos = -1;
  mpos = -1;

  if((formap=fopen(fname,"rb"))==NULL){
     found = 0;
     Resultpi(doboolean,&found);
     return;
  }

  strcat(runno,"         ");
  strcat(mname,"         ");

  strcpy(rm.runno,runno);
  strcpy(rm.name, mname);

  F.fptr     = formap;
  F.name     = fname;
  F.type     = "FORMA";
  F.new      = 0;
  F.readonly = 1;

  found = formafind(&rm,&F,hpos,mpos,&nr,&nc);
  if(formap){ fclose(formap); formap=NULL; }

  if(found){
     push(doint,&nr);         /*h#o(int:nr)*/
     Resultpi(doint,&nc);     /*h#o(int:nc)*/
  }
  Resultpi(doboolean,&found); /*h#o(boolean:found)*/
  
}

/*h#f*/ void formarename()
/*h# Rename the run number (runno) and matrix name (mname)
  h# of an individual matrix in a forma file.*/

{ DoubleP dp,mp;
  int     i,j,k;
  Long    nr,nc,np,nrec,nread,nread1,nread2;
  Long    position,position1,nmat,nfrec,nfwrd;
  Long    nbytes,type;
  char    runno1[KSTR],mname1[KSTR];
  char    runno2[KSTR],mname2[KSTR];
  char    fname[KSTR],card[KSTR];
  char    runno[KSTR],mname[KSTR],name[KSTR];
  Long    found;
  FirstH  header1     ;
  Header  header[KHPR];
  Long    hposition,nextrec;

  if (!notstopped) return;

  if (AssertStack(5,dostr,dostr,dostr,dostr,dostr))
     StackError("string","formarename");


/*******************
 * Open Forma File
 *******************/

  get(mname2); pop(); /*h#i(string:mname2)New matrix name*/
  get(runno2); pop(); /*h#i(string:runno2)New run number*/
  get(mname1); pop(); /*h#i(string:mname1)Current matrix name*/
  get(runno1); pop(); /*h#i(string:runno1)Current run number*/
  get(fname);  pop(); /*h#i(string:fname)File name*/

  if((formap=fopen(fname,"rb+"))==NULL){
     found = 0;
     Resultpi(doboolean,&found);
     return;
  }

  strcat(runno1,"         ");
  strcat(mname1,"         ");
  strcat(runno2,"         ");
  strcat(mname2,"         ");

  fseek(formap,0,0);
  fread(&header1,KHPR, 1,formap);

  nmat = header1.nmat;

/*-----------------------------------
      Find header and matrix position
  -----------------------------------*/

  hposition = 0;
  fseek(formap,hposition,0);
  fread( header ,KHPR,KHPR,formap);
  strncpy(runno,runno1,8);
  strncpy(name, mname1,8);

/*----------------------------------------
     Search for run number and matrix name
  ----------------------------------------*/

  k     = 0;
  found = 0;
  for (i=0;((i<nmat)&&(!found));i++) {
     k++;
     if ( k == KHPR ) {
        k = 0;
        nextrec   = header[KHPR-1].dummy2 - 1;
        hposition = KBPRW*(KRWPR*nextrec);
        fseek(formap,hposition,0);
        fread(header,KHPR,KHPR,formap);
     }
     found  = !strncmp(runno,header[k].runno,6);
     found &= !strncmp(name, header[k].name, 6);
  }

  if(found){

     strncpy(header[k].runno,runno2,8);
     strncpy(header[k].name ,mname2,8);

     fseek(formap,hposition,0);
     fwrite(header,KHPR,KHPR,formap);

  }
  Resultpb(doboolean,&found); pop();
  if(formap){ fclose(formap); formap=NULL; }
  
}
