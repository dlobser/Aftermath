/***************************************
 Copyright 2015, by Greg Lobser as an
 unpublished work. All rights reserved.
 ***************************************/

#include <stdio.h>
#include <stdlib.h>
// #include <malloc.h>
#include <math.h>
#include <string.h>
#include <ctype.h>
#include <sys/types.h>
#include <sys/time.h>
/* #include <poll.h> */
#include <signal.h>
#include <errno.h>
/*
#include <unistd.h>
*/
#include "errormsg.h"
#include "ClassRoot.h"
#include "ClassString.h"
#include "ClassSignal.h"
#include "ClassVector.h"
#include "ClassFileioP.h"
#include "ClassFileio.h"
#include "ClassStringP.h"
#include "ClassOMatrixP.h"
#include "amfork.h"
#include "global.h"

#include "must.h"

DictP    dictfileio;
MessageP dofileio;

#define MAXNSIG    2048
#define MLISTEN      50
#define SIGNALTYPE    1
#define VECTORTYPE    2

int     Listenup[MLISTEN];
FileioP Listenupf[MLISTEN];
int     timeradded;

/* struct itimerval talarm,zalarm; */

void ClassFileioInit()
{ int i;
  dofileio    = (pmsg)malloc(sizeof(*dofileio));

  dofileio->get    = getfileio;
  dofileio->put    = putfileio;
  dofileio->prn    = prnfileio;
  dofileio->id     = idfileio;
  dofileio->exc    = excfileio;
  dofileio->ctx    = ctxfileio;
  dofileio->cmp    = cmpfileio;

  dictfileio = dcobj1(NULL,NULL,NULL);

  dcinstall("appendfile"    ,doexec,appendfile      ,dictstr);
  dcinstall("close"         ,doexec,closefile       ,dictfileio);
  dcinstall("concat"        ,doexec,concat          ,dictstr);
  dcinstall("demultiplex"   ,doexec,demultiplex     ,dictfileio);
  dcinstall("eof"           ,doexec,getendoffile    ,dictfileio);
  dcinstall("eol"           ,doexec,getendoflines   ,dictfileio);
  dcinstall("nbytes"        ,doexec,nbytesfile      ,dictfileio);
  dcinstall("findnext"      ,doexec,getnext         ,dictfileio);
  dcinstall("look"          ,doexec,lookfile        ,dictfileio);
  dcinstall("nextline"      ,doexec,gotonextline    ,dictfileio);
  dcinstall("nlines"        ,doexec,nlinesfile      ,dictfileio);
  dcinstall("open?"         ,doexec,ifopenfile      ,dictfileio);
  dcinstall("opena"         ,doexec,openafile       ,dictfileio);
  dcinstall("openp"         ,doexec,openpfile       ,dictfileio);
  dcinstall("openpr"        ,doexec,openprfile      ,dictfileio);
  dcinstall("openr"         ,doexec,openrfile       ,dictfileio);
  dcinstall("openw"         ,doexec,openwfile       ,dictfileio);
  dcinstall("parse"         ,doexec,parsechars      ,dictfileio);
  dcinstall("read"          ,doexec,readfile        ,dictfileio);
  dcinstall("readchars"     ,doexec,readfilechars   ,dictfileio);
  dcinstall("readi16"       ,doexec,readfileI16     ,dictfileio);
  dcinstall("readi16s"      ,doexec,readfileI16s    ,dictfileio);
  dcinstall("readi32"       ,doexec,readfileI32     ,dictfileio);
  dcinstall("readi32s"      ,doexec,readfileI32s    ,dictfileio);
  dcinstall("nreadi16"      ,doexec,readfileNI16    ,dictfileio);
  dcinstall("nreadi16s"     ,doexec,readfileNI16s   ,dictfileio);
  dcinstall("nreadi32"      ,doexec,readfileNI32    ,dictfileio);
  dcinstall("nreadi32s"     ,doexec,readfileNI32s   ,dictfileio);
  dcinstall("readr32"       ,doexec,readfileR32     ,dictfileio);
  dcinstall("readr32s"      ,doexec,readfileR32s    ,dictfileio);
  dcinstall("readr64"       ,doexec,readfileR64     ,dictfileio);
  dcinstall("readr64s"      ,doexec,readfileR64s    ,dictfileio);
  dcinstall("readwrd"       ,doexec,readfileWrd     ,dictfileio);
  dcinstall("seek"          ,doexec,seekfile        ,dictfileio);
  dcinstall("startline"     ,doexec,gotostartline   ,dictfileio);
  dcinstall("tell"          ,doexec,tellfile        ,dictfileio);
  dcinstall("writebyte"     ,doexec,writefilebyte   ,dictfileio);
  dcinstall("writei16"      ,doexec,writefileI16    ,dictfileio);
  dcinstall("writei32"      ,doexec,writefileI32    ,dictfileio);

  for(i=0; i<MLISTEN; i++){
     Listenup[i]  = -1;
     Listenupf[i] = NULL;
  }
/*
  talarm.it_value.tv_sec     = 0;
  talarm.it_value.tv_usec    = 50000;
  talarm.it_interval.tv_sec  = 0;
  talarm.it_interval.tv_usec = 0;
  zalarm.it_value.tv_sec  = 0;
  zalarm.it_value.tv_usec = 0;
*/
}

/********** Class Methods **********/

void getfileio(f)
FileioP *f;
{ *f = (FileioP)(spd(sp)); }

void putfileio()
{}

CharP prnfileio()
{ static char st[40];
  FileioP f;
  f = (FileioP)(spd(sp));
  sprintf(st,"<File:%s>",f->fname);
  return(st);
}

CharP idfileio()
{ return("fileio"); }

void excfileio(c,d)
MessageP c;
ppointer *d;
{ FileioP f;
  char    s[KSTR];
  if (storing){
     if (AssertStack(1,dostr,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL)) cnvs();
     f = (FileioP)d;
     if(f->ifopenw){
        get(s); pop();
        fprintf(f->fpw,"%s\n",s);
        fflush(f->fpw);
     }
     else if(f->ifprocess && f->fpw){
        get(s); pop();
        fprintf(f->fpw,"%s\n",s);
        fflush(f->fpw);
     }
     else{
        sprintf(s,"File not open for writing!\n");
        printa(s);
        dostop();
        return;
     }
     if(rstoring) push(c,d);
  }
  else{
     push(c,d);
  }
  storing  = 0;
  rstoring = 0;
}

DictP ctxfileio()
{ return(dictfileio); }

