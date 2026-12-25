/***************************************
 Copyright 2015, by Greg Lobser as an
 unpublished work. All rights reserved.
 ***************************************/

#include <stdio.h>
#include <sys/param.h>
#include <sys/types.h>
#include <time.h>

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
// #include <malloc.h>
#include <math.h>
#include "global.h"

#include "ClassBoolean.h"
#include "ClassClass.h"
#include "ClassP.h"
#include "ClassFileio.h"
#include "ClassInt.h"
#include "ClassList.h"
#include "ClassMark.h"
#include "ClassOMatrix.h"
#include "ClassMatrix.h"
#include "ClassName.h"
#include "ClassObj.h"
#include "ClassReal.h"
#include "ClassRoot.h"
#include "ClassSignal.h"
#include "ClassString.h"
#include "ClassTable.h"
#include "ClassUser.h"
#include "ClassVector.h"
#include "ClassXary.h"
#include "ClassExname.h"
#include "ts.h"
#include "must.h"
#include "ssplineP.h"
#include "mfile.h"
#include "lex.h"
#include "wav.h"

extern char *filestknames[];

extern int  SaveStoring;
extern void listrtape();
extern void listwtape();

struct list *LOLD[20];
int dberrval,dbargc,dbnfld,sizeint,sizeInt,sizereal,visibility,ifeditsfull;
Long   maxdisplay,ndisplay,nbands;
int background,notstopped,ifswab;
Long   amoeba_nmax;
double bandfref,bandbref,epsilon,dpi;
char *dbargv[10];
char  datfilname[KSTR],units[10];
char  tag[KSTR],tagparse[KSTR],*tagfield[50];
DictP *Cxstk;

int       nJobs,maxJobs;
MessageP *JobsC[20];
ppointer  JobsD[20];

Long ifreturn;

void sapinit()
{ double r;
  int   i,k,n,Lsize,result;
  char  str[KSTR],Fname2[KSTR+1];
  FILE *fp;

  starttime      = 0;
  sizeint        = sizeof(sizeint);
  sizeInt        = sizeof(sp);
  sizereal       = sizeof(r);
  ifswab         = 0;
  nbands         = 3;
  ifeditsfull    = 0;
  amoeba_nmax    = 500;
  dpi            = 600.0;
  ndisplay       = 30;
  maxdisplay     = 0;
  bandbref       = 1.;
  bandfref       = 125.0*exp((-20.0/3.0)*log(2.0));
  epsilon        = 1.e-12;
  SaveStoring    = 0;
  notstopped     = 1;
  strcpy(units,"eu");
  k11count       = 0;
  nJobs          = 0;
  maxJobs        = 20;
  ifreturn       = 0;

  strcpy(S_lastdefinition,"nothing defined");

  for (i=0; i<20;i++) LOLD[i] = (struct list *)(malloc(sizeof(struct list)));

  for (i=0; i<50;      i++) tagfield[i]     = (char *)malloc(KSTR);
  for (i=0; i<10;      i++) filestknames[i] = (char *)malloc(KSTR);
  for (i=0; i<maxJobs; i++) JobsC[i] = NULL;
  for (i=0; i<maxJobs; i++) JobsD[i] = NULL;

  if((char*)getenv("AMPATH") == NULL){
     system("clear");
     printf("\n");
     printf("------------------------ Warning --------------------------\n");
     printf("- You really need to set an environmental variable AMPATH\n");
     printf("- before you run Aftermath.  This identifies the path where\n");
     printf("- the Aftermath class library is located. If you don't know\n");
     printf("- what this path is on this machine, then you should check\n");
     printf("- with your system administrator.\n");
     printf("-----------------------------------------------------------\n");
     printf("\n");
     /* exit(1); */
  }
  else{
     strcpy(str,(char*)getenv("AMPATH"));
     if(str[strlen(str)-1]!='/') strcat(str,"/");
     strcat(str,"ClassInput.am");
     fscratch = fopen(str,"rb");
     if(fscratch == NULL){
        system("clear");
        printf("\n");
        printf("------------------------ Warning --------------------------\n");
        printf("- Your environmental variable AMPATH appears to be\n");
        printf("- set to the wrong path.  Check with your system\n");
        printf("- administrator for the correct path.\n");
        printf("-----------------------------------------------------------\n");
        printf("\n");
        /* exit(1); */
     }
  }

  if(fscratch){ fclose(fscratch); fscratch=NULL; }

  Cxstk  = (DictP*) malloc(sizeof(*cxstk)*100);
  cxstk  = Cxstk + sizeof(*cxstk);
  stk    = (ppointer) malloc(sizeof(*stk)*20000);
 
  *cxstk++ = NULL; *cxstk = NULL;
  for(i=0; i<10; i++){
     dbargv[i] = (char *)malloc(KSTR);
  }
  dbargc    = 0;
  dbnfld    = 0;
  dberrval  = 0;

  exc     = (Long (*)()) exci;
  newline = knewline;
 
  visibility   = 1;

  globalinit();
  ClassRootInit();
  ClassBooleanInit();
  ClassClassInit();
  ClassExnameInit();
  ClassIntInit();
  ClassListInit();
  ClassMarkInit();
  ClassOMatrixInit();
  ClassMatrixInit();
  ClassNameInit();
  ClassObjInit();
  ClassRealInit();
  ClassSignalInit();
  ClassStringInit();
  ClassTableInit();
  ClassVectorInit();
  ClassXaryInit();
  ClassFileioInit();
  ClassUserInit();
  mustInit();
  wavInit();
  tsInit();
  ssplineInit();
  mfileInit();
  initLex();
  strcpy(windowname,"rectangular");

  sp = 0;
  r  = 0.0;
  Resultpr(doreal,&r);
  spbot = sp;
  
  randomseed   = (time(0))&(0x7fffffff);
  linecount    = 0;
  *datfilname  = '\0';
  background   = 0;
  window       = RectangularWindow;
  windowfactor = 1.0;
  currentbase  = dictexec;
  current      = currentbase;
  *cxstk       = currentbase;

  dcinstall("abread"      ,doexec,abread         ,dictstr);  /*HELP*/
  dcinstall("file"        ,doexec,createfileio   ,dictexec);
  dcinstall("matrix"      ,doexec,matrx          ,dictexec);
  dcinstall("omatrix"     ,doexec,omatrx         ,dictint);
  dcinstall("plt"         ,doexec,plt            ,dictstr);  /*==HELP*/
  dcinstall("pltfile"     ,doexec,pltfile        ,dictstr);  /*==HELP*/
  dcinstall("plttitle"    ,doexec,plttitle       ,dictstr);  /*==HELP*/
  dcinstall("pltxname"    ,doexec,pltxname       ,dictstr);  /*==HELP*/
  dcinstall("pltyname"    ,doexec,pltyname       ,dictstr);  /*==HELP*/
  dcinstall("signal"      ,doexec,sgnl           ,dictint);  /*==HELP*/
  dcinstall("vector"      ,doexec,vctor          ,dictint);  /*==HELP*/

  n = clock();

}
