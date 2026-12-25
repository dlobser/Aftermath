/***************************************
 Copyright 2015, by Greg Lobser as an
 unpublished work. All rights reserved.
 ***************************************/

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
// #include <malloc.h>
#include <math.h>
#include <fcntl.h>
#include <ctype.h>
#include "errormsg.h"

#include "error.h"
#include "global.h"
#include "ClassRoot.h"
#include "ClassList.h"
#include "ClassInt.h"
#include "ClassP.h"
#include "amfork.h"

Long parentid,mprocesses,nprocesses;

void ForkInit()
{
  dcinstall("fork"       , doexec,doFork        , dictexec); /*==HELP*/
  dcinstall("addjob"     , doexec,addJob        , dictexec); /*==HELP*/
  dcinstall("executejobs", doexec,executeJobs   , dictexec); /*==HELP*/
  dcinstall("clearjobs"  , doexec,clearJobs     , dictexec); /*==HELP*/
  dcinstall("killjob"    , doexec,killJob       , dictint ); /*==HELP*/
  dcinstall("mprocesses" , doexec,varmprocesses ,dictexec);  /*==HELP*/
  dcinstall("nprocesses" , doexec,varnprocesses ,dictexec);  /*==HELP*/

  parentid = getpid();
}

void inc_nprocesses()
{ FILE *ffork;
  char  fname[256];

  sprintf(fname,"/tmp/fork.%ld",parentid);

  ffork = fopen(fname,"rb+");

  if(ffork==NULL){
     ffork = fopen(fname,"wb");
     nprocesses = 2;
     fwrite(&nprocesses,sizeof(Long),1,ffork);
     if(ffork){ fclose(ffork); ffork=NULL; }
  }
  else{
     fread(&nprocesses,sizeof(Long),1,ffork);
     nprocesses++;
     fseek(ffork,0,0);
     fwrite(&nprocesses,sizeof(Long),1,ffork);
     if(ffork){ fclose(ffork); ffork=NULL; }
  }
}

void dec_nprocesses()
{ FILE *ffork;
  char  fname[256];

  sprintf(fname,"/tmp/fork.%ld",parentid);

  ffork = fopen(fname,"rb+");

  if(ffork==NULL){
     ffork = fopen(fname,"wb");
     nprocesses = 1;
     fwrite(&nprocesses,sizeof(Long),1,ffork);
     if(ffork){ fclose(ffork); ffork=NULL; }
  }
  else{
     fread(&nprocesses,sizeof(Long),1,ffork);
     nprocesses--;
     if(nprocesses<1) nprocesses = 1;
     fseek(ffork,0,0);
     fwrite(&nprocesses,sizeof(Long),1,ffork);
     if(ffork){ fclose(ffork); ffork=NULL; }
  }
}

/*h#f*/ void doFork()
/*h# This command is waiting for further documentation.*/
{ ListP     L;
  struct message *c;
  Long            tst;
  ppointer        d;
  int             pid;
  char            fname[256];
  FILE           *ffork;

  c = (struct message *)(*spc(sp));
  d = spd(sp);
  pop(); /*h#i(xlist:func)*/

  sprintf(fname,"/tmp/fork.%ld",parentid);
  ffork = fopen(fname,"rb+");
  if(ffork==NULL) nprocesses = 1;
  else{
     fread(&nprocesses,sizeof(Long),1,ffork);
     if(ffork){ fclose(ffork); ffork=NULL; }
  }

  if(nprocesses<mprocesses){
     inc_nprocesses();
     pid = fork();
     if(pid==0){
        cxpush(ctx(1,&tst));
        (c->exc)(c,d,NULL);
        cxpop();
        dec_nprocesses();
        _exit(0);
     }
  }
  else{
     cxpush(ctx(1,&tst));
     (c->exc)(c,d,NULL);
     cxpop();
  }
}

/*h#f*/ void addJob()
/*h# This command is waiting for further documentation.*/
{ int i;
  MessageP *c;
  ppointer  d;


  c = (MessageP*)(*spc(sp));
  d = spd(sp);
  pop(); /*h#i(xlist:func)*/

  i=0;
  while((JobsC[i]!=NULL)&&(i<maxJobs)) i++;

  if(i<maxJobs){
     nJobs++;
     JobsC[i] = c;
     JobsD[i] = d;
  }
  else{
     i = -1;
  }
  Resultpi(doint,&i); /*h#o(int:ijob)*/
}

/*h#f*/ void executeJobs()
/*h# This command is waiting for further documentation.*/
{ int       i;
  Long      b;
  MessageP  *c;
  ppointer  d;

  for(i=0; i<maxJobs; i++){
     c = JobsC[i];
     if(c!=NULL){
        d = JobsD[i];
        ((*c)->exc)(c,d,NULL);
        b = 1;
        if(test(0,doboolean)){ 
           get(&b); pop();
        }
        if(b){
           JobsC[i] = NULL;
           JobsD[i] = NULL;
           nJobs--;
           if(nJobs<0) nJobs = 0;      
        }
     }
  }
}

/*h#f*/ void clearJobs()
/*h# This command is waiting for further documentation.*/
{ int i;

  for(i=0; i<maxJobs; i++){
     JobsC[i] = NULL;
     JobsD[i] = NULL;
  }
}

/*h#f*/ void killJob()
/*h# This command is waiting for further documentation.*/
{ int i;

  get(&i); pop(); /*h#i(int:ijob)*/

  if((i>=0)&&(i<maxJobs)){
     JobsC[i] = NULL;
     JobsD[i] = NULL;
  }
}
  
/*h#f*/ void varmprocesses()
/*h# This command is waiting for documentation.*/
{ if (storing){

     if (AssertStack(1,doint)) StackError("root","mprocesses");

     get(&mprocesses); pop();  /*h#A1(int:mprocesses)*/

     storing=0;
  }
  else Resultpi(doint,&mprocesses); /*h#ob1(int:mprocesses)*/
}

/*h#f*/ void varnprocesses()
/*h# This command is waiting for further documentation.*/
{ FILE *ffork;
  char  fname[256];

  sprintf(fname,"/tmp/fork.%ld",parentid);

  ffork = fopen(fname,"rb+");

  if(ffork==NULL) nprocesses = 1;
  else{
     fread(&nprocesses,sizeof(Long),1,ffork);
     if(ffork){ fclose(ffork); ffork=NULL; }
  }
  Resultpi(doint,&nprocesses); /*h#o(int:nprocesses)*/
}

