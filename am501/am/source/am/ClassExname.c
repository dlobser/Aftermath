/***************************************
 Copyright 2015, by Greg Lobser as an
 unpublished work. All rights reserved.
 ***************************************/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
// #include <malloc.h>
#include "ClassExnameP.h"
#include "ClassName.h"
#include "ClassRoot.h"

DictP    dictexname;
MessageP doexname;

void ClassExnameInit()
{ doexname    = (MessageP)malloc(sizeof(*doexname));

  doexname->get    = getexname;
  doexname->put    = putexname;
  doexname->prn    = prnexname;
  doexname->id     = idexname;
  doexname->exc    = excexname;
  doexname->ctx    = ctxexname;
  doexname->cmp    = cmpexname;

  dictexname = dcobj1(NULL,NULL,NULL);

}

/********** Class Methods **********/

void getexname(d)
CharP *d;
{ *d = (CharP)spd(sp); }

void putexname()
{ }

CharP prnexname()
{ static char s[40];
  sprintf(s,"%s",(char*)spd(sp));
  return(s);
}

CharP idexname()
{ return("exname"); }

void excexname(c,d)
MessageP  c;
ppointer *d;
{ push(c,d); }

DictP ctxexname()
{ return(dictname); }

Long  cmpexname()
{ CharP s0,s1;
  int   result;
  s0 = (CharP) spd(sp);
  s1 = (CharP) spd(spi(1,sp));
  pop(); pop();
  result = (int)strcmp(s1,s0);
  return(result);
}

/********** Local Functions **********/
/********** Installed Functions **********/


