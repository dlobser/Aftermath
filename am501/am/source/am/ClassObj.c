/***************************************
 Copyright 2015, by Greg Lobser as an
 unpublished work. All rights reserved.
 ***************************************/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
// #include <malloc.h>
#include "ClassObjP.h"
#include "ClassRoot.h"
#include "global.h"

DictP    dictobj;
MessageP doobj;

void ClassObjInit()
{ doobj    = (MessageP)malloc(sizeof(*doobj));

  doobj->get    = getobj;
  doobj->put    = putobj;
  doobj->prn    = prnobj;
  doobj->id     = idobj;
  doobj->exc    = excobj;
  doobj->ctx    = ctxobj;
  doobj->cmp    = cmpobj;

  dictobj = dcobj1(NULL,NULL,NULL);

}

/********** Class Methods **********/

void getobj(d)
DictP *d;
{ *d = (DictP)(*spd(sp)); 
}

void putobj(d)
DictP *d;
{
  sp++;
  *(stk+sp) = (spointer)(*d); 
  *d = NULL;
}

CharP prnobj()
{ static char s[KSTR];
  CharP       n;
  DictP       t,di,d;
  Long        st;
  MessageP    cc;
  ppointer    dd;

  strcpy(s,"not found");
  t = NULL;
  if ((n=lookup("printing",names))!=NULL){
     getobj(&d);
     st = sp;
     sp = spsave;
     push(doobj,d);
     if (((di)=find(n,&t))!=NULL){
        push(doobj,d);
        (((di)->family)->exc)(di->family,di->data,t);
        get(s); pop(); pop();
     }
     sp = st; 
  }
  else sprintf(s,"<<object>>");
/*
  st = sp;
  if ((n=lookup("printing",names))!=NULL){
     t = NULL;
     if (((di)=find(n,&t))!=NULL){
        strcpy(s,di->data);
     }
  }
  else sprintf(s,"<<object>>");
*/

  return(s);
}

CharP idobj()
{ return("obj"); }

void excobj(c,D)
MessageP  c;
DictP    *D;
{ CharP n;
  DictP t,di;
  DictP d;
  int   rst;
 
  rst = rstoring;

  d = *D;
  t = NULL;
  if (storing&&(reading==0)){
     wasrstoring = rst;
     wasstoring  = 1;
     storing=0;
     if (!AssertStack(1,doname,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL)){
        push(c,d);
        swap();
        get(&n);
        if (!strcmp(n,"")) pop(); else funcexec();
     }
     else if ((n=lookup("writing",names))!=NULL){
        push(c,d);
        if ((di=find(n,&t))!=NULL){
           (((di)->family)->exc)((di)->family,di->data,t);
        }
     }
     if(rst){
        push(c,d);
        if ((n=lookup("reading",names))!=NULL){
           if (((di)=find(n,&t))!=NULL){
              (((di)->family)->exc)(di->family,di->data,t);
           }
        }
     }
     wasstoring  = 0;
     wasrstoring = 0;
  }
  else {
     if (!AssertStack(1,doname,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL)){
        push(c,d);
        swap();
        get(&n);
        if (!strcmp(n,"")) pop(); else funcexec();
     }
     else {
        push(c,d);
//      if (reading==0){
           if ((n=lookup("reading",names))!=NULL){
              if (((di)=find(n,&t))!=NULL){
                 (((di)->family)->exc)(di->family,di->data,t);
              }
           }
//      }
     }
  }
  if(!reading){ storing=0; rstoring=0; }
  reading  = 0;
}

DictP ctxobj(del,test1)
Long del;
LongP test1;
{ DictP d;
  *test1 = 1;
  getobj(&d);
  if (del) pop();
  return(d);
}

Long  cmpobj()
{ }


/********** Local Functions **********/
/********** Installed Functions **********/


