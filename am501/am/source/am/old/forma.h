/***************************************
 Copyright 2015, by Greg Lobser as an
 unpublished work. All rights reserved.
 ***************************************/

#ifndef FORMAH
#define FORMAH

struct FirstH {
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
} ;

struct Header {
   char runno[8];
   char mname[8];
   char Date[8];
   Long nr;
   Long nc;
   char Time[8];
   Long nfrec;
   Long nfwrd;
   Long type;
   Long matno;
   Long dummy1;
   Long dummy2;
} ;



#endif
