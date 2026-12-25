/***************************************
 Copyright 2015, by Greg Lobser as an
 unpublished work. All rights reserved.
 ***************************************/

#include <stdio.h>
#include <stdlib.h>
// #include <malloc.h>
#include <math.h>
#include <fcntl.h>
#include <ctype.h>
#include <string.h>
#include "errormsg.h"
#include "ClassList.h"
#include "ClassSignal.h"
#include "ClassSignalP.h"
#include "ClassVector.h"
#include "ClassString.h"
#include "ClassReal.h"
#include "ClassInt.h"
#include "ClassRootP.h"
#include "abheader.h"
#include "global.h"
#include "error.h"
#include "must.h"

#define PASS1 -2
#define PASS2 -1
#define KHEAD 10240

#define IFREMOTE -1

struct datablock  *data;
struct datawords  *dw;
struct dataedits  *de;
struct editblock  *edit;
/*
struct header     head2;
struct headerin    headin;
struct dheader     dhead;
struct eheader     ehead;
*/
struct headerlist *hl;
short int nblock;

int Count = 0;

char  *hs[KSTR];
unsigned char  mustBuffer[8192],*must_buffer;
Long  *mustFpos  = NULL;
short *mustEdnew = NULL;
short *mustEdold = NULL;

Long  *must_fpos  = NULL;
short *must_ednew = NULL;
short *must_edold = NULL;

Long   must_medits,must_nedits,must_iedit,must_ibuff;

int nhs=0;

#define StartEDITS()                   \
 rejects->np  = 0;                     \
 rejectsx     = rejects->x;            \
 rejectsy     = rejects->y;            \
 if(!EditsOff){                        \
    must_iedit=0;                      \
    if(must_nedits>0){                 \
       fpos  = must_fpos [must_iedit]; \
       ednew = must_ednew[must_iedit]; \
       edold = must_edold[must_iedit]; \
    }                                  \
    else{                              \
       fpos = 9999999;                 \
    }                                  \
  }

#define ApplyEDITS(fname,data)                                  \
 if(!EditsOff){                                                 \
    if(must_nedits>0){                                          \
      if(start>=fpos){                                          \
         while(start>fpos){                                     \
            fpos = 999999999;                                   \
            if(must_iedit<must_nedits){                         \
               must_iedit++;                                    \
               fpos  = must_fpos [must_iedit];                  \
               ednew = must_ednew[must_iedit];                  \
               edold = must_edold[must_iedit];                  \
            }                                                   \
         }                                                      \
         if(start==fpos){                                       \
            if((edold!=data)&&(edold>-32760)&&(edold<32760)){   \
               printf("Edits are inconsistent in %s\n",fname);  \
               printf("  offset: %ld raw: %d edits file: %d\n", \
                 fpos,data,edold);                              \
            }                                                   \
            else{                                               \
              if(ifeditsfull) data=0x8fff; else data = ednew;   \
              if((rejects->np)<(rejects->mp)){                  \
                 *rejectsx++ = (double)fpos;                    \
                 *rejectsy++ = (double)edold;                   \
                 rejects->np += 1;                              \
              }                                                 \
            }                                                   \
         }                                                      \
       }                                                        \
    }                                                           \
 }                                                              \
 start++;

#define getRejects                               \
  if (rejects->np > 0){                          \
    rejectsx = rejects->x;                       \
    rejectsy = rejects->y;                       \
    for(k=0; k<(rejects->np); k++){              \
      j  = ncal-1;                               \
      rr = cal[j];                               \
      while(j>0) rr = rr*(*rejectsy) + cal[--j]; \
      *rejectsy++ = rr;                          \
      *rejectsx -= (double)s->offset;            \
      *rejectsx *=         s->dt;                \
      *rejectsx +=         s->t1;                \
      rejectsx++;                                \
    }                                            \
  }

void mustInit()
{ 
  dcinstall("mustread"        ,doexec,mustread        ,dictsignal);
  dcinstall("mustheader"      ,doexec,getHeaderList   ,dictstr   );
}

/* ----------------------------------------------------------------------
   Routines that function either locally or across the network.
   ---------------------------------------------------------------------- */

Long getBuffer(host,fname,start,n,nb,endheader)
char *host,*fname;
Long  start,n;
int   nb,endheader;
{ static Long    nbuff;
  char           st[KSTR];
  int            failure,i;

  if ((filp=fopen(fname,"rb"))==NULL){
    sprintf(st,"Unable to open \"%s\"\n",fname);
    printa(st);  
    dostop(); return(0);
  }

  failure = fseek(filp,endheader+(start*nb),0);
  if(failure){
    sprintf(st,"Can not locate start of file %s\n",fname);
    printa(st);
    dostop(); return(0);
  }

  must_buffer = mustBuffer;

  nbuff = fread(must_buffer,nb,n,filp);


  if(filp){ fclose(filp); filp=NULL; }
  return nbuff;
}

void swab8(void *k)
{ char *ck,c;
  ck    = k;

  c     = ck[0];
  ck[0] = ck[7];
  ck[7] = c;

  c     = ck[1];
  ck[1] = ck[6];
  ck[6] = c;

  c     = ck[2];
  ck[2] = ck[5];
  ck[5] = c;

  c     = ck[3];
  ck[3] = ck[4];
  ck[4] = c;

}

void swab4(void *k)
{ char *ck,c;
  ck    = k;
  c     = ck[0];
  ck[0] = ck[3];
  ck[3] = c;
  c     = ck[1];
  ck[1] = ck[2];
  ck[2] = c;
}

void swab2(void *k)
{ char *ck,c;
  ck = k;
  c     = ck[0];
  ck[0] = ck[1];
  ck[1] = c;
}

void getEdits(host,fname)
char *host,*fname;
{ char  fename[KSTR];
  Long  i,j,n,start,medits;
  Long  fpos;
  short ednew,edold;
  unsigned short *Pednew,*Pedold;
  Long           *Pfpos;
  if(must_fpos != NULL){
     if(mustEdold!=NULL){ free(mustEdold); mustEdold=NULL; }
     if(mustEdnew!=NULL){ free(mustEdnew); mustEdnew=NULL; }
     if(mustFpos !=NULL){ free(mustFpos);  mustFpos =NULL; }
  }

  if(LocalEdits) strcpy(fename,getFname(fname));
  else           strcpy(fename,fname);

  strcat(fename,".e");
  fedit = fopen(fename,"rb");
  must_nedits = 0;

  n = 0;
  if(ifswab){
     if(fedit!=NULL){
        fgets(fename,KSTR,fedit);
        while(!feof(fedit)){
           fpos = ednew = edold = 0;
           fread(&fpos ,4,1,fedit); swab4(&fpos);
           fread(&ednew,2,1,fedit); swab2(&ednew);
           fread(&edold,2,1,fedit); swab2(&edold);
           if(fpos!=0) n++;
        }
        if(n>0){
           mustFpos  = (Long *)malloc(n*sizeof(Long ));
           mustEdnew = (short*)malloc(n*sizeof(short));
           mustEdold = (short*)malloc(n*sizeof(short));
           fseek(fedit,0,0);
           fgets(fename,KSTR,fedit);
           if(fedit!=NULL){
              for(i=0; i<n; i++){
                 fread(mustFpos +i,4,1,fedit); swab4(mustFpos +i);
                 fread(mustEdnew+i,2,1,fedit); swab2(mustEdnew+i);
                 fread(mustEdold+i,2,1,fedit); swab2(mustEdold+i);
              }
           }
        }
        fclose(fedit);
        fedit = NULL;
     }
  }
  else{
     if(fedit!=NULL){
        fgets(fename,KSTR,fedit);
        while(!feof(fedit)){
           fpos = ednew = edold = 0;
           fread(&fpos ,4,1,fedit);
           fread(&ednew,2,1,fedit);
           fread(&edold,2,1,fedit);
           if(fpos!=0) n++;
        }
   
        if(n>0){
           mustFpos  = (Long *)malloc(n*sizeof(Long ));
           mustEdnew = (short*)malloc(n*sizeof(short));
           mustEdold = (short*)malloc(n*sizeof(short));
           fseek(fedit,0,0);
           fgets(fename,KSTR,fedit);
           if(fedit!=NULL){
              for(i=0; i<n; i++){
                 fread(mustFpos +i,4,1,fedit);
                 fread(mustEdnew+i,2,1,fedit);
                 fread(mustEdold+i,2,1,fedit);
              }
           }
        }
        fclose(fedit);
        fedit = NULL;
     }
  }
  must_fpos   = mustFpos;
  must_ednew  = mustEdnew;
  must_edold  = mustEdold;
  must_nedits = n;
}