Long  cmpfileio()
{ Long x,y;

  get(&y); pop();
  get(&x); pop();

  if (x==y) return(0);
  else if(x<y) return(-1);
  else return(1);
}

/********** Local Functions **********/
/********** Installed Functions **********/

/*###*/ FileioP fileioobject()
{ FileioP f;
  if((f=(FileioP)(malloc(sizeof(*f))))!=NULL){
    strcpy(f->fname,"");
    f->fpw = NULL;
    f->fpr = NULL;
    f->ifopenr   = 0;
    f->ifopenw   = 0;
    f->ifprocess = 0;
    return(f);
  }
  else {
    printa("Unable to allocate memory for this fileio.\n");
    dostop(); return(NULL);
  }
}

/*h#f*/ void createfileio()
/*h# Create a new file object.*/
{ FileioP f;
  
  f = fileioobject();
  Resultp(dofileio,f); /*h#o(fileio:f)*/
}

/*h#f*/ void openafile()
/*h# Open a file object for appending.*/
{ FileioP f;
  char    s[KSTR];
  
  if (AssertStack(2,dostr,dofileio,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL)) StackError("fileio","openw");

  get(&f); pop(); /*h#i(fileio:f)File object*/
  get(s ); pop(); /*h#i(string:Fname)File name*/

  if(f->ifopenr || f->ifopenw){ fclose(f->fpw); f->fpw=NULL; }

  strcpy(f->fname,s);
  f->fpw       = fopen(f->fname,"ab");
  f->ifopenw   = 1;
  f->ifopenr   = 0;
  f->ifprocess = 0;
  f->EOL       = 0;
  f->EOFILE    = 0;

  Result(dofileio,f); /*h#o(fileio:f)*/
}

/*h#f*/ void openwfile()
/*h# Open a file object for writing.*/
{ FileioP f;
  char    s[KSTR];
  
  if (AssertStack(2,dostr,dofileio,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL)) StackError("fileio","openw");

  get(&f); pop(); /*h#i(fileio:f)File object*/
  get(s ); pop(); /*h#i(string:Fname)File name*/

  if(f->ifopenr || f->ifopenw){ fclose(f->fpw); f->fpw=NULL; }

  strcpy(f->fname,s);
  f->fpw       = fopen(f->fname,"wb");
  f->ifopenw   = 1;
  f->ifopenr   = 0;
  f->ifprocess = 0;
  f->EOL       = 0;
  f->EOFILE    = 0;

  Result(dofileio,f); /*h#o(fileio:f)*/
}

/*h#f*/ void ifopenfile()
/*h# Check if a file is open.*/
{ FileioP f;
  long    t;
  
  get(&f); pop(); /*h#i(fileio:f)File object*/

  if(f->ifopenr || f->ifopenw || f->ifprocess) t=1; else t=0;

  Resultpi(doboolean,&t);
}

/*h#f*/ void openpfile()
/*h# Open a pipe for writing.*/
{ FileioP f;
  char    s[KSTR];
  
  if (AssertStack(2,dostr,dofileio,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL)) StackError("fileio","openp");

  get(&f); pop(); /*h#i(fileio:f)File object*/
  get(s ); pop(); /*h#i(string:Fname)File name*/

  if(f->ifopenr || f->ifopenw){ fclose(f->fpw); f->fpw=NULL; }

  strcpy(f->fname,s);
  f->fpw       = f->fpr = popen(f->fname,"w");
  f->fpr       = 0;
  f->ifopenw   = 0;
  f->ifopenr   = 0;
  f->ifprocess = 1;

  Result(dofileio,f); /*h#o(fileio:f)*/
}

/*h#f*/ void openprfile()
/*h# Open a pipe for reading.*/
{ FileioP f;
  char    s[KSTR];
  
  if (AssertStack(2,dostr,dofileio,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL)) StackError("fileio","openpr");

  get(&f); pop(); /*h#i(fileio:f)File object*/
  get(s ); pop(); /*h#i(string:Fname)File name*/

  if(f->ifopenr || f->ifopenw){ fclose(f->fpr); f->fpr=NULL; }

  strcpy(f->fname,s);
  f->fpr       = popen(f->fname,"r");
  f->fpw       = 0;
  f->ifopenw   = 0;
  f->ifopenr   = 0;
  f->ifprocess = 1;

  Result(dofileio,f); /*h#o(fileio:f)*/
}

/*h#f*/ void appendfile()
/*h# Append one file to another. Files are both opened*/
/*h# and then closed when done.*/
{ char S1[KSTR],S2[KSTR],s[KSTR];
  FILE *f1,*f2;
  Long i,n;

  if (AssertStack(2,dostr,dostr,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL)) StackError("string","append");

  get(S2); pop();  /*h#i(string:S2)Open file for reading.*/
  get(S1); pop();  /*h#i(string:S1)Open file for append to receive the contents of f2.*/

  if(!(f1=fopen(S1,"ab"))){
     sprintf(s,"appendfile:  Unable to open first file for append. Stopping.\n");
     printa(s);
     dostop();
     return;
  }

  if(!(f2=fopen(S2,"r"))){
     sprintf(s,"appendfile:  Unable to open second file for reading. Stopping.\n");
     printa(s);
     dostop();
     return;
  }

  fseek(f1,0,2);
  fseek(f2,0,2);  n = ftell(f2);
  fseek(f2,0,0);

  for(i=0; i<n; i++) fputc(fgetc(f2),f1);

  fclose(f2);
  fclose(f1);
}

/*h#f*/ void closefile()
/*h# Close a file object.*/
{ FileioP f;
  int i;
  
  get(&f); pop(); /*h#i(fileio:f)*/

  if(f->ifprocess){ pclose(f->fpw); f->fpr=NULL; f->fpw=NULL; }
  if(f->ifopenw  ){ fclose(f->fpw); f->fpw=NULL; }
  if(f->ifopenr  ){ fclose(f->fpr); f->fpr=NULL; }
  
  strcpy(f->fname,"");
  f->ifopenw   = 0;
  f->ifopenr   = 0;
  f->ifprocess = 0;

  Result(dofileio,f); /*h#o(fileio:f)*/

}

