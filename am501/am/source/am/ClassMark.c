/***************************************
 Copyright 2015, by Greg Lobser as an
 unpublished work. All rights reserved.
 ***************************************/

#include <stdio.h>
#include <stdlib.h>
// #include <malloc.h>
#include "ClassMarkP.h"
#include "ClassRoot.h"

DictP    dictmark;
MessageP domark;

void ClassMarkInit()
{ domark = (MessageP)malloc(sizeof(*domark));

  domark->get    = getmark;
  domark->put    = putmark;
  domark->prn    = prnmark;
  domark->id     = idmark;
  domark->exc    = excmark;
  domark->ctx    = ctxmark;
  domark->cmp    = cmpmark;

  dictmark = dcobj1(NULL,NULL,NULL);

}

/********** Class Methods **********/

void getmark()
{ }

void putmark()
{ }

CharP prnmark()
{ return("<<<>>>"); }

CharP idmark()
{ return("mark"); }

void excmark()
{ }

DictP ctxmark()
{ return(dictexec); }

Long  cmpmark()
{ LongP i1,i2;
  i1 = (LongP)(spc(sp));
  i2 = (LongP)(spc(spi(1,sp)));
  pop(); pop();
  return(i2-i1);
}

/********** Local Functions **********/
/********** Installed Functions **********/