void getHeaderList_local(fname,head)
char *fname,*head;
{ char    *sp;
  char    card[KSTR],st[KSTR];
  struct  list *L;

  if ((filp=fopen(fname,"rb"))==NULL){
    sprintf(st,"Unable to open \"%s\"\n",fname);
    printa(st);  
    dostop(); return;
  }

  if(filp==NULL) return; 
  fseek(filp,0,0);

  fgets(card,KSTR,filp); 
  strcpy(head,card);

  while(strncmp(card,"end-of-header",13)){
     fgets(card,KSTR,filp); 
     strcat(head,card);
  }
  if(filp){ fclose(filp); filp=NULL; }
}

/*h#f*/ void getHeaderList()
/*h# This command is waiting for further documentation.*/
{ char    fname[KSTR],*sp;
  char    hostname[KSTR],parsename[KSTR],host[KSTR];
  char    head[KHEAD];
  char   *cptr,*cend;
  char    card[KSTR],left[KSTR],right[KSTR];
  struct  list *L;

  get(fname); pop();                   /*h#i(string:fname)*/
  get(&L);    Dup(); clearlist();      /*h#i(list:L)*/

  strcpy(parsename,fname);

  getHeaderList_local (     fname,head);

  if(!head[0]) return;
  cptr = head;
  cend = cptr + strlen(head) - 1;
  cptr = (char*)strtok(cptr,"\n");
  while((cptr<cend)&&(strncmp(cptr,"end-of-header",13))){
     strcpy(card,cptr);
     cptr += strlen(card)+1;
     strcpy(left ,(char*)(strtok(card,"=")));
     strcpy(right,(char*)(strtok(NULL,"=")));
     push(domark,"");
       push(dostr,left);  stringstrip();
       push(dostr,right); stringstrip();
     groupobj();
     swap();
     pushlist(); doequal();
     cptr = (char*)strtok(cptr,"\n");
  }
  pop();
  Result(dooary,L); /*h#=(list:L)*/
}

void getHeaderStrings(host,fname,hs,n,endheader)
char *host,*fname,**hs;
int  *n,*endheader;
{ char    *sp;
  char    head[KHEAD];
  char   *cptr,*cend;
  char    card[KSTR],left[KSTR],right[KSTR];
  struct  list *L;
  int     i,N;


  N = *n;
  if(N>0){
     for(i=(2*N-1); i>=0; i--){
        free(hs[i]);
        hs[i] = NULL;
     }
  }


  getHeaderList_local (     fname,head);

  *endheader = strlen(head);

  if(!head[0]) return;
  N    = 0;
  cptr = head;
  cend = cptr + strlen(head) - 1;
  cptr = (char*)strtok(cptr,"\n");
  while((cptr<cend)&&(strncmp(cptr,"end-of-header",13))){
     strcpy(card,cptr);
     cptr += strlen(card)+1;
     strcpy(left ,(char*)(strtok(card,"=")));
     strcpy(right,(char*)(strtok(NULL,"=")));

     push(dostr,left);  stringstrip(); get(left);  pop();
     push(dostr,right); stringstrip(); get(right); pop();

     hs[N++] = (char*)strdup(left);
     hs[N++] = (char*)strdup(right);

     cptr = (char*)strtok(cptr,"\n");
  }
  *n = N;
}

/* ----------------------------------------------------------------------
   Get MUST header
   ---------------------------------------------------------------------- */

