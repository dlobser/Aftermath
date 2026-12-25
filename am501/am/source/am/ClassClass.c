/***************************************
 Copyright 2015, by Greg Lobser as an
 unpublished work. All rights reserved.
 ***************************************/

#include <stdio.h>
#include <stdlib.h>
// #include <malloc.h>
#include <math.h>
#include "global.h"
#include "ClassClassP.h"
#include "ClassRoot.h"

DictP    dictclass;
MessageP doclass;

void ClassClassInit()
{ doclass    = (pmsg)malloc(sizeof(*doclass));

  doclass->get    = getclass;
  doclass->put    = putclass;
  doclass->prn    = prnclass;
  doclass->id     = idclass;
  doclass->exc    = excclass;
  doclass->ctx    = ctxclass;
  doclass->cmp    = cmpclass;

  dictclass = dcobj1(NULL,NULL,NULL);

  dcinstall("object?",doexec,isobjobj,dictclass);
}

/********** Class Methods **********/

void getclass(d)
DictP *d;
{ *d = (struct dict *)(spd(sp));
}

void putclass(d)
DictP *d;
{ sp++;
  *(stk+sp) = (spointer)(*d); 
}

CharP prnclass()
{ static char s[20];
  sprintf(s,"<<class>>");
  return(s);
}

CharP idclass()
{ return("class"); }

void excclass(c,d)
MessageP  c;
ppointer *d;
{ 
  if (!AssertItem(0,1,doclass,NL,NL,NL,NL)) pop();
  push(c,d); 
  reading=0;
}

DictP ctxclass(del,test1)
Long  del;
LongP test1;
{ DictP d;
  *test1 = 0;
  getclass(&d);
  if (del) pop();
  return(d);
}

Long  cmpclass()
{return(0); }

/********** Local Functions **********/
/********** Installed Functions **********/

/*h#f*/ void isobjobj()
/*h# Is the top item on the stack an object of a class?*/
{ Long t;

  t=1;
  pop();
  push(doboolean,&t);  /*h#o(boolean:result)*/
}

