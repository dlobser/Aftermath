/***************************************
 Copyright 2015, by Greg Lobser as an
 unpublished work. All rights reserved.
 ***************************************/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
// #include <malloc.h>
#include "global.h"
#include "ClassRoot.h"
#include "ClassNameP.h"
#include "ClassSignal.h"
#include "errormsg.h"
#include "lex.h"

DictP    dictname;
MessageP doname;

DictP dcdc;

void ClassNameInit()
{ doname = (MessageP)malloc(sizeof(*doname));

  doname->get    = getname;
  doname->put    = putname;
  doname->prn    = prnname;
  doname->id     = idname;
  doname->exc    = excname;
  doname->ctx    = ctxname;
  doname->cmp    = cmpname;

  dictname = dcobj1(NULL,NULL,NULL);

  dcinstall("defined?"    ,doexec,defined      ,dictname); /*==HELP*/
  dcinstall("Doarrowright",doexec,Doarrowright ,dictname); /*==HELP*/
  dcinstall("doarrowright",doexec,doarrowright ,dictname); /*==HELP*/
  dcinstall("doarrowleft" ,doexec,doarrowleft  ,dictname); /*==HELP*/
  dcinstall("doarrowup"   ,doexec,doarrowup    ,dictname); /*==HELP*/
  dcinstall("docolon"     ,doexec,docolon      ,dictname); /*==HELP*/
  dcinstall("dohash"      ,doexec,dohash       ,dictname); /*==HELP*/
  dcinstall("explain"     ,doexec,doquestion   ,dictname); /*==HELP*/

}

/********** Class Methods **********/

void getname(d)
CharP *d;
{ *d = (CharP)spd(sp); }

void putname()
{ }

CharP prnname()
{ static char s[40];
  sprintf(s,"[%s]",(char*)spd(sp)); 
  return(s);
}

CharP idname()
{ return("name"); }

void excname(c,d)
MessageP c;
ppointer *d;
{ push(c,d); }

DictP ctxname()
{ return(dictname); }

Long  cmpname()
{ CharP s0,s1;
  s0 = (CharP) spd(sp);
  s1 = (CharP) spd(spi(1,sp));
  pop(); pop();
  return(strcmp(s1,s0));
}

/********** Local Functions **********/
/********** Installed Functions **********/


/*h#f*/ void defined()
/*h# This command is waiting for further documentation.*/
{ struct message *c;
  ppointer d;
  DictP dd,thisobj;
  Long  r,s,test;
  int   found;

  thisobj = NULL;
  c = (struct message *)(*spc(sp));  /*h#i(name,n)*/
  d = spd(sp);
  pop();

  found = 0;
  r     = 2;
  s     = cxsp;
  while (s>=0){
     if ((dd=find(d,&thisobj))!=NULL){
        found=1;
        s=0;
        r=0;
     }
     s--;
     thisobj = *(cxstk+s);
  }

  if(found) test=1; else test=0;
  Resultpi(doboolean,&test); /*h#o(boolean:test)*/

}

/*h#f*/ void Doarrowright()
/*h# This command is waiting for further documentation.*/
{ DictP     d,thisobj;
  CharP    *n;
  MessageP  t;
  Long      s,tst;

  t = doobj;

  get(&n); pop(); /*h#i(name:n)*/
                  /*h#i(any:a)*/
  thisobj = NULL;
  s = cxsp;
  while (s>=0){
     if ((d=find(n,&thisobj))!=NULL){
        if ((d->family) == t){
           if (*(stk+sp-2)==0) dcdc = (DictP)*(stk+sp-3);
           else dcdc = (struct dict *)*(stk+sp-2);
           dcdc->left = dcdc;
           d->data = (ppointer *)&(dcdc->left); 
        }
        else d->data = (ppointer *)(spd(sp));
        pop();
        s=0;
     }
     s--;
     thisobj = *(cxstk+s);
  }
}