void getMustHeader(ah,fin)
Aheader *ah;
FILE    *fin;
{ CharP  cardp,hostp,sp;
  char   card[KSTR];
  char   Header[10000];
  char   s[KSTR];
  char   c;
  Long   i,NU;
  int    addspace,count,done,len,gotit,ncalv,ncalp,ncali;
  int    h,m;
  double V[6],P[6],I[6],sec;

  Long   ahI;
  double ahR;
  char   ahS[KSTR];

  if(fin==NULL) return;

  ah->type   =  0;
  ah->nb     =  0;
  ah->np     = -1;
  ah->dt     =  0.;
  ah->t1     =  1.e+8;
  ah->t1skew =  0.0;
  ah->ncal   =  0;  
  ah->t1n2lk =  0.0;
  ah->mask   =  0  ;
  ah->bshift =  0  ;
  strcpy(ah->dtype ,"");
  strcpy(ah->t1irig,"");
  strcpy(ah->tag   ,"");
  for(i=0; i<6; i++) ah->cal[i] = 0.0;

  strcpy(s,"end-of-header"); sp = s;
  done  = 0;
  count = 0;
  hostp = Header;
  while(!done){
     fgets(card,KSTR,fin); 
     cardp = card;
     addspace = 1;
     if(feof(fin)) return;
     len  = strlen(card);
     done = Find(cardp,sp);
     if(!done){
        for(i=0; i<strlen(card); i++){
           c=card[i];
           if(isspace(c)){if(addspace){*hostp++ = ' ';count++;addspace=0;}}
           else                       {*hostp++ =  c ;count++;addspace=1;}
        }
     }
     *hostp++ = '\n';
     *hostp   = '\0';
  }

  ah->data1 = (double*)ftell(fin);

  if(!getI ("\ntype = " ,Header,&ahI)) ah->type   = ahI;
  if(!getI ("nbytes = " ,Header,&ahI)) ah->nb     = ahI;
  if(!getI ("np = "     ,Header,&ahI)) ah->np     = ahI;
  if(!getX ("mask = "   ,Header,&ahI)) ah->mask   = ahI;
  if(!getI ("bshift = " ,Header,&ahI)) ah->bshift = ahI;
  if(!getR ("dt = "     ,Header,&ahR)) ah->dt     = ahR;
  if(!getR ("t1n2lk = " ,Header,&ahR)) ah->t1n2lk = ahR;
  if(!getR ("t1skew = " ,Header,&ahR)) ah->t1skew = ahR;
  if(!getSW("dtype = "  ,Header, ahS)) strcpy(ah->dtype ,ahS);
  if(!getSW("t1irig = " ,Header, ahS)) strcpy(ah->t1irig,ahS);
  if(!getS ("tag0 = "   ,Header, ahS)) Strcat(ah->tag   ,ahS);
  if(!getS ("tag1 = "   ,Header, ahS)) Strcat(ah->tag   ,ahS);
  if(!getS ("tag2 = "   ,Header, ahS)) Strcat(ah->tag   ,ahS);
  if(!getS ("tag3 = "   ,Header, ahS)) Strcat(ah->tag   ,ahS);
  if(!getS ("tag4 = "   ,Header, ahS)) Strcat(ah->tag   ,ahS);
  if(!getS ("tag5 = "   ,Header, ahS)) Strcat(ah->tag   ,ahS);
  if(!getS ("tag6 = "   ,Header, ahS)) Strcat(ah->tag   ,ahS);
  if(!getS ("tag7 = "   ,Header, ahS)) Strcat(ah->tag   ,ahS);
  if(!getS ("tag8 = "   ,Header, ahS)) Strcat(ah->tag   ,ahS);
  if(!getS ("tag9 = "   ,Header, ahS)) Strcat(ah->tag   ,ahS);
  if(!getS ("tag10 = "  ,Header, ahS)) Strcat(ah->tag   ,ahS);
  if(!getS ("tag11 = "  ,Header, ahS)) Strcat(ah->tag   ,ahS);
  if(!getS ("tag12 = "  ,Header, ahS)) Strcat(ah->tag   ,ahS);
  if(!getS ("tag13 = "  ,Header, ahS)) Strcat(ah->tag   ,ahS);
  if(!getS ("tag14 = "  ,Header, ahS)) Strcat(ah->tag   ,ahS);
  if(!getS ("tag15 = "  ,Header, ahS)) Strcat(ah->tag   ,ahS);
  if(!getS ("tag16 = "  ,Header, ahS)) Strcat(ah->tag   ,ahS);
  if(!getS ("tag17 = "  ,Header, ahS)) Strcat(ah->tag   ,ahS);
  if(!getS ("tag18 = "  ,Header, ahS)) Strcat(ah->tag   ,ahS);
  if(!getS ("tag19 = "  ,Header, ahS)) Strcat(ah->tag   ,ahS);

  if(getR("t1 = ",Header,&(ah->t1))){
     if(getSW("t1irig = ",Header,s)) ah->t1 = 0.0;
     else{
        sscanf(s,"%d:%d:%lf",&h,&m,&sec);
        ah->t1 = sec + (60.*m) + (3600.*h);
     }
  }

  ncalv=0;
  for(i=0; i<6; i++){
     sprintf(s,"V%ld = ",i);
     if(getR(s,Header,&V[i])) break; else ncalv++;
  }
  if(ncalv<2){
     ncalv=2;
     V[0] = 0.0;
     V[1] = 1.0;
  }

  ncalp=0;
  for(i=0; i<6; i++){
     sprintf(s,"P%ld = ",i);
     if(getR(s,Header,&P[i])) break; else ncalp++;
  }
  if(ncalp<2){
     ncalp=2;
     P[0] = 0.0;
     P[1] = 1.0;
  }

  ncali=0;
  for(i=0; i<6; i++){
     sprintf(s,"I%ld = ",i);
     if(getR(s,Header,&I[i])) break; else ncali++;
  }
  if(ncali<2){
     ncali=2;
     I[0] = 0.0;
     I[1] = 1.0;
  }

  if(!strcmp(units,"eu")){
     for(i=0; i<ncalp; i++) ah->cal[i] = I[1]*P[i];
     ah->cal[0] += I[0];
     ah->ncal    = ncalp;
  }
  else if(!strcmp(units,"eun")){
     for(i=0; i<ncalp; i++) ah->cal[i] = P[i];
     ah->ncal = ncalp;
  }
  else if (!strcmp(units,"volts")){
     for(i=0; i<ncalv; i++) ah->cal[i] = V[i];
     ah->ncal = ncalv;
  }
  else if (!strcmp(units,"counts")){
     ah->cal[0] = 0.0;
     ah->cal[1] = 1.0;
     ah->ncal    = 2;
  }

  if((ah->t1)>1.e9) ah->t1 = 0.0;

  if((ah->nb==0)||(ah->dt==0.0)||(ah->t1>1.e9)||(ah->ncal==0)){
     ah->np = -1;
     ah->nb =  0;
  }

/*
  printHeader(ah);
*/
}

char *findkey(hs,cmp,n)
char **hs,*cmp;
int    n;
{ static char xxx = 0;
  int i;

  i = 0;
  while((i<n)&&(strcmp(hs[i],cmp)))i += 2;

  if(i>=n) return(NULL);
  else     return(hs[i+1]);
}

/*###*/ void mustread_8u(
   s         /* Signal to store data                     */
  ,rejects   /* Vector to hold the rejected values       */
  ,cal       /* Cal factors                              */
  ,hs        /* String array containing the ascii header */
  ,endheader /* File position of the first data value    */
  ,host      /* Host name, NULL if on the local machine  */
  ,fname     /* File name                                */
  ,start     /* Index to starting data word in file      */
  ,nread     /* Number of data values to read            */
  ,ncal      /* Number of calibration coefficients       */
  ,nhs       /* Length of hs vector of strings           */
)
SignalP  s;
VectorP  rejects;
char    *host,*fname,**hs;
int      nhs,endheader;
Long     start,nread,ncal;
double  *cal;
{ DoubleP        t,rejectsx,rejectsy;
  Long           i,j,k,nb,np,fpos,nbuff;
  double         r,rr,t1;
  int            failure;
  short          ednew,edold;
  char           st[KSTR];
  char          *key;
  unsigned char *bp,datab;

/*********************
  Header info
 *********************/

  nb = 1;
  t1 = 1.e20;

  key = findkey(hs,"np",nhs); if(key) sscanf(key,"%ld",&np);

  t = s->data;

/*********************
  Read data
 *********************/

  must_buffer = mustBuffer;
  i = 0;
  StartEDITS();
  nbuff = getBuffer(host,fname,start,min(nread,8192),nb,endheader);
  while((nread>0)&&(nbuff>0)){
     for(j=0; j<nbuff; j++){
        datab = must_buffer[j];
/*      ApplyEDITS(fname,datab); */
        k  = ncal-1;
        rr = cal[k];
        while(k>0) rr = rr*datab + cal[--k];
        *t++ = rr;
        i++;
     }
     nread -= nbuff;
     nbuff  = getBuffer(host,fname,start,min(nread,8192),nb,endheader);
  }
  s->np = i;

  getRejects;

}

/*###*/ void mustread_8s(
   s         /* Signal to store data                     */
  ,rejects   /* Vector to hold the rejected values       */
  ,cal       /* Cal factors                              */
  ,hs        /* String array containing the ascii header */
  ,endheader /* File position of the first data value    */
  ,host      /* Host name, NULL if on the local machine  */
  ,fname     /* File name                                */
  ,start     /* Index to starting data word in file      */
  ,nread     /* Number of data values to read            */
  ,ncal      /* Number of calibration coefficients       */
  ,nhs       /* Length of hs vector of strings           */
)
SignalP  s;
VectorP  rejects;
char    *host,*fname,**hs;
int      nhs,endheader;
Long     start,nread,ncal;
double  *cal;
{ DoubleP        t,rejectsx,rejectsy;
  Long           i,j,k,nb,np,fpos,nbuff;
  double         r,rr,t1;
  int            failure;
  short          ednew,edold;
  char           st[KSTR];
  char          *key;
  unsigned char *bp,datab;
  short          bs;

/*********************
  Header info
 *********************/

  nb = 1;
  t1 = 1.e20;

  key = findkey(hs,"np",nhs); if(key) sscanf(key,"%ld",&np);

  t = s->data;

/*********************
  Read data
 *********************/

  must_buffer = mustBuffer;
  i = 0;
  StartEDITS();
  nbuff = getBuffer(host,fname,start,min(nread,8192),nb,endheader);
  while((nread>0)&&(nbuff>0)){
     for(j=0; j<nbuff; j++){
        bs = must_buffer[j];
        if(bs&128) bs |= 0xff00;
        ApplyEDITS(fname,bs);
        k  = ncal-1;
        rr = cal[k];
        while(k>0) rr = rr*bs + cal[--k];
        *t++ = rr;
        i++;
     }
     nread -= nbuff;
     nbuff  = getBuffer(host,fname,start,min(nread,8192),nb,endheader);
  }
  s->np = i;

  getRejects;

}