/*h#f*/ void openrfile()
/*h# Open a file for reading.*/
{ FileioP f;
  char    s[KSTR];
  
  if (AssertStack(2,dostr,dofileio,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL)) StackError("fileio","openr");

  get(&f); pop(); /*h#i(fileio:f)File object*/
  get(s ); pop(); /*h#i(string:Fname)File name*/

  if(f->ifopenr || f->ifopenw){ fclose(f->fpr); f->fpr=NULL; }

  strcpy(f->fname,s);
  f->fpr       = fopen(f->fname,"rb");

  f->EOL    = 0;
  f->EOFILE = 0;
  if(!(f->fpr)) strcpy(f->fname,"");
  else{
     f->ifopenr   = 1;
     f->ifopenw   = 0;
     f->ifprocess = 0;
  }

  Result(dofileio,f); /*h#o(fileio:f)*/
}

/*h#f*/ void readfile()
/*h# Read a line of text from a file.*/
{ FileioP f;
  char    s[KSTR],s1[KSTR],*sp,*sp1,c;
  int i,k,p,n;
  
  get(&f); pop(); /*h#i(fileio:f)*/

  if(f->ifopenr){
        sp = fgets(s,KSTR-1,f->fpr);
        s[strlen(s)-1] = 0;
        n = strlen(s);
        if(n>0){
           if(!isprint(s[strlen(s)-1])) s[strlen(s)-1]=0;
        }
        if(sp!=NULL) ioerror=0; else ioerror=1;
     if(!ioerror) Resultp(dostr,s); else Result(dostr,s); /*h#o(string:s)*/
  }
  else if(f->ifprocess && f->fpr){
        sp = fgets(s,KSTR-1,f->fpr);
        s[strlen(s)-1] = 0;
        n = strlen(s);
        if(n>0){
           if(!isprint(s[strlen(s)-1])) s[strlen(s)-1]=0;
        }
        if(sp!=NULL) ioerror=0; else ioerror=1;
     if(!ioerror) Resultp(dostr,s); else Result(dostr,s); /*h#o(string:s)*/
  }
  else {
    printa("File not open for reading.\n");
    dostop(); return;
  }
}

/*h#f*/ void parsechars()
/*h# Read a max of n characters from a file until a delimiter
  h# character is encountered.*/
{ static  long n;
  FileioP f;
  char    sd[KSTR],s[8192],w[KSTR],*sp,*wp;
  long    i;
  int     firstc,lastc;
  
  if (AssertStack(2,dostr,dofileio,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL)) StackError("fileio","parse");

  get(&f); pop(); /*h#i(fileio:f)*/
  get(sd); pop(); /*h#i(string:Del)*/

  if(f->ifopenr){
     sp = fgets(s,8192,f->fpr);
     i = strlen(s)-1;
     while((i>0)&&(!isprint(s[i]))) i--;
     i++;
     s[i] = '\0';
  }
  else {
    printa("File not open for reading.\n");
    dostop(); return;
  }

  n = 0;
  if(sp==NULL){ioerror=1; ifinclosed=1; } /*h#o(string:s)*/
  else{
     sp = s;
     wp = w;
     while(*sp){
        while((*sp) &&  strchr(sd,*sp)) sp++;
        while((*sp) && !strchr(sd,*sp)) if(isprint(*sp)) *wp++ = *sp++; else sp++;
        *wp = 0;
        wp  = w;
        if(*wp){n++; push(dostr,w); }
     }

  }
  if((strlen(s)>0)&&(n==0)) n=1;
  Result(doint,&n);
} 

/*h#f*/ void readfilechars()
/*h# Read n characters from a file, and return it as a string.*/
{ FileioP f;
  char    s[KSTR+1],s1[KSTR+1],*sp,*sp1,c;
  long    n,nread;
  
  if (AssertStack(2,doint,dofileio,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL)) StackError("fileio","readchars");

  get(&f); pop(); /*h#i(fileio:f)*/
  get(&n); pop(); /*h#i(int:n)*/

  if(n>KSTR) n = KSTR;

  sp = s;
  if(f->ifopenr){
     nread = fread(sp,1,n,f->fpr);
     s[n]    =0;
     s[nread]=0;
     Resultp(dostr,s); /*h#o(string:s)*/
  }
  else {
    printa("File not open for reading.\n");
    dostop(); return;
  }
}

/*h#f*/ void seekfile()
/*h# Move to a position in a file.*/
{ FileioP f;
  Long     i1,i2;

  if (AssertStack(3,doint,doint,dofileio,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL)) StackError("fileio","seek");

  get(&f); pop(); /*h#i(fileio:f)*/

  if(f->ifopenr || f->ifopenw){
     get(&i2); pop(); /*h#i(int:i2)*/
     get(&i1); pop(); /*h#i(int:i1)*/
     fseek(f->fpr,i1,i2);
  }
}

/*h#f*/ void tellfile()
/*h# Return the current position in a file.*/
{ FileioP f;
  Long     pos;

  get(&f); pop(); /*h#i(fileio:f)*/

  pos = -1;

  if(f->ifopenr)      pos = ftell(f->fpr);
  else if(f->ifopenw) pos = ftell(f->fpw);

  Resultp(doint,&pos); /*h#o(int:pos)*/

}

/*h#f*/ void writefilebyte()
/*h# Write a byte to a file.*/
{ FileioP f;
  char          s[KSTR];
  Long           i;
  unsigned char b;
  
  if (AssertStack(2,doint,dofileio,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL)) StackError("fileio","writebyte");

  get(&f); pop(); /*h#i(fileio:f)*/

  if(f->ifopenw){
     get(&i); pop(); /*h#i(int:i)*/
     b = (unsigned char)(i&255);
     fwrite(&b,1,1,f->fpw);
     fflush(f->fpw);
  }
  else if(f->ifprocess && f->fpw){
     get(&i); pop();
     b = (unsigned char)(i&255);
     fwrite(&b,1,1,f->fpw);
     fflush(f->fpw);
  }
  else{
     sprintf(s,"File not open for writing!\n");
     printa(s);
     dostop();
     return;
  }
}

/*h#f*/ void writefilechars()
/*h# Write the contents of a string to a file without
     the terminating zero.*/
{ FileioP f;
  char    s[KSTR+1],s1[KSTR+1],*sp,*sp1,c;
  long    n;
  
  if (AssertStack(2,dostr,dofileio,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL)) StackError("fileio","writechars");

  get(&f); pop(); /*h#i(fileio:f)*/

  if(f->ifopenw){
     get(s); pop(); /*h#i(str:s)*/
     fwrite(s,1,strlen(s),f->fpw);
     fflush(f->fpw);
  }
  else if(f->ifprocess && f->fpw){
     get(s); pop();
     fwrite(s,1,strlen(s),f->fpw);
     fflush(f->fpw);
  }
  else{
     sprintf(s,"File not open for writing!\n");
     printa(s);
     dostop();
     return;
  }
}

