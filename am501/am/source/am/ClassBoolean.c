
#include <stdio.h>
#include <stdlib.h>
// #include <malloc.h>
#include <memory.h>
#include <math.h>
#include "global.h"
#include "errormsg.h"
#include "ClassBooleanP.h"
#include "ClassRoot.h"

DictP    dictboolean;
MessageP doboolean;

void ClassBooleanInit()
{ doboolean    = (pmsg)malloc(sizeof(*doboolean));

  doboolean->get    = getboolean;
  doboolean->put    = putboolean;
  doboolean->prn    = prnboolean;
  doboolean->id     = idboolean;
  doboolean->exc    = excboolean;
  doboolean->ctx    = ctxboolean;
  doboolean->cmp    = cmpboolean;

  dictboolean = dcobj1(NULL,NULL,NULL);

  dcinstall("and"         ,doexec,doand        ,dictboolean);
  dcinstall("not"         ,doexec,donot        ,dictboolean);
  dcinstall("or"          ,doexec,door         ,dictboolean);
  dcinstall("xor"         ,doexec,doxor        ,dictboolean);
}

/********** Class Methods **********/

void getboolean(d)
LongP d;
{ memcpy(d,spd(sp),sizeof(*d)); }

void putboolean(d)
LongP *d;
{ sp++;
  memcpy((stk+sp),*d,sizeof(**d)); 
  *d = NULL; 
}

CharP prnboolean()
{ Long t;
  getboolean(&t);
  if (t==0) return("false"); else return("true");
}

CharP idboolean()
{ return("boolean"); }

void excboolean(c,d)
MessageP c;
ppointer *d;
{ Long *i1,*i2;
  if (storing){
     i1 = (Long *)(*(stk+sp-1));
     i2 = (Long *) c;
     if (i1==i2){
        memcpy(d,spd(sp),sizeof(*d));
        pop();
     }
     else wrongtype("boolean")
     if(rstoring) push(c,d);
  }
  else push(c,d);
  clearStoring();
}

DictP ctxboolean()
{ return(dictboolean); }

Long  cmpboolean()
{ Long x,y;

  get(&y); pop();
  get(&x); pop();

  if (x==y) return(0);
  else if(x<y) return(-1);
  else return(1);
}

/********** Local Functions **********/
/********** Installed Functions **********/

/*h#f*/void doand()
/*h# Logical "and" of two boolean values
  h#
  h# Examples: false false and (returns false)
  h#           false true  and (returns false)
  h#           true  false and (returns false)
  h#           true  true  and (returns true )*/
{ Long t,x,y;

  if (AssertStack(2,doboolean,doboolean,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL)) StackError("boolean","and");

  get(&y); pop(); /*h#i(boolean:y)*/
  get(&x); pop(); /*h#i(boolean:x)*/

  t = x&&y;
  Resultpi(doboolean,&t); /*h#o(boolean:t)result*/
}

/*h#f*/ void door()
/*h# Logical "or" of two boolean values
  h#
  h# Examples: false false or (returns false)
  h#           false true  or (returns true )
  h#           true  false or (returns true )
  h#           true  true  or (returns true )*/
{ Long t,x,y;

  chk(1,doboolean,"or",1,"Missing boolean");

  if (AssertStack(2,doboolean,doboolean,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL)) StackError("boolean","and");

  get(&y); pop(); /*h#i(boolean:y)*/
  get(&x); pop(); /*h#i(boolean:x)*/
  t = x||y;
  Resultpi(doboolean,&t); /*h#o(boolean:t)result*/
}

/*h#f*/ void doxor()
/*h# Logical "exclusive or" of two boolean values
  h#
  h# Examples: false false xor (returns false)
  h#           false true  xor (returns true )
  h#           true  false xor (returns true )
  h#           true  true  xor (returns false)*/
{ Long t,x,y;

  if (AssertStack(2,doboolean,doboolean,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL)) StackError("boolean","xor");

  get(&y); pop();      /*h#i(boolean:y)*/
  get(&x); pop();      /*h#i(boolean:x)*/

  t = (x!=y);
  Resultpi(doboolean,&t);  /*h#o(boolean:t)result*/
}

/*h#f*/ void donot()
/*h# Logical complement of a boolean value.
  h#
  h# Examples:  true  not (returns false)
  h#            false not (returns true)*/
{ Long t,x;

  get(&x); pop();         /*h#i(boolean:x)*/

  t = !x;
  Resultpi(doboolean,&t); /*h#o(boolean:t)*/
}