/*###*/ void mustread_8sa(
   s         /* Signal to store data                     */
  ,rejects   /* Vector to hold the rejected values       */
  ,cal       /* Cal factors                              */
  ,hs        /* String array containing the ascii header */
  ,endheader /* File position of the first data value    */
  ,host      /* Host name, NULL if on the local machine  */
  ,fname     /* File name                                */
  ,start     /* Index to starting data word in file      */
  ,nread     /* Number of data values to read            */
  ,ncal      /* Number of calibration coefficients       */
  ,nhs       /* Length of hs vector of strings           */
)
SignalP  s;
VectorP  rejects;
char    *host,*fname,**hs;
int      nhs,endheader;
Long     start,nread,ncal;
double  *cal;
{ DoubleP        t,rejectsx,rejectsy;
  Long           i,j,k,nb,np,fpos,nbuff;
  double         r,rr,t1;
  int            failure;
  short          ednew,edold;
  char           st[KSTR];
  char          *key;
  unsigned char *bp,datab;
  short          bs;

/*********************
  Header info
 *********************/

  nb = 1;
  t1 = 1.e20;

  key = findkey(hs,"np",nhs); if(key) sscanf(key,"%ld",&np);

  t = s->data;

/*********************
  Read data
 *********************/

  must_buffer = mustBuffer;
  i = 0;
  StartEDITS();
  nbuff = getBuffer(host,fname,start,min(nread,8192),nb,endheader);
  while((nread>0)&&(nbuff>0)){
     for(j=0; j<nbuff; j++){
        bs = must_buffer[j];
        if(bs&128) bs |= 0xff00;
        ApplyEDITS(fname,bs);
        bs *= -1;
        if(bs==128) bs = -128;
        k  = ncal-1;
        rr = cal[k];
        while(k>0) rr = rr*bs + cal[--k];
        *t++ = rr;
        i++;
     }
     nread -= nbuff;
     nbuff  = getBuffer(host,fname,start,min(nread,8192),nb,endheader);
  }
  s->np = i;

  getRejects;

}

/*============================== 16 bit ====================

/*###*/ void mustread_16u(
   s         /* Signal to store data                     */
  ,rejects   /* Vector to hold the rejected values       */
  ,cal       /* Cal factors                              */
  ,hs        /* String array containing the ascii header */
  ,endheader /* File position of the first data value    */
  ,host      /* Host name, NULL if on the local machine  */
  ,fname     /* File name                                */
  ,start     /* Index to starting data word in file      */
  ,nread     /* Number of data values to read            */
  ,ncal      /* Number of calibration coefficients       */
  ,nhs       /* Length of hs vector of strings           */
)
SignalP  s;
VectorP  rejects;
char    *host,*fname,**hs;
int      nhs,endheader;
Long     start,nread,ncal;
double  *cal;
{ DoubleP        t,rejectsx,rejectsy;
  Long           i,j,k,nb,np,fpos,nbuff;
  double         r,rr,t1;
  int            failure;
  short          ednew,edold;
  char           st[KSTR];
  char          *key;
  unsigned char *bp;
  int            buffsize;
  unsigned short datai;
  unsigned char  *dp,datac[4];
  int            D;
  Long           mask,smask,bshift;

  D = sizeof(datai);

/*********************
  Header info
 *********************/

  nb = 2;
  t1 = 1.e20;

  buffsize = 8192/nb;

  bshift = 0;
  mask   = 0xffffffff;

  key = findkey(hs,"np"    ,nhs); if(key) sscanf(key,"%ld",&np);
  key = findkey(hs,"mask"  ,nhs); if(key) sscanf(key,"%ld",&mask);
  key = findkey(hs,"bshift",nhs); if(key) sscanf(key,"%ld",&bshift);

  t = s->data;

  if(mask==0) mask = 0xffffffff;

/*********************
  Read data
 *********************/

  must_buffer = mustBuffer;
  i = 0;
  nbuff = getBuffer(host,fname,start,min(nread,buffsize),nb,endheader);
  dp = (char*)(&datai);
  while((nread>0)&&(nbuff>0)){
     if(ifswab){
        datai = 0;
        for(j=0; j<(nbuff*2); j+=2){
           *(dp+0) = must_buffer[j+2];
           *(dp+1) = must_buffer[j+1];
           k  = ncal-1;
           rr = cal[k];
           while(k>0) rr = rr*datai + cal[--k];
           *t++ = rr;
           i++;
        }
     }
     else{
        *dp = 0;
        for(j=0; j<(nbuff*2); j+=2){
           *(dp+D-2) = must_buffer[j+1];
           *(dp+D-1) = must_buffer[j+0];
           k  = ncal-1;
           rr = cal[k];
           while(k>0) rr = rr*datai + cal[--k];
           *t++ = rr;
           i++;
        }
     }
     start += nbuff;
     nread -= nbuff;
     nbuff  = getBuffer(host,fname,start,min(nread,buffsize),nb,endheader);
  }
  s->np = i;
}

/*###*/ void mustread_16s(
   s         /* Signal to store data                     */
  ,rejects   /* Vector to hold the rejected values       */
  ,cal       /* Cal factors                              */
  ,hs        /* String array containing the ascii header */
  ,endheader /* File position of the first data value    */
  ,host      /* Host name, NULL if on the local machine  */
  ,fname     /* File name                                */
  ,start     /* Index to starting data word in file      */
  ,nread     /* Number of data values to read            */
  ,ncal      /* Number of calibration coefficients       */
  ,nhs       /* Length of hs vector of strings           */
)
SignalP  s;
VectorP  rejects;
char    *host,*fname,**hs;
int      nhs,endheader;
Long     start,nread,ncal;
double  *cal;
{ DoubleP        t,rejectsx,rejectsy;
  Long           i,j,k,nb,np,fpos,nbuff;
  double         r,rr,t1;
  int            failure;
  short          ednew,edold;
  char           st[KSTR];
  char          *key;
  unsigned char *bp;
  short int      dataw,*dp;
  int            buffsize;
  unsigned char *rp,c;

/*********************
  Header info
 *********************/

  nb = 2;
  t1 = 1.e20;

  buffsize = 8192/nb;

  key = findkey(hs,"np",nhs); if(key) sscanf(key,"%ld",&np);

  t = s->data;

/*********************
  Read data
 *********************/

  must_buffer = mustBuffer;
  i = 0;
  StartEDITS();
  nbuff = getBuffer(host,fname,start,min(nread,buffsize),nb,endheader);
  dp    = (short int*)must_buffer;
  while((nread>0)&&(nbuff>0)){
     if(ifswab){
        rp = (char*)(&dataw);
        for(j=0; j<nbuff; j++){
           dataw = dp[j];
           c     = rp[0];
           rp[0] = rp[1];
           rp[1] = c;
           ApplyEDITS(fname,dataw);
           k  = ncal-1;
           rr = cal[k];
           while(k>0) rr = rr*dataw + cal[--k];
           *t++ = rr;
           i++;
        }
     }
     else{
        for(j=0; j<nbuff; j++){
           dataw = dp[j];
           ApplyEDITS(fname,dataw);
           k  = ncal-1;
           rr = cal[k];
           while(k>0) rr = rr*dataw + cal[--k];
           *t++ = rr;
           i++;
        }
     }
     nread -= nbuff;
     nbuff  = getBuffer(host,fname,start,min(nread,buffsize),nb,endheader);
  }
  s->np = i;

  getRejects;

}