/*h#f*/ void writefileI16()
/*h# Write a 16-bit integer.*/
{ FileioP f;
  char          s[KSTR];
  Long          i;
  int           j;
  unsigned char b;
  
  if (AssertStack(2,doint,dofileio,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL)) StackError("fileio","writei16");

  get(&f); pop(); /*h#i(fileio:f)*/

  if(f->ifopenw){
     get(&i); pop(); /*h#i(int:i)*/
     j = i&0xffff;
     fwrite(&j,2,1,f->fpw);
     fflush(f->fpw);
  }
  else if(f->ifprocess && f->fpw){
     get(&i); pop();
     j = i&0xffff;
     fwrite(&j,2,1,f->fpw);
     fflush(f->fpw);
  }
  else{
     sprintf(s,"File not open for writing!\n");
     printa(s);
     dostop();
     return;
  }
}

/*h#f*/ void writefileI32()
/*h# Write a 32-bit integer.*/
{ FileioP f;
  char          s[KSTR];
  Long          i;
  int           j;
  unsigned char b;
  
  if (AssertStack(2,doint,dofileio,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL)) StackError("fileio","writei32");

  get(&f); pop(); /*h#i(fileio:f)*/

  if(f->ifopenw){
     get(&i); pop(); /*h#i(int:i)*/
     j = (int)i;
     fwrite(&j,4,1,f->fpw);
     fflush(f->fpw);
  }
  else if(f->ifprocess && f->fpw){
     get(&i); pop();
     j = (int)i;
     fwrite(&j,4,1,f->fpw);
     fflush(f->fpw);
  }
  else{
     sprintf(s,"File not open for writing!\n");
     printa(s);
     dostop();
     return;
  }
}

/*h#f*/ void readfileI16()
/*h# Read a 16-bit integer from a file.*/
{ FileioP f;
  char    s[KSTR],s1[KSTR],*sp,*sp1,c;
  short int k;
  long      i;
  
  get(&f); pop(); /*h#i(fileio:f)*/

  k=0;
  if(f->ifopenr){
     fread(&k,2,1,f->fpr); i = (long)k;
     ioerror = feof(f->fpr);
     if(!ioerror) Resultp(doint,&i); else Result(doint,&i); /*h#o(int:i)*/
  }
  else {
    printa("File not open for reading.\n");
    dostop(); return;
  }
}

/*h#f*/ void readfileI16s()
/*h# Read a 16-bit integer from a file, and swap bytes.*/
{ FileioP f;
  char    s[KSTR],s1[KSTR],*sp,*sp1,c;
  short int k;
  long      i;
  
  get(&f); pop(); /*h#i(fileio:f)*/

  k=0;
  if(f->ifopenr){
     fread(&k,2,1,f->fpr);
     ioerror = feof(f->fpr);
     swab2(&k);
     i = (long)k;
     if(!ioerror) Resultp(doint,&i); else Result(doint,&i); /*h#o(int:i)*/
  }
  else {
    printa("File not open for reading.\n");
    dostop(); return;
  }
}

/*h#f*/ void readfileI32()
/*h# Read a 32-bit integer from a file.*/
{ FileioP f;
  char    s[KSTR],s1[KSTR],*sp,*sp1,c;
  int     i,k,p,n;
  long    kl;
  
  get(&f); pop(); /*h#i(fileio:f)*/

  k=0;
  if(f->ifopenr){
     fread(&k,4,1,f->fpr);
     kl = (long)k;
     ioerror = feof(f->fpr);
     if(!ioerror) Resultp(doint,&kl); else Result(doint,&kl); /*h#o(int:k)*/
  }
  else if(f->ifprocess && f->fpr){
     fread(&k,4,1,f->fpr);
     kl = (long)k;
     ioerror = feof(f->fpr);
     if(!ioerror) Resultp(doint,&kl); else Result(doint,&kl); /*h#o(int:k)*/
  }
  else {
    printa("File not open for reading.\n");
    dostop(); return;
  }
}

/*h#f*/ void readfileI32s()
/*h# Read a 32-bit integer from a file, and swap bytes.*/
{ FileioP f;
  char    s[KSTR],s1[KSTR],*sp,*sp1,c;
  int     i,p,n,k;
  static long kl;
  
  get(&f); pop(); /*h#i(fileio:f)*/

  k=0;
  if(f->ifopenr){
     fread(&k,4,1,f->fpr);
     ioerror = feof(f->fpr);
     swab4(&k);
     kl = (long)k;
     if(!ioerror) Resultp(doint,&kl); else Result(doint,&kl); /*h#o(int:k)*/
  }
  else if(f->ifprocess && f->fpr){
     fread(&k,4,1,f->fpr);
     ioerror = feof(f->fpr);
     swab4(&k);
     kl = (long)k;
     if(!ioerror) Resultp(doint,&kl); else Result(doint,&kl); /*h#o(int:k)*/
  }
  else {
    printa("File not open for reading.\n");
    dostop(); return;
  }
}

/*h#f*/ void readfileNI16()
/*h# Read n 16-bit integers from a file.*/
{ FileioP   f;
  SignalP   x;
  OMatrixP   m;
  DoubleP   xp;
  char      s[KSTR],s1[KSTR],*sp,*sp1,c;
  short int k;
  long      i,p,n,nmax;
  long      pos1,pos2;
  
  get(&f); pop(); /*h#i(fileio:f)*/

  if(test(0,dosignal)){
     get(&x); pop(); /*h#i(signal:x)*/
     get(&n); pop(); /*h#i(int:n)*/
     xp = x->data;
     k=0;
     if(f->ifopenr){
        pos1 = ftell(f->fpr);
        fseek(f->fpr,0,2);
        pos2 = ftell(f->fpr);
        fseek(f->fpr,pos1,0);
        nmax = (pos2-pos1)/2;
        if(n>nmax ) n = nmax;
        if(n>x->mp) n = x->mp;
        for(i=0; i<n; i++){
           fread(&k,2,1,f->fpr);
           *xp++ = (double)k;
        }
        x->t1 = 0.0;
        x->dt = 1.0;
        x->np = n;
        Result(dosignal,x); /*h#o(signal:x)*/
     }
  }
  else if(test(0,doomatrix)){
     get(&m); pop(); /*h#i(matrix:m)*/
     get(&n); pop(); /*h#i(int:n)*/
     xp = m->data;
     k=0;
     if(f->ifopenr){
        pos1 = ftell(f->fpr);
        fseek(f->fpr,0,2);
        pos2 = ftell(f->fpr);
        fseek(f->fpr,pos1,0);
        nmax = (pos2-pos1)/2;
        if(n>nmax ) n = nmax;
        if(n>m->mp) n = m->mp;
        for(i=0; i<n; i++){
           fread(&k,2,1,f->fpr);
           *xp++ = (double)k;
        }
        m->nr = n;
        m->nc = 1;
        Result(doomatrix,m); /*h#o(matrix:m)*/
     }
  }
  else{
    printa("File not open for reading.\n");
    dostop(); return;
  }
}

