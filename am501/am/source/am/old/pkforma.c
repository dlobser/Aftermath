/***************************************
 Copyright 2015, by Greg Lobser as an
 unpublished work. All rights reserved.
 ***************************************/

#include <stdio.h>
#include <math.h>
#include <string.h>
#include <sys/stat.h>
#include "pkforma.h"
#include <time.h>

#define True 1
#define False 0
#define MLINE 52
#define MTAPWRTDTAPE 150

void PKformaInitFirst (h)
FirstH *h;
{
  strncpy(h->runno,"DENS        ",8);
  h->nextrec = 0;
  h->Mrec    = 0;
  h->Mwrd    = 0;
  h->Wrec    = 0;
  h->Wwrd    = 0;
  h->dummy8  = 0;
  h->nmat    = 0;
  h->dummy10 = 0;
  h->dummy11 = 0;
  h->dummy12 = 0;
  h->dummy13 = 0;
  h->dummy14 = 0;
  h->dummy15 = 0;
  h->dummy16 = 0;
} 

void PKformaInit (h)
Header *h;
{
  strncpy(h->runno,"         ",8);
  strncpy(h->name, "         ",8);
  strncpy(h->date, "         ",8);
  strncpy(h->time, "         ",8);

  h->nr     = 0;
  h->nc     = 0;
  h->nfrec  = 0;
  h->nfwrd  = 0;
  h->type   = 0;
  h->matno  = 0;
  h->dummy1 = 0;
  h->dummy2 = 0;
}

void PKformatime (cltime,date,bufsize)
CharP cltime;
CharP date  ;
int   bufsize;
{
  int     im       ;
  time_t  n        ;
  struct  tm *tmstr;

static CharP month[] = {"JA" ,"FE" ,"MR" ,"AP" ,"MY" ,"JN" ,
                        "JL" ,"AU" ,"SE" ,"OC" ,"NO" ,"DE" };

     n     = time(0 )      ;
     tmstr = localtime (&n);

     strftime (cltime,bufsize,"%I:%M:%S",tmstr)     ;
     strftime (date,  bufsize,"%d%m%y  ",tmstr)       ;

     strncpy (date+2,month[tmstr->tm_mon],2);
}