/*============================== 24 bit ====================

/*###*/ void mustread_24u(
   s         /* Signal to store data                     */
  ,rejects   /* Vector to hold the rejected values       */
  ,cal       /* Cal factors                              */
  ,hs        /* String array containing the ascii header */
  ,endheader /* File position of the first data value    */
  ,host      /* Host name, NULL if on the local machine  */
  ,fname     /* File name                                */
  ,start     /* Index to starting data word in file      */
  ,nread     /* Number of data values to read            */
  ,ncal      /* Number of calibration coefficients       */
  ,nhs       /* Length of hs vector of strings           */
)
SignalP  s;
VectorP  rejects;
char    *host,*fname,**hs;
int      nhs,endheader;
Long     start,nread,ncal;
double  *cal;
{ DoubleP        t,rejectsx,rejectsy;
  Long           i,j,k,nb,np,fpos,nbuff;
  double         r,rr,t1;
  int            failure;
  short          ednew,edold;
  char           st[KSTR];
  char          *key;
  unsigned char *bp;
  int            buffsize;
  unsigned int   datai;
  unsigned char  *dp,datac[4];
  int            D;
  Long           mask,smask,bshift;

  D = sizeof(datai);

/*********************
  Header info
 *********************/

  nb = 3;
  t1 = 1.e20;

  buffsize = 8192/nb;

  bshift = 0;
  mask   = 0xffffffff;

  key = findkey(hs,"np"    ,nhs); if(key) sscanf(key,"%ld",&np);
  key = findkey(hs,"mask"  ,nhs); if(key) sscanf(key,"%ld",&mask);
  key = findkey(hs,"bshift",nhs); if(key) sscanf(key,"%ld",&bshift);

  t = s->data;

  if(mask==0) mask = 0xffffffff;

/*********************
  Read data
 *********************/

  must_buffer = mustBuffer;
  i = 0;
  nbuff = getBuffer(host,fname,start,min(nread,buffsize),nb,endheader);
  dp = (char*)(&datai);
  while((nread>0)&&(nbuff>0)){
     if(ifswab){
        *(dp+3) = 0;
        for(j=0; j<(nbuff*3); j+=3){
           *(dp+0) = must_buffer[j+2];
           *(dp+1) = must_buffer[j+1];
           *(dp+2) = must_buffer[j+0];
           k  = ncal-1;
           rr = cal[k];
           while(k>0) rr = rr*datai + cal[--k];
           *t++ = rr;
           i++;
        }
     }
     else{
        *dp = 0;
        for(j=0; j<(nbuff*3); j+=3){
           *(dp+D-3) = must_buffer[j+2];
           *(dp+D-2) = must_buffer[j+1];
           *(dp+D-1) = must_buffer[j+0];
           k  = ncal-1;
           rr = cal[k];
           while(k>0) rr = rr*datai + cal[--k];
           *t++ = rr;
           i++;
        }
     }
     start += nbuff;
     nread -= nbuff;
     nbuff  = getBuffer(host,fname,start,min(nread,buffsize),nb,endheader);
  }
  s->np = i;
}

/*###*/ void mustread_24s(
   s         /* Signal to store data                     */
  ,rejects   /* Vector to hold the rejected values       */
  ,cal       /* Cal factors                              */
  ,hs        /* String array containing the ascii header */
  ,endheader /* File position of the first data value    */
  ,host      /* Host name, NULL if on the local machine  */
  ,fname     /* File name                                */
  ,start     /* Index to starting data word in file      */
  ,nread     /* Number of data values to read            */
  ,ncal      /* Number of calibration coefficients       */
  ,nhs       /* Length of hs vector of strings           */
)
SignalP  s;
VectorP  rejects;
char    *host,*fname,**hs;
int      nhs,endheader;
Long     start,nread,ncal;
double  *cal;
{ DoubleP        t,rejectsx,rejectsy;
  Long           i,j,k,nb,np,fpos,nbuff;
  double         r,rr,t1;
  int            failure;
  short          ednew,edold;
  char           st[KSTR];
  char          *key;
  unsigned char *bp;
  int            buffsize;
  int            datai;
  char           *dp,datac[4];
  int            D;
  unsigned char  msb;
  Long           mask,smask,bshift;

  D = sizeof(datai);

/*********************
  Header info
 *********************/

  nb = 3;
  t1 = 1.e20;

  buffsize = 8192/nb;

  bshift = 0;
  mask   = 0xffffffff;

  key = findkey(hs,"np"    ,nhs); if(key) sscanf(key,"%ld",&np);
  key = findkey(hs,"mask"  ,nhs); if(key) sscanf(key,"%ld",&mask);
  key = findkey(hs,"bshift",nhs); if(key) sscanf(key,"%ld",&bshift);

  t = s->data;

  if(mask==0) mask = 0xffffffff;

/*********************
  Read data
 *********************/

  must_buffer = mustBuffer;
  i = 0;
  nbuff = getBuffer(host,fname,start,min(nread,buffsize),nb,endheader);
  dp = (char*)(&datai);
  while((nread>0)&&(nbuff>0)){
     if(ifswab){
        for(j=0; j<(nbuff*3); j+=3){
           msb = must_buffer[j];
           if(msb&(0x80)) datai = -1; else datai = 0;

           *(dp+0) = must_buffer[j+2];
           *(dp+1) = must_buffer[j+1];
           *(dp+2) = must_buffer[j+0];

           k  = ncal-1;
           rr = cal[k];
           while(k>0) rr = rr*datai + cal[--k];
           *t++ = rr;
           i++;
        }
     }
     else{
        for(j=0; j<(nbuff*3); j+=3){
           msb = must_buffer[j];
           if(msb&(0x80)) datai = -1; else datai = 0;

           *(dp+D-3) = must_buffer[j+2];
           *(dp+D-2) = must_buffer[j+1];
           *(dp+D-1) = must_buffer[j+0];

           k  = ncal-1;
           rr = cal[k];
           while(k>0) rr = rr*datai + cal[--k];
           *t++ = rr;
           i++;
        }
     }
     start += nbuff;
     nread -= nbuff;
     nbuff  = getBuffer(host,fname,start,min(nread,buffsize),nb,endheader);
  }
  s->np = i;
}