/*h#f*/ void readfileNI16s()
/*h# Read n 16-bit integers from a file, and swap bytes.*/
{ FileioP   f;
  SignalP   x;
  OMatrixP   m;
  DoubleP   xp;
  char      s[KSTR],s1[KSTR],*sp,*sp1,c;
  short int k;
  long      i,p,n,nmax;
  long      pos1,pos2;
  
  get(&f); pop(); /*h#i(fileio:f)*/

  if(test(0,dosignal)){
     get(&x); pop(); /*h#i(signal:x)*/
     get(&n); pop(); /*h#i(int:n)*/
     xp = x->data;
     k=0;
     if(f->ifopenr){
        pos1 = ftell(f->fpr);
        fseek(f->fpr,0,2);
        pos2 = ftell(f->fpr);
        fseek(f->fpr,pos1,0);
        nmax = (pos2-pos1)/2;
        if(n>nmax ) n = nmax;
        if(n>x->mp) n = x->mp;
        for(i=0; i<n; i++){
           fread(&k,2,1,f->fpr);
           swab2(&k);
           *xp++ = (double)k;
        }
        x->t1 = 0.0;
        x->dt = 1.0;
        x->np = n;
        Result(dosignal,x); /*h#o(signal:x)*/
     }
  }
  else if(test(0,doomatrix)){
     get(&m); pop(); /*h#i(matrix:m)*/
     get(&n); pop(); /*h#i(int:n)*/
     xp = m->data;
     k=0;
     if(f->ifopenr){
        pos1 = ftell(f->fpr);
        fseek(f->fpr,0,2);
        pos2 = ftell(f->fpr);
        fseek(f->fpr,pos1,0);
        nmax = (pos2-pos1)/2;
        if(n>nmax ) n = nmax;
        if(n>m->mp) n = m->mp;
        for(i=0; i<n; i++){
           fread(&k,2,1,f->fpr);
           swab2(&k);
           *xp++ = (double)k;
        }
        m->nr = n;
        m->nc = 1;
        Result(doomatrix,m); /*h#o(matrix:m)*/
     }
  }
  else{
    printa("File not open for reading.\n");
    dostop(); return;
  }
}

/*h#f*/ void readfileNI32()
/*h# Read n 32-bit integers from a file.*/
{ FileioP f;
  SignalP x;
  OMatrixP m;
  DoubleP xp;
  char    s[KSTR],s1[KSTR],*sp,*sp1,c;
  long    i,k,p,n,nmax;
  long    pos1,pos2;
  
  get(&f); pop(); /*h#i(fileio:f)*/

  if(test(0,dosignal)){
     get(&x); pop(); /*h#i(signal:x)*/
     get(&n); pop(); /*h#i(int:n)*/
     xp = x->data;
     k=0;
     if(f->ifopenr){
        pos1 = ftell(f->fpr);
        fseek(f->fpr,0,2);
        pos2 = ftell(f->fpr);
        fseek(f->fpr,pos1,0);
        nmax = (pos2-pos1)/4;
        if(n>nmax ) n = nmax;
        if(n>x->mp) n = x->mp;
        for(i=0; i<n; i++){
           fread(&k,4,1,f->fpr);
           *xp++ = (double)k;
        }
        x->t1 = 0.0;
        x->dt = 1.0;
        x->np = n;
        Result(dosignal,x); /*h#o(signal:x)*/
     }
  }
  else if(test(0,doomatrix)){
     get(&m); pop(); /*h#i(matrix:m)*/
     get(&n); pop(); /*h#i(int:n)*/
     xp = m->data;
     k=0;
     if(f->ifopenr){
        pos1 = ftell(f->fpr);
        fseek(f->fpr,0,2);
        pos2 = ftell(f->fpr);
        fseek(f->fpr,pos1,0);
        nmax = (pos2-pos1)/4;
        if(n>nmax ) n = nmax;
        if(n>m->mp) n = m->mp;
        for(i=0; i<n; i++){
           fread(&k,4,1,f->fpr);
           *xp++ = (double)k;
        }
        m->nr = n;
        m->nc = 1;
        Result(doomatrix,m); /*h#o(matrix:m)*/
     }
  }
  else{
    printa("File not open for reading.\n");
    dostop(); return;
  }
}

/*h#f*/ void readfileNI32s()
/*h# Read n 32-bit integers from a file, and swap bytes.*/
{ FileioP f;
  SignalP x;
  OMatrixP m;
  DoubleP xp;
  char    s[KSTR],s1[KSTR],*sp,*sp1,c;
  long    i,k,p,n,nmax;
  long    pos1,pos2;

  get(&f); pop(); /*h#i(fileio:f)*/

  if(test(0,dosignal)){
     get(&x); pop(); /*h#i(signal:x)*/
     get(&n); pop(); /*h#i(int:n)*/
     xp = x->data;
     k=0;
     if(f->ifopenr){
        pos1 = ftell(f->fpr);
        fseek(f->fpr,0,2);
        pos2 = ftell(f->fpr);
        fseek(f->fpr,pos1,0);
        nmax = (pos2-pos1)/4;
        if(n>nmax ) n = nmax;
        if(n>x->mp) n = x->mp;
        for(i=0; i<n; i++){
           fread(&k,4,1,f->fpr);
           swab4(&k);
           *xp++ = (double)k;
        }
        x->t1 = 0.0;
        x->dt = 1.0;
        x->np = n;
        Result(dosignal,x); /*h#o(signal:x)*/
     }
  }
  else if(test(0,doomatrix)){
     get(&m); pop(); /*h#i(matrix:m)*/
     get(&n); pop(); /*h#i(int:n)*/
     xp = m->data;
     k=0;
     if(f->ifopenr){
        pos1 = ftell(f->fpr);
        fseek(f->fpr,0,2);
        pos2 = ftell(f->fpr);
        fseek(f->fpr,pos1,0);
        nmax = (pos2-pos1)/4;
        if(n>nmax ) n = nmax;
        if(n>m->mp) n = m->mp;
        for(i=0; i<n; i++){
           fread(&k,4,1,f->fpr);
           swab4(&k);
           *xp++ = (double)k;
        }
        m->nr = n;
        m->nc = 1;
        Result(doomatrix,m); /*h#o(matrix:m)*/
     }
  }
  else{
    printa("File not open for reading.\n");
    dostop(); return;
  }
}