int PK_utape(a,file)
Rmat *a   ;
File *file;
{
  DoubleP dp,dr,drfree                    ;
  int    i,j,k,l,m,istr,jstr              ;
  int    found = 0                        ;
  Long   nextrec,nword,nleft              ;
  Long   nr,nc,nread,nsys,nmat,nfrec,nfwrd;
  Long   hposition,mposition,checkpos     ;
  Long   nbytes,type                      ;
  char   runno[9],name[9]                 ;
  FILE  *nfile                            ;
  FirstH header1     ;
  Header header[KHPR];

  int     new;
  double  eps;
  Long    nra,nca,typea,imat;
  DoubleP dpa;
  char    cltime[9],date[9]              ;

/*** Test file strct to be dense
******************************************/

  nfile = file->fptr;
  new   = file->new;

  if( strncmp(file->type,"FORMA",5) != 0 ) {
     printf("\n*** Error: File is not random access \n");
     return (0);
  }
  if ((a->type!=3)&&(a->type!=1)){
     printf ("\n*** Error: Utape requires matrix type 3 or 1 (real)\n");
     return (0);
  }
  
/*** Set file position to the beginning
****************************************/

  hposition = 0;
  checkpos  = 0;

  fseek(nfile,hposition,0);

  k = fread(&header1,KHPR, 1,nfile);

  nmat = header1.nmat;
  if(k==0){
     PK_wtape(a,file);
     return(1);
  }
  k = 0;

/***  Find header and matrix position
 *************************************/

  fseek(nfile,hposition,0);
  fread( header ,KHPR,KHPR,nfile);

  strncpy(runno,a->runno,8);
  strncpy(name, a->name, 8);


/*** Search for run number and matrix name
*******************************************/

  for (i=0;i<nmat&&(!found);i++) {

     k++;
     if ( k == KHPR ) {
        k = 0;
        nextrec = header[KHPR-1].dummy2 - 1;
        hposition = KBPRW*(KRWPR*nextrec);
        fseek (nfile,hposition,0);
        fread( header ,KHPR,KHPR,nfile);
     }
     found  = !strncmp(runno,header[k].runno,6);
     found &= !strncmp(name, header[k].name, 6);
  }

  if(!found) {
     PK_wtape(a,file);
     return (1);
  }

/*#########################*
 * Update matrix data      *
 *#########################*/

  nfrec = header[k].nfrec - 1;
  nfwrd = header[k].nfwrd - 1;
  type  = header[k].type;
  nr    = header[k].dummy1;
  nc    =  nr&0x0000ffff;
  nr    = ((nr&0xffff0000)>>16)&0xffff;

  nra   = a->nr;
  nca   = a->nc;

  if((nr*nc)<(nra*nca)){
     strncpy(header[k].runno,"---     ",8);
     strncpy(header[k].name ,"---     ",8);
/*
     PKformatime(cltime,date,9);
     strncpy(header[k].time,cltime,8);
     strncpy(header[k].date,date  ,8);
*/
     fseek(nfile,hposition,0);
     fwrite(header,KHPR,KHPR,nfile);
     if(PK_wtape(a,file)) return(1); else return(0);
  }

/********************
 Initialize variables
 ********************/

  typea = a->type;
  dpa   = a->mat ;
  eps   = 1.0e-10;

  fseek(nfile,hposition,0);

/*************************
 Test for symmetric matrix
 *************************/

  if ( nra == nca ) {
     typea = 1;
     for (i=0;i<nra;i++) {
        for (j=0;j<nca;j++) {
           if ( fabs(*pkmptr(dpa,i,j,nra)-*pkmptr(dpa,j,i,nra)) > 
                fabs(eps*(*pkmptr(dpa,i,j,nra))) ) {
              i    = nra;
              typea = 3;
              break;
           }
        }
     }
  }
  else {
     typea = 3   ;
  }

  a->type = typea;
  nread   = nra*nca;
  dpa     = a->mat;
   
  strncpy(header[k].runno,a->runno,8);
  strncpy(header[k].name ,a->name ,8);
  if(strncmp(a->time,"new",3)==0){
     PKformatime(cltime,date,9);
     strncpy(header[k].time,cltime,8);
     strncpy(header[k].date,date  ,8);
  }
  else{
     strncpy(header[k].time,a->time,8);
     strncpy(header[k].date,a->date,8);
  }
  header[k].nr   = nra;
  header[k].nc   = nca;
  header[k].type = typea;
  fseek(nfile,hposition,0);
  fwrite(header,KHPR,KHPR,nfile);

/*******************
 Set matrix position
 *******************/

  mposition = KBPRW*( (KRWPR*nfrec)+nfwrd );
  fseek(nfile,mposition,0);
  if ( mposition < hposition )  checkpos = 1;

  if ( type==3 ) {
     nword = nread;
     if ( checkpos ) {
        nword = (hposition-mposition)/KBPRW;
        if ( nword > nread ) nword = nread;
        nbytes = fwrite(dpa,KBPRW,nword,nfile);
        if ( nword < nread ) {
           mposition = hposition + KBPRW*KRWPR;
           fseek(nfile,mposition,0);
           nleft = nread - nword;
           nbytes = fwrite(dpa+nword,KBPRW,nleft,nfile);
        }
     }
     else {
        nbytes = fwrite(dpa,KBPRW,nread,nfile);
     }
  }
  else if ( type==1 ) {

     nsys = 0;
     for (i=0;i<nc;i++) {
        nsys += (nr-i);
     }
     drfree = dr = (double *) malloc(nsys*sizeof(double));

     for (j=0;j<nc;j++) {
        for (i=j;i<nr;i++) {
           *dr = *(dpa+i); dr++;
        }
        dpa += nr;
     }
     nword = nsys;
     if(checkpos){
        nword = (hposition-mposition)/KBPRW;
        if(nword>nsys) nword = nsys;
        nbytes = fwrite(drfree,KBPRW,nword,nfile);
        if(nword<nsys){
           mposition = hposition + KBPRW*KRWPR;
           fseek(nfile,mposition,0);
           nleft = nsys - nword;
           nbytes = fwrite(drfree+nword,KBPRW,nleft,nfile);
        }
     }
     else{
        nbytes = fwrite(drfree,KBPRW,nsys,nfile);
     }
     free (drfree);
  }

  file->new = 0;
  fflush(nfile);
}