/*============================== 32 bit ====================

/*###*/ void mustread_32u(
   s         /* Signal to store data                     */
  ,rejects   /* Vector to hold the rejected values       */
  ,cal       /* Cal factors                              */
  ,hs        /* String array containing the ascii header */
  ,endheader /* File position of the first data value    */
  ,host      /* Host name, NULL if on the local machine  */
  ,fname     /* File name                                */
  ,start     /* Index to starting data word in file      */
  ,nread     /* Number of data values to read            */
  ,ncal      /* Number of calibration coefficients       */
  ,nhs       /* Length of hs vector of strings           */
)
SignalP  s;
VectorP  rejects;
char    *host,*fname,**hs;
int      nhs,endheader;
Long     start,nread,ncal;
double  *cal;
{ DoubleP        t,rejectsx,rejectsy;
  Long           i,j,k,nb,np,fpos,nbuff;
  double         r,rr,t1;
  int            failure;
  short          ednew,edold;
  char           st[KSTR];
  char          *key;
  unsigned char *bp;
  unsigned int   dataw,*dp;
  int            buffsize;
  unsigned char *rp,c;

/*********************
  Header info
 *********************/

  nb = 4;
  t1 = 1.e20;

  buffsize = 8192/nb;

  key = findkey(hs,"np",nhs); if(key) sscanf(key,"%ld",&np);

  t = s->data;

/*********************
  Read data
 *********************/

  must_buffer = mustBuffer;
  i = 0;
  StartEDITS();
  nbuff = getBuffer(host,fname,start,min(nread,buffsize),nb,endheader);
  dp    = (int*)must_buffer;
  while((nread>0)&&(nbuff>0)){
     if(ifswab){
        rp = (char*)(&dataw);
        for(j=0; j<nbuff; j++){
           dataw = dp[j];
           swab4(&dataw);
           ApplyEDITS(fname,dataw);
           k  = ncal-1;
           rr = cal[k];
           while(k>0) rr = rr*dataw + cal[--k];
           *t++ = rr;
           i++;
        }
     }
     else{
        for(j=0; j<nbuff; j++){
           dataw = dp[j];
           ApplyEDITS(fname,dataw);
           k  = ncal-1;
           rr = cal[k];
           while(k>0) rr = rr*dataw + cal[--k];
           *t++ = rr;
           i++;
        }
     }
     nread -= nbuff;
     nbuff  = getBuffer(host,fname,start,min(nread,buffsize),nb,endheader);
  }
  s->np = i;

  getRejects;

}

/*###*/ void mustread_32s(
   s         /* Signal to store data                     */
  ,rejects   /* Vector to hold the rejected values       */
  ,cal       /* Cal factors                              */
  ,hs        /* String array containing the ascii header */
  ,endheader /* File position of the first data value    */
  ,host      /* Host name, NULL if on the local machine  */
  ,fname     /* File name                                */
  ,start     /* Index to starting data word in file      */
  ,nread     /* Number of data values to read            */
  ,ncal      /* Number of calibration coefficients       */
  ,nhs       /* Length of hs vector of strings           */
)
SignalP  s;
VectorP  rejects;
char    *host,*fname,**hs;
int      nhs,endheader;
Long     start,nread,ncal;
double  *cal;
{ DoubleP        t,rejectsx,rejectsy;
  Long           i,j,k,nb,np,fpos,nbuff;
  double         r,rr,t1;
  int            failure;
  short          ednew,edold;
  char           st[KSTR];
  char          *key;
  unsigned char *bp;
  int            dataw,*dp;
  int            buffsize;
  unsigned char *rp,c;

/*********************
  Header info
 *********************/

  nb = 4;
  t1 = 1.e20;

  buffsize = 8192/nb;

  key = findkey(hs,"np",nhs); if(key) sscanf(key,"%ld",&np);

  t = s->data;

/*********************
  Read data
 *********************/

  must_buffer = mustBuffer;
  i = 0;
  StartEDITS();
  nbuff = getBuffer(host,fname,start,min(nread,buffsize),nb,endheader);
  dp    = (int*)must_buffer;
  while((nread>0)&&(nbuff>0)){
     if(ifswab){
        rp = (char*)(&dataw);
        for(j=0; j<nbuff; j++){
           dataw = dp[j];
           swab4(&dataw);
           ApplyEDITS(fname,dataw);
           k  = ncal-1;
           rr = cal[k];
           while(k>0) rr = rr*dataw + cal[--k];
           *t++ = rr;
           i++;
        }
     }
     else{
        for(j=0; j<nbuff; j++){
           dataw = dp[j];
           ApplyEDITS(fname,dataw);
           k  = ncal-1;
           rr = cal[k];
           while(k>0) rr = rr*dataw + cal[--k];
           *t++ = rr;
           i++;
        }
     }
     nread -= nbuff;
     nbuff  = getBuffer(host,fname,start,min(nread,buffsize),nb,endheader);
  }
  s->np = i;

  getRejects;

}

/*###*/ void mustread_48u(
   s         /* Signal to store data                     */
  ,rejects   /* Vector to hold the rejected values       */
  ,cal       /* Cal factors                              */
  ,hs        /* String array containing the ascii header */
  ,endheader /* File position of the first data value    */
  ,host      /* Host name, NULL if on the local machine  */
  ,fname     /* File name                                */
  ,start     /* Index to starting data word in file      */
  ,nread     /* Number of data values to read            */
  ,ncal      /* Number of calibration coefficients       */
  ,nhs       /* Length of hs vector of strings           */
)
SignalP  s;
VectorP  rejects;
char    *host,*fname,**hs;
int      nhs,endheader;
Long     start,nread,ncal;
double  *cal;
{ DoubleP        t,rejectsx,rejectsy;
  Long           i,j,k,nb,np,fpos,nbuff;
  double         r,rr,t1;
  int            failure;
  short          ednew,edold;
  char           st[KSTR];
  char          *key;
  unsigned char *bp;
  int            buffsize;
  Long           datau,datal,*dpu,*dpl;
  unsigned char  datacu[4],datacl[4];
  Long           mask,smask,bshift;
  double         ru,rl;

/*********************
  Header info
 *********************/

  nb = 6;
  t1 = 1.e20;

  buffsize = 8192/nb;

  bshift = 0;
  mask   = 0;

  key = findkey(hs,"np"    ,nhs); if(key) sscanf(key,"%ld",&np);
  key = findkey(hs,"mask"  ,nhs); if(key) sscanf(key,"%ld",&mask);
  key = findkey(hs,"bshift",nhs); if(key) sscanf(key,"%ld",&bshift);

  t = s->data;

  if(mask==0) mask = 0x7fffffff;

  for(i=0; i<ncal; i++) cal[i] = pow(2.0,cal[i]-23.0);

/*********************
  Read data
 *********************/

  dpu         = (Long*)datacu;
  dpl         = (Long*)datacl;
  must_buffer = mustBuffer;
  i = 0;
  nbuff = getBuffer(host,fname,start,min(nread,buffsize),nb,endheader);
  while((nread>0)&&(nbuff>0)){
     for(j=0; j<(nbuff*6); j+=6){

        datacu[0] = 0;
        datacu[1] = must_buffer[j+0];
        datacu[2] = must_buffer[j+1];
        datacu[3] = must_buffer[j+2];

        datacl[0] = 0;
        datacl[1] = must_buffer[j+3];
        datacl[2] = must_buffer[j+4];
        datacl[3] = must_buffer[j+5];

        datau  = *dpu;
        datal  = *dpl;
        smask  = datau & 0x00800000;  if(smask!=0) datau |= 0xff000000;
        smask  = datal & 0x00800000;  if(smask!=0) datal |= 0xff000000;
        datal &= mask;

        ru     = datau * cal[0];
        rl     = datal * cal[1];
        *t++   = ru+rl;
        i++;
     }
     start += nbuff;
     nread -= nbuff;
     nbuff  = getBuffer(host,fname,start,min(nread,buffsize),nb,endheader);
  }
  s->np = i;
}

