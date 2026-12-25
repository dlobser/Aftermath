/***************************************
 Copyright 2015, by Greg Lobser as an
 unpublished work. All rights reserved.
 ***************************************/

#include <stdlib.h>
#include "amtypes.h"
#define FORMAREC 4096
#define KBPCW    1
#define KBPIW    4
#define KBPRW    8
#define KIWPR    1024   /* FORMAREC/KBPIW */
#define KRWPR    512    /* FORMAREC/KBPIW */
#define KHPR     64     /* KIWPR/16       */
#define Mtype    20

#define pkmptr(m,ir,ic,nr) (m+(ic*nr+ir))

typedef struct {
   char runno[8];
   Long nextrec;
   Long Mrec;
   Long Mwrd;
   Long Wrec;
   Long Wwrd;
   Long dummy8;
   Long nmat;
   Long dummy10;
   Long dummy11;
   Long dummy12;
   Long dummy13;
   Long dummy14;
   Long dummy15;
   Long dummy16;
} FirstH;

typedef struct {
   char runno[8];
   char name[8];
   char date[8];
   Long nr;
   Long nc;
   char time[8];
   Long nfrec;
   Long nfwrd;
   Long type;
   Long matno;
   Long dummy1;
   Long dummy2;
} Header;

typedef struct {
   char    runno[9];
   char    name[9];
   char    date[9];
   char    time[9];
   Long    nr;
   Long    nc;
   Long    type;
   DoubleP mat;
} Rmat;

typedef struct {
   FILE  *fptr;
   CharP name;
   CharP type;
   int   new ;
   int   readonly;
} File;

extern  int  PK_utape();
extern  int  PK_rtape();
extern  int  PK_wtape();
extern  int  PK_ltape();
extern  int  formafind();
extern  void ifforma();
extern  void formadimensions();
extern  void formarename();
extern  Long formasize();
extern  void getformasize();