int PK_rtape(a,file,hpos,mpos)
Rmat *a   ;
File *file;
Long  hpos, mpos;
{
  DoubleP dp,dr,drfree                  ;
  int    i,j,k,l,m,istr,jstr              ;
  int    found = 0                        ;
  Long   nextrec,nword,nleft              ;
  Long   nr,nc,nread,nsys,nmat,nfrec,nfwrd;
  Long   hposition,mposition,checkpos     ;
  Long   nbytes,type                      ;
  char   runno[9],name[9]                 ;
  FILE  *nfile                            ;
  FirstH header1     ;
  Header header[KHPR];

/*** Test file strct to be dense
******************************************/


  nfile = file->fptr;

  if( strncmp(file->type,"FORMA",5) != 0 ) {
     printf("\n*** Error: File is not random access \n");
     return (0);
  }
  if ( file->new == 1 ) {
     printf ("\n*** Error : Cannot read from a new Forma file");
     return (0);
  }
  
/*** Free up memory if reusing the matrix
******************************************/
/*
  if( a->mat != NULL ) {
     free(a->mat);
  }
*/
/*** Set file position to the beginning
****************************************/

  hposition = 0;
  checkpos  = 0;

  fseek(nfile,hposition,0);

  fread(&header1,KHPR, 1,nfile);

  k = 0;
  nmat = header1.nmat;

/***  Find header and matrix position
 *************************************/

  if ( hpos >= 0 ) {

    hposition = hpos;
    fseek (nfile,hposition,0);
    fread( header ,KHPR,KHPR,nfile);
    k = mpos;

  }
  else if(mpos>=0){
    fseek(nfile,hposition,0);
    fread( header ,KHPR,KHPR,nfile);

    strncpy(runno,a->runno,8);
    strncpy(name, a->name, 8);

    for (i=0; i<mpos; i++) {

       k++;
       if ( k == KHPR ) {
          k = 0;
          nextrec = header[KHPR-1].dummy2 - 1;
          hposition = KBPRW*(KRWPR*nextrec);
          fseek (nfile,hposition,0);
          fread( header ,KHPR,KHPR,nfile);
       }
       found  = !strncmp(runno,header[k].runno,6);
       found &= !strncmp(name, header[k].name, 6);
    }
    strncpy(runno,header[k].runno,6);
    strncpy(name ,header[k].name ,6);
    strncpy(a->runno,runno,6);
    strncpy(a->name ,name ,6);

  }
  else{

    fseek(nfile,hposition,0);
    fread( header ,KHPR,KHPR,nfile);

    strncpy(runno,a->runno,8);
    strncpy(name, a->name, 8);


/*** Search for run number and matrix name
*******************************************/

    for (i=0;i<nmat&&(!found);i++) {

       k++;
       if ( k == KHPR ) {
          k = 0;
          nextrec = header[KHPR-1].dummy2 - 1;
          hposition = KBPRW*(KRWPR*nextrec);
          fseek (nfile,hposition,0);
          fread( header ,KHPR,KHPR,nfile);
       }
       found  = !strncmp(runno,header[k].runno,6);
       found &= !strncmp(name, header[k].name, 6);
    }

    if(!found) {
       printf("\n**Error: Unable to locate runno = %s  mname = %s\n",runno,name);
       return (0);
    }
  }

/***************************
 *  Read in matrix data
 ***************************/

  nfrec = header[k].nfrec - 1;
  nfwrd = header[k].nfwrd - 1;
  type  = header[k].type;
  nr    = header[k].nr;
  nc    = header[k].nc;

/*** Test for column truncation
********************************/
  if( type==3 ) {
     if ( a->nc < 0 ) {
        if ( -(a->nc) < nc ) {
           printf("\n*** Info : Number of columns have been truncated to %ld from %ld\n",
                  -(a->nc),nc);
           nc = -(a->nc);
        }
     }
     else if((nr*nc)>(a->nc)){
        nc = (a->nc)/nr;
     }
  }
  nread = nr*nc;
/*
  a->mat = dp = (double *) malloc(nread*sizeof(double));
*/
  dp = a->mat;
   
/*** Set matrix position
*************************/

  mposition = KBPRW*( (KRWPR*nfrec)+nfwrd );
  fseek(nfile,mposition,0);
  if ( mposition < hposition )  checkpos = 1;


  if ( type==3 ) {

     nword = nread;
     if ( checkpos ) {
        nword = (hposition-mposition)/KBPRW;
        if ( nword > nread ) nword = nread;
        nbytes = fread(dp,KBPRW,nword,nfile);
        if ( nword < nread ) {
           mposition = hposition + KBPRW*KRWPR;
           fseek(nfile,mposition,0);
           nleft = nread - nword;
           nbytes = fread(dp+nword,KBPRW,nleft,nfile);
        }
     }
     else {
        nbytes = fread(dp,KBPRW,nread,nfile);
     }

     a->nr = nr;
     a->nc = nc;
     a->type = type;
     strncpy(a->runno, header[k].runno, 8); a->runno[8] = '\0';
     strncpy(a->name,  header[k].name,  8); a->name[8]  = '\0';
     strncpy(a->date,  header[k].date,  8); a->date[8]  = '\0';
     strncpy(a->time,  header[k].time,  8); a->time[8]  = '\0';
  }
  else if ( type==1 ) {

     nsys = 0;
     for (i=0;i<nc;i++) {
        nsys += (nr-i);
     }
     drfree = dr = (double *) malloc(nsys*sizeof(double));

     nword = nsys;
     if ( checkpos ) {
        nword = (hposition-mposition)/KBPRW;
        if ( nword > nsys ) nword = nsys;
        nbytes = fread(dr,KBPRW,nword,nfile);
        if ( nword < nsys ) {
           mposition = hposition + KBPRW*KRWPR;
           fseek(nfile,mposition,0);
           nleft = nsys - nword;
           nbytes = fread(dr+nword,KBPRW,nleft,nfile);
        }
     }
     else {
        nbytes = fread(dr,KBPRW,nsys,nfile);
     }

     for (j=0;j<nc;j++) {
        for (i=j;i<nr;i++) {
           *(dp+i) = *dr; dr++;
        }
        dp += nr;
     }
     free (drfree);

     for (i=0;i<nr;i++) {
        for (j=i;j<nc;j++) {
           *pkmptr(a->mat,i,j,nr) = *pkmptr(a->mat,j,i,nr);
        }
     }

     a->nr = nr;
     a->nc = nc;
     a->type = type;
     strncpy(a->runno, header[k].runno, 8); a->runno[8] = '\0';
     strncpy(a->name,  header[k].name,  8); a->name[8]  = '\0';
     strncpy(a->date,  header[k].date,  8); a->date[8]  = '\0';
     strncpy(a->time,  header[k].time,  8); a->time[8]  = '\0';
  }
  else {
/*
     printf("\n*** Error : Using wrong randio routine to read matrix type %d\n",type);
*/
     free (dr);
     return (0);
  }
  return(1);
}

