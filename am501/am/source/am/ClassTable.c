/***************************************
 Copyright 2015, by Greg Lobser as an
 unpublished work. All rights reserved.
 ***************************************/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "errormsg.h"
#include "ClassRoot.h"
#include "ClassTableP.h"
#include "ClassMatrix.h"

DictP    dicttable;
MessageP dotable;

void ClassTableInit()
{ dotable    = (MessageP)malloc(sizeof(*dotable));

  dotable->get    = gettable;
  dotable->put    = puttable;
  dotable->prn    = prntable;
  dotable->id     = idtable;
  dotable->exc    = exctable;
  dotable->ctx    = ctxtable;
  dotable->cmp    = cmptable;

  dicttable = dcobj1(NULL,NULL,NULL);

//dcin stall("*"           ,doexec,mtrxlistmul  ,dicttable);
}

/********** Class Methods **********/

void gettable(d)
ppointer *d;
{ *d = (ppointer)(spd(sp)); }

void puttable()
{ }

CharP prntable()
{ static char card[KSTR];
  TableP     L;
  Long      sps;
  MessageP  c;
  ppointer *d;

  get(&L);

  strcpy(card,"[ ");
  while((strlen(card)<60)&&(L!=NULL)){
     if (L->c!=NULL){
        if(L->c == dotable)      strcat(card,"[_] ");
        else if(L->c == doxary) strcat(card,"{_} ");
        else{
           sps  = sp;
           sp   = 19000;       /* 1000 from the end of the stack*/
           push(L->c,L->d);
           strcat(card,prn());
           strcat(card," ");
           sp     = sps;
        }
        L = L->n;
     }
     else L = NULL;
  }
  if(strlen(card)>60){ card[60] = '\0'; strcat(card," ... "); }
  strcat(card,"]");
  return(card);
}

CharP idtable()
{ return("list"); }

void exctable(c,d)
MessageP  c;
ppointer *d;
{ MessageP  cc;
  ppointer *dd;
  TableP    L,Lnew;

  if (storing){
     L = (struct list *)d;
     MakeObject(&cc,&dd,0);
     if (L->c!=NULL){
        while(L->n!=NULL) { L=L->n; };
        Lnew = (struct list *)(malloc(sizeof(*L)));
        L = L->n  = Lnew;
     }
     L->c = cc;
     L->d = dd;
     L->n = NULL;
     pop();
     if(rstoring) push(c,d);
  }
  else push(c,d);
  storing  = 0;
  rstoring = 0;
}

DictP ctxtable()
{ return(dicttable); }

Long  cmptable()
{ 
  LongP i1,i2;
  Long t1,t2;
  t1 = ( spd(sp) ==  spd(spi(1,sp)));
  i1 = (Long *)(spc(sp));
  i2 = (Long *)(spc(spi(1,sp)));
  t2 = (*i1 == *i2);
  pop(); pop();
  if (t1&&t2) return(0); else return(1);
}

/********** Local Functions **********/
/********** Installed Functions **********/