/*h#f*/ void doarrowright()
/*h# This command is waiting for further documentation.*/
{ DictP     d,dcdc,thisobj;
  LongP     i1,i2;
  CharP    *n;
  Long      s,tst;
  DictP     i3;

  get(&n); pop(); /*h#i(name:n)*/
                  /*h#i(any:a)*/
  thisobj = NULL;
  s = cxsp;
  while (s>=0){
     if ((d=find(n,&thisobj))!=NULL){
        i1 = (Long *)(d->family);
        i2 = (Long *)(*(stk+sp-1));
        if (i1==i2){
           if ((d->family) == doobj){
              if ((*(stk+sp-2))==0){
                 dcdc       = (DictP)(*(stk+sp-3));
                 dcdc->left = dcdc;
                 d->data    = (ppointer*)(&(dcdc->left));
              }else{
                 d->data = (ppointer*)(*(stk+sp-2));
              }
              d->family = doobj;
           }
           else d->data = (ppointer *)(spd(sp));
           pop();
        }
        s=0;
     }
     s--;
     thisobj = *(cxstk+s);
  }
}    

/*h#f*/ void doarrowleft()
/*h# This command is waiting for documentation.*/
{ DictP     d,thisobj;
  MessageP  t;
  LongP     i1,i2;
  CharP    *n;
  Long      s,tst;

  t = doobj;

  get(&n); pop(); /*h#i(name:n)*/
                  /*h#o(any:a)Current contents of "n"*/
  thisobj = NULL;
  s = cxsp;

  while (s>=0){
     if ((d=find(n,&thisobj))!=NULL){
        sp++; *(stk+sp) = (spointer)(d->data);
        sp++; *(stk+sp) = (spointer)(d->family);
        sp++; *(stk+sp) = (spointer)(3);
        s=0;
     }
     s--;
     thisobj = *(cxstk+s);
  }
}

/*h#f*/ void doarrowup()
/*h# This command is waiting for further documentation.*/
{ DictP     d,thisobj;
  MessageP  t;
  LongP     i1,i2;
  CharP    *n;
  Long      s,tst;

  t = doobj;

  get(&n); pop(); /*h#i(name:n)*/
  thisobj = NULL;
  s = cxsp;
  while (s>=0){
     if ((d=find(n,&thisobj))!=NULL){
        ((d->family)->exc)(d->family,d->data,thisobj);
        s=0;
     }
     s--;
     if (s>=0){
        thisobj = (struct dict *)(*(cxstk+s))->name;
     }
  }
}

/*h#f*/ void dohash()
/*h# This command is waiting for documentation.*/
{ int vsave;
  vsave = visibility;
  swap();
  visibility=0;
  DEFINE();
  visibility=vsave;
}

/*h#f*/ void doquestion()
/*h# This command is waiting for further documentation.*/
{ CharP np;
  char n[KSTR],w1[KSTR],st[KSTR];

  get(&np); pop();          /*h#i(name:n)*/
  lexExecString("classname");
  get(w1); pop();
  strcpy(n,(char*)np);

  if(document(w1,n)){
     sprintf(st,"Documentation not available for \"<%s> %s\"",w1,n);
     printm(st); printm(".b");
  }
}

/*
void dosemicolon()
{ DictP     d,thisobj;
  MessageP  t;
  SignalP   S;
  LongP     i1,i2;
  CharP    *n;
  Long      s,tst;

  t = doobj;

  d = NULL;

  get(&n); pop();
  thisobj = NULL;
  s = cxsp;
  while (s>=0){
     if ((d=find(n,&thisobj))!=NULL){
        if (d!=NULL){ 
           if (d->family == dosignal){
              S = (SignalP)d->data;
              free(S->data);
           }
           free(d->data); 
           d->family = doexec;
           d->data   = (ppointer *)dostop;
        }
        s=0;
        break;
     }
     s--;
     thisobj = *(cxstk+s);
  }
  if (d==NULL){
     printm("Failed attempt to destroy %s --- Word not found.",n);
     dostop();
  }
}
*/