/*h#f*/ void readfileR32()
/*h# Read a floating point number from file.*/
{ FileioP f;
  char    s[KSTR],s1[KSTR],*sp,*sp1,c;
  int i,k,p,n;
  float   rf;
  double  rd;
  
  get(&f); pop(); /*h#i(fileio:f)*/

  rd=0;
  if(f->ifopenr){
     fread(&rf,sizeof(float),1,f->fpr); rd = (double)rf;
     ioerror = feof(f->fpr);
     if(!ioerror) Resultp(doreal,&rd); else Result(doreal,&rf); /*h#o(real:r)*/
  }
  else if(f->ifprocess && f->fpr){
     fread(&rf,sizeof(float),1,f->fpr); rd = (double)rf;
     ioerror = feof(f->fpr);
     if(!ioerror) Resultp(doreal,&rd); else Result(doreal,&rd); /*h#o(real:r)*/
  }
  else {
    printa("File not open for reading.\n");
    dostop(); return;
  }
}

/*h#f*/ void readfileR32s()
/*h# Read a floating point number from a file, and swap bytes.*/
{ FileioP f;
  char    s[KSTR],s1[KSTR],*sp,*sp1,c;
  int i,k,p,n;
  float   rf;
  double  rd;
  
  get(&f); pop(); /*h#i(fileio:f)*/

  rd=0;
  if(f->ifopenr){
     fread(&rf,sizeof(float),1,f->fpr);
     ioerror = feof(f->fpr);
     swab4(&rf);
     rd = (double)rf;
     if(!ioerror) Resultp(doreal,&rd); else Result(doreal,&rd); /*h#o(real:r)*/
  }
  else if(f->ifprocess && f->fpr){
     fread(&rf,sizeof(float),1,f->fpr);
     ioerror = feof(f->fpr);
     swab4(&rf);
     rd = (double)rf;
     if(!ioerror) Resultp(doreal,&rd); else Result(doreal,&rd); /*h#o(real:r)*/
  }
  else {
    printa("File not open for reading.\n");
    dostop(); return;
  }
}

/*h#f*/ void readfileR64()
/*h# Read a floating point double from a file.*/
{ FileioP f;
  char    s[KSTR],s1[KSTR],*sp,*sp1,c;
  int i,k,p,n;
  double  rd;
  
  get(&f); pop(); /*h#i(fileio:f)*/

  rd=0.0;
  if(f->ifopenr){
     fread(&rd,sizeof(double),1,f->fpr);
     ioerror = feof(f->fpr);
     if(!ioerror) Resultp(doreal,&rd); else Result(doreal,&rd); /*h#o(real:r)*/
  }
  else if(f->ifprocess && f->fpr){
     fread(&rd,sizeof(double),1,f->fpr);
     ioerror = feof(f->fpr);
     if(!ioerror) Resultp(doreal,&rd); else Result(doreal,&rd); /*h#o(real:r)*/
  }
  else {
    printa("File not open for reading.\n");
    dostop(); return;
  }
}

/*h#f*/ void readfileR64s()
/*h# Read a floating point double from a file, and swap bytes.*/
{ FileioP f;
  char    s[KSTR],s1[KSTR],*sp,*sp1,c;
  int i,k,p,n;
  double rd;
  
  get(&f); pop(); /*h#i(fileio:f)*/

  rd=0.0;
  if(f->ifopenr){
     fread(&rd,sizeof(double),1,f->fpr);
     ioerror = feof(f->fpr);
     swab8(&rd);
     if(!ioerror) Resultp(doreal,&rd); else Result(doreal,&rd); /*h#o(real:rk)*/
  }
  else if(f->ifprocess && f->fpr){
     fread(&rd,sizeof(double),1,f->fpr);
     ioerror = feof(f->fpr);
     swab8(&rd);
     if(!ioerror) Resultp(doreal,&rd); else Result(doreal,&rd); /*h#o(real:r)*/
  }
  else {
    printa("File not open for reading.\n");
    dostop(); return;
  }
}

char FGetc(FILE *fp)
{ static char c;
  c = fgetc(fp);
  if(feof(fp)){ ioerror=1; c=0; }else ioerror=0;
  return(c);
}

int Ifwhite(char c,char *del,int *ret)
{ int ifwhite;

  *ret   =0;
  ifwhite=0;
  if(c<32 )          ifwhite = 1;
  if(c>126)          ifwhite = 1;
  if(strchr(del,c))  ifwhite = 1;
  if(c==10)         *ret     = 1;
  if(c==13)         *ret     = 1;
  if(ioerror){      *ret     = 1;
                     ifwhite = 1; }
  return(ifwhite);
}

/*h#f*/ void getendoflines()
/*h# Get the number of end-of-lines preceding the last call to readwrd.*/
{ FileioP f;
  long    neol;

  get(&f); pop(); /*h#i(fileio:f)*/

  neol = f->EOL;

  Resultpi(doint,&neol);
}


/*h#f*/ void getendoffile()
/*h# Get the end of file status of a file object.*/
{ FileioP f;
  long    neof;

  get(&f); pop(); /*h#i(fileio:f)*/

  neof = f->EOFILE;

  Resultpi(doint,&neof);
}

/*h#f*/ void getnext()
/*h# Search for the next occurrence of a word and position the file after the word.
  h# If the word is not found, then leave the file at the current position.*/
{ FileioP fp;
  long    ifeof,iffound,nw;
  long    position,positioni,size,i;
  char    word[KSTR],cf,cw;
  char    *wp;

  get(&fp);  pop(); /*h#i(fileio:f*/
  get(word); pop(); /*h#i(string:word)*/
 
 if(fp->ifopenr){
     nw = strlen(word);
     cw = word[0];
     cf = 0;

     position = ftell(fp->fpr);  fseek(fp->fpr,0,2);
     size     = ftell(fp->fpr);  fseek(fp->fpr,position,0);

     iffound   = 0;
     positioni = position;
     while((!(ifeof=feof(fp->fpr)))&&(!iffound)){
        cf = fgetc(fp->fpr);
        if(positioni+nw<=size) iffound = cf==cw;
        positioni++;
        if(iffound && nw>1){
           wp = word;
           for(i=1; i<nw; i++){
              cf = fgetc(fp->fpr);
              iffound &= *(wp+i) == cf;
           }
           if(!iffound) fseek(fp->fpr,positioni,0);
        }
     }
     if(ifeof) iffound=0;
     if(!iffound) fseek(fp->fpr,position,0);
     Resulti(doboolean,&iffound); /*h#o(boolean:iffound)t/f: Was the word found?*/
  }
  else {
    printa("File not open for reading.\n");
    dostop(); return;
  }
}

