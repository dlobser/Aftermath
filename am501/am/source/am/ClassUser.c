/***************************************
 Copyright 2015, by Greg Lobser as an
 unpublished work. All rights reserved.
 ***************************************/

#include <stdio.h>
#include <stdlib.h>
// #include <malloc.h>
#include <math.h>
#include <sys/param.h>
#include <sys/types.h>
#include <time.h> 
#include <ctype.h>
#include <string.h>
#include "errormsg.h"
#include "error.h"
#include "global.h"
#include "amtypes.h"
#include "ClassRoot.h"

#include "ClassUserP.h"
#include "ClassUser.h"

#define MAXFENCE 100

struct dict    *dictuser;
struct message *douser;

void ClassUserInit()
{ douser = (pmsg)malloc(sizeof(*douser));

  douser->get    = getuser;
  douser->put    = putuser;
  douser->prn    = prnuser;
  douser->id     = iduser;
  douser->exc    = excuser;
  douser->ctx    = ctxuser;
  douser->cmp    = cmpuser;

  dictuser = dcobj1(dictexec,NULL,NULL);

}

/********** Class Methods **********/

void getuser(d)
void (*d)();
{ (*d)(); }

void putuser(d)
union { void (*ff)();
        ppointer pp; } d;
{ sp++;
  *(stk+sp)=(*d.pp); 
}

char *prnuser()
{ static char s[40]; 
  sprintf(s,"user"); 
  return(s);
}

char *iduser()
{ return("user"); }

void excuser(c,d,thisobj)
void (*d)();
struct dict *thisobj;
{ (*d)(thisobj); }

struct dict *ctxuser()
{ return(dictuser);  }

Long  cmpuser()
{ Long t1,t2;
  Long *i1,*i2;
  t1 = (spd(sp)==spd(spi(1,sp)));
  i1 = (Long *)(spc(sp));
  i2 = (Long *)(spc(spi(1,sp)));
  t2 = (*i1 == *i2);
  pop(); pop();
  if (t1&&t2) return(0); else return(1);
}

/********** Local Functions **********/


