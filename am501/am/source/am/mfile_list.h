/***************************************
 Copyright 2015, by Greg Lobser as an
 unpublished work. All rights reserved.
 ***************************************/

#ifndef MFILE_LIST
#define MFILE_LIST

#define LISTREAL     1
#define LISTCOMPLEX  2
#define LISTINT      3
#define LISTSTR      4
#define LISTNAME     5
#define LISTBOOLEAN  6
#define LISTOPEN     7
#define LISTCLOSE    8
#define LISTEND      9

extern char mListnext    (ListP *LL,FILE *fp);
extern char mListSizenext(ListP *LL,LongP Size);
extern Long mlistsize    (ListP L,LongP nrows);
extern void mListwrite   ();
extern void mListread    ();
extern char mWriteNext   (ListP *LL);
extern void m_mreadPos   ();

#endif