/*h#f*/ void lookfile()
/*h#f Return the next character in the file, but remain at the current position.*/
{ FileioP f;
  char S[KSTR],c;
  long position;

  get(&f); pop(); /*h#i(fileio:f)*/

  if(f->ifopenr){
     position = ftell(f->fpr);
     S[0] = 0;
     if(!feof(f->fpr)) c = fgetc(f->fpr); else c = 0;
     S[0] = c;
     S[1] = 0;
     fseek(f->fpr,position,0);
     Resultp(dostr,S); /*h#o(string:S)*/

  }
  else{
     printa("File not open for reading.\n");
     dostop();
     return;
  }
}

/*h#f*/ void gotonextline()
/*h# Position the file at the start of the next line. If the file is
  h# already positioned on the last line, then it will be positioned
  h# the end of the file.*/
{ FileioP f;
  long    position;
  char    s[KSTR],*sp;
  char    s1[100000];

  get(&f); pop(); /*h#i(fileio:f)*/

  if(f->ifopenr){
     sp = fgets(s1,99999,f->fpr);
     position = ftell(f->fpr);
     Resulti(doint,&position); /*h#o(int:position)Current position in file*/
  }
  else {
    printa("File not open for reading.\n");
    dostop(); return;
  }
}

/*h#f*/ void gotostartline()
/*h# Position the file at the start of the current line. If the file is
  h# already positioned at the start, then it will remain at the current
  h# position in the file.*/
{ FileioP f;
  long    position;
  char    s[KSTR],*sp;
  char    cf;

  get(&f); pop(); /*h#i(fileio:f)*/

  if(f->ifopenr){
     position = ftell(f->fpr);
     cf       = fgetc(f->fpr); fseek(f->fpr,-1,1);
     while(!isprint(cf)){
        if(position>0){
           fseek(f->fpr,-1,1);
           cf=fgetc(f->fpr); fseek(f->fpr,-1,1);
           position = ftell(f->fpr);
        }
        else{ cf=32; position=0; }
     }
     while(isprint(cf)){
        if(position>0){
           fseek(f->fpr,-1,1);
           cf=fgetc(f->fpr); fseek(f->fpr,-1,1);
           position = ftell(f->fpr);
        }
        else{ cf=0; position=0; }
     }
     if(position>0) fseek(f->fpr,1,1);
     position = ftell(f->fpr);
     Resulti(doint,&position); /*h#o(int:position)Current position in file*/
  }
  else {
    printa("File not open for reading.\n");
    dostop(); return;
  }
}

/*h#f*/ void readfileWrd()
/*h# Read an ascii word from a file.*/
{ FileioP f;
  char    s[KSTR],delim[KSTR],*sp,c;
  char    s1[10000];
  int     i,ret,Ret;
  
  if (AssertStack(2,dostr,dofileio,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL)) StackError("fileio","readwrd");

  get(&f);    pop(); /*h#i(fileio:f)*/
  get(delim); pop(); /*h#i(string:delim)*/

  f->EOL    = 0;
  f->EOFILE = 0;
  s1[0]     = 0;
  i         = 0;
  Ret       = 0;
  if(f->ifopenr){
     c=FGetc(f->fpr); 
     while( !ioerror && Ifwhite(c,delim,&ret)){ Ret |= ret; c=FGetc(f->fpr); if(ret!=0) (f->EOL)++; }
     s1[i++]=c;
     c=FGetc(f->fpr); while(!Ifwhite(c,delim,&ret)){ s1[i++]=c; c=FGetc(f->fpr); }
     s1[i]=0;
     strncpy(s,s1,KSTR-1);
     if(ret) fseek(f->fpr,-1,1);
     if(ioerror) f->EOFILE = 1;
     if(!ioerror){ Resultps(dostr,s); }
     else        { Result(  dostr,s); } /*h#o(str:s)*/
     lastc = c;
  }
  else if(f->ifprocess && f->fpr){
  }
  else {
    printa("File not open for reading.\n");
    dostop(); return;
  }
}

/*h#f*/ void nbytesfile()
/*h# Count the number of bytes remaining in a file from the current*/
/*h# position.  The file needs to be opened for reading first. The file*/
/*h# remains open, and position in the file remains at the current position*/
/*h# after this command.*/

{ FileioP f;
  char    s[KSTR],s1[KSTR],*sp,*sp1,c;
  int     i,k,p,n;
  long    nbytes,position;
  
  get(&f); pop(); /*h#i(fileio:f)*/

  if(f->ifopenr){
        position = ftell(f->fpr);
        fseek(f->fpr,0,2);
        nbytes = ftell(f->fpr)-position;
        fseek(f->fpr,position,0);
        Resultp(doint,&nbytes); /*h#o(int:nbytes)*/
  }
  else {
    printa("File not open for reading.\n");
    dostop(); return;
  }
}

/*h#f*/ void nlinesfile()
/*h# Count the number of lines in a file. The file needs to be*/
/*h# opened for reading first. The position in the file is*/
/*h# set back to the start of the file and it remains open*/
/*h# after this command.*/
{ FileioP f;
  char    s[10000],*sp,*sp1,c;
  int     i,k,p,n;
  long    nlines;
  
  get(&f); pop(); /*h#i(fileio:f)*/

  if(f->ifopenr){
        nlines = 0;
        sp = fgets(s,10000,f->fpr);
        while(sp != NULL){
           nlines++;
           sp = fgets(s,10000,f->fpr);
        }
        fseek(f->fpr,0,0);
        Resultp(doint,&nlines); /*h#o(int:n)*/
  }
  else {
    printa("File not open for reading.\n");
    dostop(); return;
  }
}

void processNop(int sig)
{}