int PK_ltape(file)
File  *file;
{
  int    i,j,l,m                                  ;
  int    found = 0,k=0                            ;
  Long   nextrec                                  ;
  Long   nr,nc,nb,nread,hposition,nmat,nfrec,nfwrd;
  Long   nbytes,type                              ;
  char   runno[8],name[8], ctype[7]               ;
  FILE  *nfile                                    ;
  FirstH header1     ;
  Header header[KHPR];

/*** Test file strct to be dense
******************************************/

  nfile = file->fptr;

  if( strncmp(file->type,"FORMA",5) != 0 ) {
     printf("\n*** Error: File is not random access \n");
     return (0);
  }
  if ( file->new == 1 ) {
     printf ("\n*** Error : Cannot read from a new Forma file");
     return (0);
  }
  
/*** Set file position to the beginning
****************************************/

  hposition = 0;

  fseek(nfile,hposition,0);

  fread(&header1,KHPR, 1,nfile);

  fseek(nfile,hposition,0);
  fread( header ,KHPR,KHPR,nfile);

/*** Display forma file to stdout 
***********************************/

  nmat = header1.nmat;

  printf("\n");
  printf(" #   Runno   Mname    nr    nc    Date    Time     T\n");
  printf("--- ------  ------  ----  ----  ------  --------  --\n");

  for (i=0;i<nmat;i++) {

     k++;
     if ( k == KHPR ) {
        k = 0;
        nextrec = header[KHPR-1].dummy2 - 1;
        hposition = KBPRW*(KRWPR*nextrec);
        fseek (nfile,hposition,0);
        fread( header ,KHPR,KHPR,nfile);
     }

     if ( header[k].type == 1 ) {
       strcpy(ctype,"  REAL");
     }
     else if ( header[k].type == 3 ) {
       strcpy(ctype,"  RSYM");
     }
     else if ( header[k].type == 4 ) {
       strcpy(ctype,"   INT");
     }
     else {
       strcpy(ctype,"  CHAR");
     }
     printf("%3d %.6s",i+1,header[k].runno);
     printf("  %.6s"      ,header[k].name);
     printf("  %4ld"      ,header[k].nr);
     printf("  %4ld"      ,header[k].nc);
     printf("  %.6s"      ,header[k].date);
     printf("  %.8s"      ,header[k].time);
     printf("  %.6s\n"    ,ctype);
  }
  printf("----------------------------------------------------\n");

  return(1);
}