/*###*/ void mustread_fp_s(
   s         /* Signal to store data                     */
  ,rejects   /* Vector to hold the rejected values       */
  ,cal       /* Cal factors                              */
  ,hs        /* String array containing the ascii header */
  ,endheader /* File position of the first data value    */
  ,host      /* Host name, NULL if on the local machine  */
  ,fname     /* File name                                */
  ,start     /* Index to starting data word in file      */
  ,nread     /* Number of data values to read            */
  ,ncal      /* Number of calibration coefficients       */
  ,nhs       /* Length of hs vector of strings           */
)
SignalP  s;
VectorP  rejects;
char    *host,*fname,**hs;
int      nhs,endheader;
Long     start,nread,ncal;
double  *cal;
{ DoubleP        t,rejectsx,rejectsy;
  Long           i,j,k,nb,np,fpos,nbuff;
  double         r,rr,t1;
  int            failure;
  short          ednew,edold;
  char           st[KSTR];
  char          *key;
  unsigned char *bp;
  float          dataf,*dp;
  double         datad;
  int            buffsize;

/*********************
  Header info
 *********************/

  nb = 4;
  t1 = 1.e20;

  buffsize = 8192/nb;

  key = findkey(hs,"np",nhs); if(key) sscanf(key,"%ld",&np);

  t = s->data;

/*********************
  Read data
 *********************/

  must_buffer = mustBuffer;
  i = 0;
  StartEDITS();
  nbuff = getBuffer(host,fname,start,min(nread,buffsize),nb,endheader);
  dp    = (float*)must_buffer;

  if(ifswab){
     if((ncal==2)&&(cal[0]==0.0)&&((cal[1]==0.0)||(cal[1]==1.0))){
        while((nread>0)&&(nbuff>0)){
           for(j=0; j<nbuff; j++){
              start++;
              dataf = dp[j];
              swab4(&dataf);
              *t++ = dataf;
              i++;
           }
           nread -= nbuff;
           nbuff  = getBuffer(host,fname,start,min(nread,buffsize),nb,endheader);
        }
        s->np = i;
     }
     else{
        while((nread>0)&&(nbuff>0)){
           for(j=0; j<nbuff; j++){

              start++;
              dataf = dp[j];
              swab4(&dataf);
              k  = ncal-1;
              rr = cal[k];
              while(k>0) rr = rr*dataf + cal[--k];
              *t++ = rr;
              i++;
           }
           nread -= nbuff;
           nbuff  = getBuffer(host,fname,start,min(nread,buffsize),nb,endheader);
        }
        s->np = i;
     }
  }
  else{
     if((ncal==2)&&(cal[0]==0.0)&&((cal[1]==0.0)||(cal[1]==1.0))){
        while((nread>0)&&(nbuff>0)){
           for(j=0; j<nbuff; j++){
              start++;
              *t++ = dp[j];
              i++;
           }
           nread -= nbuff;
           nbuff  = getBuffer(host,fname,start,min(nread,buffsize),nb,endheader);
        }
        s->np = i;
     }
     else{
        while((nread>0)&&(nbuff>0)){
           for(j=0; j<nbuff; j++){

              start++;
              datad = dp[j];
              k  = ncal-1;
              rr = cal[k];
              while(k>0) rr = rr*datad + cal[--k];
              *t++ = rr;
              i++;
           }
           nread -= nbuff;
           nbuff  = getBuffer(host,fname,start,min(nread,buffsize),nb,endheader);
        }
        s->np = i;
     }
  }
}

/*###*/ void mustread_fp_d(
   s         /* Signal to store data                     */
  ,rejects   /* Vector to hold the rejected values       */
  ,cal       /* Cal factors                              */
  ,hs        /* String array containing the ascii header */
  ,endheader /* File position of the first data value    */
  ,host      /* Host name, NULL if on the local machine  */
  ,fname     /* File name                                */
  ,start     /* Index to starting data word in file      */
  ,nread     /* Number of data values to read            */
  ,ncal      /* Number of calibration coefficients       */
  ,nhs       /* Length of hs vector of strings           */
)
SignalP  s;
VectorP  rejects;
char    *host,*fname,**hs;
int      nhs,endheader;
Long     start,nread,ncal;
double  *cal;
{ DoubleP        t,rejectsx,rejectsy;
  Long           i,j,k,nb,np,fpos,nbuff;
  double         r,rr,t1;
  int            failure;
  short          ednew,edold;
  char           st[KSTR];
  char          *key;
  unsigned char *bp;
  double         dataf,datad,*dp;
  int            buffsize;

/*********************
  Header info
 *********************/

  nb = 8;
  t1 = 1.e20;

  buffsize = 8192/nb;

  key = findkey(hs,"np",nhs); if(key) sscanf(key,"%ld",&np);

  t = s->data;

/*********************
  Read data
 *********************/

  must_buffer = mustBuffer;
  i = 0;
  StartEDITS();
  nbuff = getBuffer(host,fname,start,min(nread,buffsize),nb,endheader);
  dp    = (double*)must_buffer;

  if(ifswab){
     if((ncal==2)&&(cal[0]==0.0)&&((cal[1]==0.0)||(cal[1]==1.0))){
        while((nread>0)&&(nbuff>0)){
           for(j=0; j<nbuff; j++){
              start++;
              datad = dp[j];
              swab8(&datad);
              *t++ = datad;
              i++;
           }
           nread -= nbuff;
           nbuff  = getBuffer(host,fname,start,min(nread,buffsize),nb,endheader);
        }
        s->np = i;
     }
     else{
        while((nread>0)&&(nbuff>0)){
           for(j=0; j<nbuff; j++){
   
              start++;
              datad = dp[j];
              swab8(&datad);
              k  = ncal-1;
              rr = cal[k];
              while(k>0) rr = rr*datad + cal[--k];
              *t++ = rr;
              i++;
           }
           nread -= nbuff;
           nbuff  = getBuffer(host,fname,start,min(nread,buffsize),nb,endheader);
        }
        s->np = i;
     }
  }
  else{
     if((ncal==2)&&(cal[0]==0.0)&&((cal[1]==0.0)||(cal[1]==1.0))){
        while((nread>0)&&(nbuff>0)){
           for(j=0; j<nbuff; j++){
              start++;
              *t++ = dp[j];
              i++;
           }
           nread -= nbuff;
           nbuff  = getBuffer(host,fname,start,min(nread,buffsize),nb,endheader);
        }
        s->np = i;
     }
     else{
        while((nread>0)&&(nbuff>0)){
           for(j=0; j<nbuff; j++){
   
              start++;
              datad = dp[j];
              k  = ncal-1;
              rr = cal[k];
              while(k>0) rr = rr*datad + cal[--k];
              *t++ = rr;
              i++;
           }
           nread -= nbuff;
           nbuff  = getBuffer(host,fname,start,min(nread,buffsize),nb,endheader);
        }
        s->np = i;
     }
  }
}

