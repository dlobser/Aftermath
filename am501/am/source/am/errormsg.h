/***************************************
 Copyright 2015, by Greg Lobser as an
 unpublished work. All rights reserved.
 ***************************************/

#ifndef ErrorMsg
#define ErrorMsg

extern void STACKError();
extern int  document();

#define StackError(c,w) \
{ STACKError(c,w);        \
  return; }

#define StackErrorx(c,w) \
{ STACKError(c,w);        \
  return(NULL); }

#define StackErrori(c,w) \
{ STACKError(c,w);        \
  return(0); }

#endif
