/***************************************
 Copyright 2015, by Greg Lobser as an
 unpublished work. All rights reserved.
 ***************************************/

#ifndef GAH
#define GAH

#include <stdio.h>
#include <math.h>

#define KF         10  /* max # files                  */
#define KS        257  /* max string size              */
#define KN         20  /* max word size                */
#define KG       1024  /* max genome size              */
#define KNG      1000  /* max # genes in a genome      */
#define KNF        20  /* max # floating point parameters in a genome */
#define NG        100  /* # genomes                    */
#define NA         26  /* max alphabet size in genomes */
#define NSTACK   1000  /* max size of the stack        */
#define DOTCHAR  '&'   /* a word starting with this character will have periods */
#define NTMATRICES  10 /* # temporary matrices for pushing matrices onto the stack. */
#define NTIMAGES     4 /* # temporary images for pushing images onto the stack. */
#define NBUFFER     1000

#define SWAP(a,b) tempr=(a); (a)=(b); (b)=tempr

#define BIG 1.e20;
#define pi        3.141592653589793
#define pi2       6.28318530717959

#define CHAR_DEFINE     ':'
#define CHAR_STORE      '>'
#define CHAR_STOREINDEX '#'
#define CHAR_THIS       '.'

#define STR_DEFINE      ":"
#define STR_STORE       ">"
#define STR_STOREINDEX  "#"
#define STR_THIS        "."

#define exp2(n)   (1<<n)
#define sq(a)     ((a)*(a))

extern int     Argc;
extern char  **Argv;

extern char *mbuffer[NBUFFER];
extern int   ibuffer;

extern int   ifdebug;
extern int   ndebug;
extern long  nran;
extern FILE *fin;
extern double epsilon;

extern char DBS[];
extern char SP [];
extern char SP1[];
extern char SP2[];

extern void processEndLine();
extern void Debug(char *s,int n);
extern void loadFile(char *fname);

extern int (*pstack)();

extern int (*Printm)();

extern int  printm(char *S);

extern int  tPrintm();
extern int  mPrintm();

// #include "code.h"
// #include "colony.h"
// #include "dict.h"
// #include "dictionary.h"
// #include "doc.h"
// #include "dtree.h"
// #include "epsprolog.h"
// #include "fileio.h"
// #include "genome.h"
// #include "lex.h"
// #include "llist.h"
// #include "image.h"
// #include "logical.h"
// #include "matrix.h"
// #include "numerical.h"
// #include "random.h"
// #include "range.h"
// #include "recipes.h"
// #include "sspline.h"
// #include "stack.h"
// #include "string.h"

#endif