/*h#f*/ void concat()
/*h# Concatenate two files.*/
{ SignalP S;
  char *buffer;
  char s[KSTR],S1[KSTR],S2[KSTR],S12[KSTR];
  FILE *f1,*f2,*f12;
  long    i,b1a,b1b,b2a,b2b,n1,n2,npts;

  if (AssertStack(8,dosignal,doint,doint,doint,doint,dostr,dostr,dostr,NL,NL,NL,NL,NL,NL,NL,NL,NL)) StackError("string","concat");

  get(S12);  pop(); /*h#i(string:S12)Open file for writing.*/
  get(S2);   pop(); /*h#i(string:S2)Open file for reading.*/
  get(S1);   pop(); /*h#i(string:S1)Open file for reading.*/
  get(&b2b); pop(); /*h#i(int:b2b)Byte location of end of the second file.   (0 = end of file)  */
  get(&b2a); pop(); /*h#i(int:b2b)Byte location of start of the second file. (0 = start of file)*/
  get(&b1b); pop(); /*h#i(int:b2b)Byte location of end of the first file.    (0 = end of file)  */
  get(&b1a); pop(); /*h#i(int:b2b)Byte location of start of the first file.  (0 = start of file)*/
  get(&S);   pop(); /*h#i(signal:buffer)Signal to provide enough workspace for reading either file.*/

  if(!(f1=fopen(S1,"rb"))){
     sprintf(s,"appendfile:  Unable to open first file for reading. Stopping.\n");
     printa(s);
     dostop();
     return;
  }

  if(!(f2=fopen(S2,"rb"))){
     sprintf(s,"appendfile:  Unable to open second file for reading. Stopping.\n");
     printa(s);
     dostop();
     return;
  }

  if(!(f12=fopen(S12,"wb"))){
     sprintf(s,"appendfile:  Unable to open output file for writing. Stopping.\n");
     printa(s);
     dostop();
     return;
  }

  buffer = (char*)(S->data);

  if(b1a<=0){ fseek(f1,0,0); b1a=ftell(f1);        }
  if(b2a<=0){ fseek(f2,0,0); b2a=ftell(f2);        }
  if(b1b<=0){ fseek(f1,0,2); b1b=ftell(f1); b1b--; }
  if(b2b<=0){ fseek(f2,0,2); b2b=ftell(f2); b2b--; }

  fseek(f1,b1a,0);
  fseek(f2,b2a,0);

  n1   = b1b-b1a+1;
  n2   = b2b-b2a+1;
  npts = n1+n2;

  fread(buffer,1,n1,f1); fwrite(buffer,1,n1,f12);
  fread(buffer,1,n2,f2); fwrite(buffer,1,n2,f12);
  
  fclose(f12);
  fclose(f2);
  fclose(f1);

  Result(doint,&npts); /*h#o(int:npts) Total number of bytes written*/

}
/*h#f*/ void demultiplex()
/*h# Starting from the current position in a file, demultiplex the file*/
/*h# into multiple component files. The component files can receive multiple*/
/*h# words, and the bytes in each word can optionally be swapped.*/
/*h# ------------------------------------------*/
/*h# Example: file :fp*/
/*h#          "binaryfilename" fp,openr*/
/*h#          "chan" 52 1 4 true fp demultiplex*/
/*h#          fp,close*/
{ FileioP       f;
  FILE          *fpo[500];
  char          BaseName[KSTR],Mode[KSTR],Format[KSTR],S[KSTR];
  Long          nchannels,nwords,size_word,ifswab,samplesize,nsamples,channelsize;
  Long          i,j,k,l,Nsize;
  Long          position,nbytes;
  Long          npts;
  unsigned char *Cp;

  if (AssertStack(7,dostr,doint,doint,doint,doboolean,dostr,dofileio,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL)) StackError("fileio","demultiplex");

  get(&f);         pop(); /*h#i(fileio:f)File object*/
  get(Mode);       pop(); /*h#i(string:Mode)"a" to append to channel files, otherwise new*/
  get(&ifswab);    pop(); /*h#i(boolean:swab?)If true, swap bytes in each word.*/
  get(&size_word); pop(); /*h#i(int:size_word)Number of bytes in each word*/
  get(&nwords);    pop(); /*h#i(int:nwords)Number of words to send to each channel output (typ 1)*/
  get(&nchannels); pop(); /*h#i(int:nchannels)Number of channels to demultiplex into*/
  get(BaseName);   pop(); /*h#i(string:BaseName)Start of each output channel name*/

  if(!(f->ifopenr)){
     printa("File not open for reading.\n");
     dostop();
     return;
  }

                     Nsize = 1;
  if(nchannels>10  ) Nsize = 2;
  if(nchannels>100 ) Nsize = 3;


  sprintf(Format,"%ss%s0%ldld","%","%",Nsize);

  if((Mode[0]=='a')||(Mode[0]=='A')){
        for(i=0; i<nchannels; i++){
           sprintf(S,Format,BaseName,i+1);
           fpo[i] = fopen(S,"ab");
        }
  }
  else{ for(i=0; i<nchannels; i++){

           sprintf(S,Format,BaseName,i+1);
           fpo[i] = fopen(S,"wb");
        }
  }

  position = ftell(f->fpr);
  fseek(f->fpr,0,2);
  nbytes = ftell(f->fpr)-position;
  fseek(f->fpr,position,0);

  channelsize = nwords * size_word;
  samplesize  = nchannels * channelsize;
  nsamples    = nbytes / samplesize;

  Cp = (char*)malloc(samplesize);

  npts = 0;
  position = ftell(f->fpr);
  if(ifswab){
     for(i=0; i<nsamples; i++){
        fread(Cp,samplesize,1,f->fpr);
        npts += nwords;
        for(j=0; j<nchannels; j++){
           for(k=0; k<nwords; k++){
              for(l=size_word-1; l>=0; l--){
                 fputc(Cp[(j*channelsize)+(k*size_word)+l],fpo[j]);
              }
           }
        }
     }
  }
  else{
     for(i=0; i<nsamples; i++){
        fread(Cp,samplesize,1,f->fpr);
        npts += nwords;
        for(j=0; j<nchannels; j++){
           for(k=0; k<nwords; k++){
              for(l=0; l<size_word; l++){
                 fputc(Cp[(j*channelsize)+(k*size_word)+l],fpo[j]);
              }
           }
        }
     }
  }

  free(Cp);
  for(i=nchannels-1; i>=0; i--){
     fclose(fpo[i]);
  }

  Result(doint,&npts); /*h#o(int:npts) Total number of time points in each channel*/

}
