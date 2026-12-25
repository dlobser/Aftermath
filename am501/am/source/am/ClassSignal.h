/***************************************
 Copyright 2015, by Greg Lobser as an
 unpublished work. All rights reserved.
 ***************************************/

#ifndef ClassSignal
#define ClassSignal
#include "amtypes.h"
#include "global.h"


/*****************************************************************
 StartEdits and ApplyEdits require these declarations:
 char  fename[KSTR]
 FILE *fedit
 Long  i1,fpos,ednew,edold,data
 *****************************************************************/

#define StartEdits(fname)                                            \
 if(!EditsOff){                                                      \
    if(LocalEdits) strcpy(fename,getFname(fname));                   \
    else           strcpy(fename,fname);                             \
    strcat(fename,".e");                                             \
    fedit = fopen(fename,"r");                                       \
    fpos = 999999999;                                                \
    if(fedit!=NULL){                                                 \
       fgets(fename,KSTR,fedit);                                      \
       fread(&fpos ,4,1,fedit);                                      \
       fread(&ednew,2,1,fedit);                                      \
       fread(&edold,2,1,fedit);                                      \
    }                                                                \
  }

#define ApplyEdits(fname,data)                                       \
 if(!EditsOff){                                                      \
    if(i1>=fpos){                                                    \
      while(i1>fpos){                                                \
         fpos = 999999999;                                           \
         if((fedit!=NULL)&&(!feof(fedit))){                          \
            fread(&fpos ,4,1,fedit);                                 \
            fread(&ednew,2,1,fedit);                                 \
            fread(&edold,2,1,fedit);                                 \
         }                                                           \
      }                                                              \
      if(i1==fpos){                                                  \
        if((edold!=data)&&(edold>-32760)&&(edold<32760)){            \
           printf("Edits are inconsistent in %s\n",fname);           \
           printf("  offset: %ld raw: %d edits file: %d\n",          \
             fpos,data,edold);                                       \
        }                                                            \
        else{                                                        \
          if(ifeditsfull) data=0x8fff; else data = ednew;            \
          if((rejectsFound)&&((rejects->np)<(rejects->mp))){         \
             *rejectsx++ = (double)fpos;                             \
             *rejectsy++ = (double)edold;                            \
             rejects->np += 1;                                       \
          }                                                          \
        }                                                            \
      }                                                              \
    }                                                                \
    i1++;                                                            \
 }

extern void ClassSignalInit();

extern DictP    dictsignal;
extern MessageP dosignal;

struct signal {
   Long     type;     int     subset;
   Long     mp;       Long     mp_r;
   double  dt;       double  dt_r;
   double  t1;       double  t1_r;
   Long     np;       Long     np_r;
   DoubleP data;     DoubleP data_r;
   double  quant;
   double  t1skew;
   double  cal[6];
   int     ncal;
   int     nbytes;
   int     offset;   int     offset_r;
   char    tag[KSTR];
   int     id;
};

extern double windowfactor;

extern void   getmp();
extern void   abread();                                /* ansi */
extern void   four1(DoubleP data, Long nn, Long isign);  /* ansi */
extern void   RectangularWindow();                     /* ansi */
extern double thetaz(double re,double im);             /* ansi */
extern void  (*window)();                              /* ansi */
extern char   windowname[];                            /* ansi */
extern void   realfft();
extern Long   geti1i2();
extern void sgnlzero();

#endif