int PK_wtape(a,file)
Rmat *a   ;
File *file;
{
  DoubleP dp,dr,drfree,Lbuff             ;
  double  eps                            ;
  int     i,j,k,found,new                ;
  Long    nr,nc,nrc,np,nread,nmat,nfrec,nfwrd;
  Long    currentrec,nbytes,type         ;
  char    runno[9],name[9]               ;
  int     nword  ,Add                    ;
  Long    imat,nsys,checkpos,nleft       ;
  Long    hposition,mposition,eposition  ;
  Long    Mrec,Mwrd,Wrec,Wwrd,nextrec    ;
  char    cltime[9],date[9]              ;
  FILE   *nfile                          ;
  FirstH  header1     ;
  Header  header[KHPR];
  int     inum;

/*** Test file strct to be dense
******************************************/


  nfile = file->fptr;
  new   = file->new ;

  if( strncmp(file->type,"FORMA",5) != 0 ) {
     printf("\n*** Error: File is not random access \n");
     return (0);
  }

  if ( a->mat == NULL ) {
     printf ("\n*** Error: Matrix pointer is NULL ");
     return (0);
  }

  if ( a->type != 3 && a->type != 1 ) {
     printf ("\n*** Error: Rtape requires matrix type 3(REAL)");
     return (0);
  }
  
/*** Initialize variables
******************************************/

  nr    = a->nr  ;
  nc    = a->nc  ;
  type  = a->type;
  dp    = a->mat ;
  hposition = 0  ;
  checkpos  = 0  ;
  k         = 0  ;
  eps       = 1.0e-10;

  fseek(nfile,hposition,0);

/*** Test for symmetric matrix
*******************************/

  if ( nr == nc ) {
     type = 1;
     for (i=0;i<nr;i++) {
        for (j=0;j<nc;j++) {
           if ( fabs(*pkmptr(dp,i,j,nr)-*pkmptr(dp,j,i,nr)) > 
                fabs(eps*(*pkmptr(dp,i,j,nr))) ) {
              i    = nr;
              type = 3;
              break;
           }
        }
     }
  }
  else {
     type    = 3   ;
  }
  a->type = type;

/*** Read the First header and the current header
*************************************************/

  if (new) {

     PKformaInitFirst(&header1);

     for(i=0; i<KHPR; i++) {
        PKformaInit(&(header[i]));
     }
     nmat  = 1;
     imat  = 1;
     nfrec = 1;
     nfwrd = 0;
     header1.nmat = nmat;
  }
  else {

     inum = fread(&header1,KHPR, 1,nfile);
     imat = header1.nmat + 1;
     nmat = header1.nmat;

     fseek(nfile,hposition,0);
     inum = fread( header ,KHPR,KHPR,nfile);
     nextrec = header[KHPR-1].dummy2 - 1;

     while ( nextrec > 0 ) {

        imat -= KHPR;
        hposition = KBPRW*(KRWPR*nextrec);
        currentrec = nextrec;
        fseek (nfile,hposition,0);
        fread( header ,KHPR,KHPR,nfile);
        nextrec = header[KHPR-1].dummy2 - 1;
     }

     if ( nmat < (KHPR-1) ) {

        imat = nmat + 1;
     }
     else if ( imat >= KHPR ) {

        header[KHPR-1].dummy2 = header1.nextrec;
        fseek (nfile,hposition,0);
        fwrite ( header ,KHPR,KHPR,nfile);
        nextrec = header1.nextrec - 1;
        header1.nextrec += 1;
        hposition = KBPRW*(KRWPR*nextrec);
        fseek (nfile,hposition,0);
        imat -= KHPR;
        for(i=0; i<KHPR; i++) {
           PKformaInit(&(header[i]));
        }
     }

     ++nmat;
     Wrec = header1.Wrec;
     Wwrd = header1.Wwrd;

     if ( Wwrd >= KRWPR ) {
        nfrec = header1.nextrec - 1;
        header1.nextrec += 1       ;
        nfwrd = 0                  ;
     }
     else {
        nfrec = Wrec - 1;
        nfwrd = Wwrd    ;
     }
  }

  if(nfrec==currentrec) nfrec++;

  header1.Mrec = nfrec + 1;
  header1.Mwrd = nfwrd + 1;

/*** Fill header with matrix info
**********************************/

  strncpy (header[imat].runno,a->runno,8);
  strncpy (header[imat].name, a->name ,8);

  if ( strncmp (a->time,"new",3) == 0 ) {

     PKformatime (cltime,date,9);
     strncpy (header[imat].time, cltime,    8);
     strncpy (header[imat].date, date,    8);
  }
  else {

     strncpy (header[imat].time, a->time, 8);
     strncpy (header[imat].date, a->date ,8);
  }

  nrc = ((nr&0xffff)<<16)|(nc&0xffff);
  header[imat].dummy1 = nrc;
  header[imat].nr     = nr       ;
  header[imat].nc     = nc       ;
  header[imat].nfrec  = nfrec + 1;
  header[imat].nfwrd  = nfwrd + 1;
  header[imat].type   = type     ;
  header[imat].matno  = nmat     ;

  fseek (nfile,hposition,0);
  fwrite ( header,KHPR,KHPR,nfile);

/*** Write matrix to file
**************************/

  mposition = KBPRW*( (KRWPR*nfrec) + nfwrd );
  fseek (nfile,mposition,0);
  if ( mposition < hposition ) checkpos = 1;

  nread = nr*nc;

  if ( type == 3 ) {

     nword = nread;
     if ( checkpos ) {
        nword = (hposition - mposition)/KBPRW;
        if ( nword > nread ) nword = nread;
        nbytes = fwrite (dp,KBPRW,nword,nfile);
        if ( nword < nread ) {
           mposition = hposition + KBPRW*KRWPR;
           fseek(nfile,mposition,0);
           nleft = nread - nword;
           nbytes = fwrite (dp+nword,KBPRW,nleft,nfile);
        }
     }
     else {
        nbytes = fwrite (dp,KBPRW,nread,nfile);
     }
  }
  else {

     nsys = 0;
     for (i=0;i<nc;i++) {
        nsys += (nr-i);
     }
     drfree = dr = (double *) malloc(nsys*sizeof(double));

     for (j=0;j<nc;j++) {
        for (i=j;i<nr;i++) {
           *dr = *(dp+i); dr++;
        }
        dp += nr;
     }

     nword = nsys;
     if ( checkpos ) {
        nword = (hposition-mposition)/KBPRW;
        if ( nword > nsys ) nword = nsys;
        nbytes = fwrite (drfree,KBPRW,nword,nfile);
        if ( nword < nsys ) {
           mposition = hposition + KBPRW*KRWPR;
           fseek(nfile,mposition,0);
           nleft = nsys - nword;
           nbytes = fwrite (drfree+nword,KBPRW,nleft,nfile);
        }
     }
     else {
        nbytes = fwrite (drfree,KBPRW,nsys,nfile);
     }
     free (drfree);
  }

/*** Find end matrix position
******************************/

  eposition = ftell(nfile);
  nword     = eposition/KBPRW - 1;
  Wrec = nword/KRWPR + 1;
  Wwrd = nword%KRWPR + 1;
  header1.nmat = nmat;
  header1.Wrec = Wrec;
  header1.Wwrd = Wwrd;
  header1.nextrec = Wrec + 1;

/*** Fill in the rest of matrix record
***************************************/

  if ( Wwrd < KRWPR ) {
     Add = KRWPR - Wwrd;
     Lbuff = (double *) malloc(Add*sizeof(double));
     for (i=0;i<Add;i++) *(Lbuff+i) = 0.0;
     fwrite(Lbuff,KBPRW,Add,nfile);
     free(Lbuff);
  }

/*** Write the first header to file with final info
****************************************************/

  hposition = 0;
  fseek (nfile,hposition,0);
  inum = fwrite(&header1,KHPR, 1,nfile);
  file->new = 0;
  fflush(nfile);

}