/*h#f*/ void mustread()
/*h# This command is waiting for further documentation.*/
{ SignalP  s;
  VectorP  rejects;
  char     *key,fname[KSTR],*sp;
  char     Dtype[KSTR];
  char     hostname[KSTR],parsename[KSTR],host[KSTR],st[KSTR],*hostp;
  int      endheader,ifdtype;
  Long     start,np,mp,nread,ncal,nb;
  Long     i,j,k;
  double   t1,dt,tr,cal[6],rr,t1skew;
  double   I0,I1;

  if (AssertStack(2,dostr,dosignal)) StackError("signal","mustread");
  if (!notstopped) return;

  get(&s);    pop(); /*h#i(signal:s)*/
  get(fname); pop(); /*h#i(string:fname)*/


  strcpy(parsename,fname);

  hostp = NULL;

  getHeaderStrings(hostp,fname,hs,&nhs,&endheader);

  t1skew = 0.0;
  ncal   = 0;
  I0     = 0.0;
  I1     = 1.0;

  ifdtype  = 0;
  Dtype[0] = 0;

  key = findkey(hs,"dt"    ,nhs); if(key)  sscanf(key,"%le"   ,&dt    );
  key = findkey(hs,"t1"    ,nhs); if(key)  sscanf(key,"%le"   ,&t1    );
  key = findkey(hs,"np"    ,nhs); if(key)  sscanf(key,"%ld"   ,&nread );
  key = findkey(hs,"nbytes",nhs); if(key){ sscanf(key,"%ld %s",&nb,Dtype); if(Dtype[0]) ifdtype=1; }
  key = findkey(hs,"t1skew",nhs); if(key)  sscanf(key,"%le"   ,&t1skew);
  key = findkey(hs,"I0"    ,nhs); if(key)  sscanf(key,"%le"   ,&I0);
  key = findkey(hs,"I1"    ,nhs); if(key)  sscanf(key,"%le"   ,&I1);

  key = findkey(hs,"P0"    ,nhs); if(key){ sscanf(key,"%le"   ,cal+0); ncal=1; }
  key = findkey(hs,"P1"    ,nhs); if(key){ sscanf(key,"%le"   ,cal+1); ncal=2; }
  key = findkey(hs,"P2"    ,nhs); if(key){ sscanf(key,"%le"   ,cal+2); ncal=3; }
  key = findkey(hs,"P3"    ,nhs); if(key){ sscanf(key,"%le"   ,cal+3); ncal=4; }
  key = findkey(hs,"P4"    ,nhs); if(key){ sscanf(key,"%le"   ,cal+4); ncal=5; }
  key = findkey(hs,"P5"    ,nhs); if(key){ sscanf(key,"%le"   ,cal+5); ncal=6; }

  if((dt==0.0)||(t1>1.e9)){
     printm("Timing information missing in an ascii file header.");
     dostop(); return;
  }

  if (test(0,doreal)){
    get(&tr); pop(); /*h#i(real:tr)*/
    t1 -= tr;
  }   

  if (!geti1i2(&start,&nread,&t1,dt,s->mp)){ dostop(); return;} 
                         /*h#i(real|int:t1|i1)Starting time -or- index*/
                         /*h#i(real|int:t2|i2)Ending time -or- length*/
  get(&rejects); pop();

  if(!strcmp(units,"eu")){
     for(i=0; i<ncal; i++) cal[i] *= I1; cal[0] += I0;
  }
  else if(!strcmp(units,"counts")){
     ncal   = 2;
     cal[0] = 0.0;
     cal[1] = 1.0;
  }
  else if(!strcmp(units,"volts")){
     ncal = 2;
     key  = findkey(hs,"V0",nhs); if(key) sscanf(key,"%le",cal+0); else cal[0] = 0.0;
     key  = findkey(hs,"V1",nhs); if(key) sscanf(key,"%le",cal+1); else cal[1] = 1.0;
  }

  if(ncal==0){
     cal[0] = 0.0;
     cal[1] = 1.0;
     ncal   = 2;
  }

  s->offset = s->offset_r = start;
  s->t1     = t1;
  s->quant  = fabs(cal[1]);
  s->dt     = dt;
  s->ncal   = ncal;    
  s->nbytes = nb;

  if(nb<=2) getEdits(host,fname);

  push(doint,&must_nedits);
  push(dovector,rejects);
  storing=1;
  vctorgetmp();

  //=========================================================================
  //= Handle the data type (Dtype)
  //=========================================================================

  if(!ifdtype) key = findkey(hs,"dtype",nhs);
  if(key!=NULL){ ifdtype=1; strcpy(Dtype,key); }

  if((ifdtype)&&(!strcmp(Dtype,"rmis"))){
     mustread_8u(s,rejects,cal,hs,endheader,hostp,fname,start,nread,ncal,nhs);
  }
  else if((ifdtype)&&(!strcmp(Dtype,"pcmwis"))){
     mustread_8s(s,rejects,cal,hs,endheader,hostp,fname,start,nread,ncal,nhs);
  }
  else if((ifdtype)&&(!strcmp(Dtype,"PCMWIS"))){
     mustread_8sa(s,rejects,cal,hs,endheader,hostp,fname,start,nread,ncal,nhs);
  }
  else if((ifdtype)&&(!strcmp(Dtype,"dbl"))){
     if(nb==4) mustread_fp_s(s,rejects,cal,hs,endheader,hostp,fname,start,nread,ncal,nhs);
     else      mustread_fp_d(s,rejects,cal,hs,endheader,hostp,fname,start,nread,ncal,nhs);
  }
  else if((ifdtype)&&(!strcmp(Dtype,"fp"))){
     if(nb==4) mustread_fp_s(s,rejects,cal,hs,endheader,hostp,fname,start,nread,ncal,nhs);
     else      mustread_fp_d(s,rejects,cal,hs,endheader,hostp,fname,start,nread,ncal,nhs);
  }

  else if((ifdtype)&&(!strcmp(Dtype,"8u"))){
     mustread_8u(s,rejects,cal,hs,endheader,hostp,fname,start,nread,ncal,nhs);
  }
  else if((ifdtype)&&(!strcmp(Dtype,"8s"))){
     mustread_8s(s,rejects,cal,hs,endheader,hostp,fname,start,nread,ncal,nhs);
  }

  else if((ifdtype)&&(!strcmp(Dtype,"16u"))){
     mustread_16u(s,rejects,cal,hs,endheader,hostp,fname,start,nread,ncal,nhs);
  }
  else if((ifdtype)&&(!strcmp(Dtype,"uint"))){
     mustread_16u(s,rejects,cal,hs,endheader,hostp,fname,start,nread,ncal,nhs);
  }
  else if((ifdtype)&&(!strcmp(Dtype,"16s"))){
     mustread_16s(s,rejects,cal,hs,endheader,hostp,fname,start,nread,ncal,nhs);
  }

  else if((ifdtype)&&(!strcmp(Dtype,"24u"))){
     mustread_24u(s,rejects,cal,hs,endheader,hostp,fname,start,nread,ncal,nhs);
  }
  else if((ifdtype)&&(!strcmp(Dtype,"24s"))){
     mustread_24s(s,rejects,cal,hs,endheader,hostp,fname,start,nread,ncal,nhs);
  }

  else if((ifdtype)&&(!strcmp(Dtype,"32u"))){
     mustread_32u(s,rejects,cal,hs,endheader,hostp,fname,start,nread,ncal,nhs);
  }
  else if((ifdtype)&&(!strcmp(Dtype,"32s"))){
     mustread_32s(s,rejects,cal,hs,endheader,hostp,fname,start,nread,ncal,nhs);
  }

  //=========================================================================

  else if(nb==1){
     mustread_8u(s,rejects,cal,hs,endheader,hostp,fname,start,nread,ncal,nhs);
  }
  else if(nb==2){
     mustread_16s(s,rejects,cal,hs,endheader,hostp,fname,start,nread,ncal,nhs);
  }
  else if(nb==3){
     mustread_24u(s,rejects,cal,hs,endheader,hostp,fname,start,nread,ncal,nhs);
  }
  else if(nb==4){
     mustread_32s(s,rejects,cal,hs,endheader,hostp,fname,start,nread,ncal,nhs);
  }
  else if(nb==6){
     mustread_48u(s,rejects,cal,hs,endheader,hostp,fname,start,nread,ncal,nhs);
  }
  else{
    printm("Unrecognized must file format.\n");
    dostop(); return;
  }

  s->t1     = t1;
  s->dt     = dt;
  s->type   = 0;
  s->t1skew = t1skew;

  Result(dosignal,s); /*h#=(signal:s)*/
  if (s->np == 0){
    if(Readcheck){
      printm("Unsuccessful read - the resulting signal is empty.\n");
      dostop();
    }
    return;
  }

}


