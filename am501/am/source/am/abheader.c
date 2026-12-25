/***************************************
 Copyright 2015, by Greg Lobser as an
 unpublished work. All rights reserved.
 ***************************************/

#include <stdio.h>
#include <string.h>
#include <fcntl.h>
#include <ctype.h>
#include <math.h>
#include "abheader.h"
#include "global.h"
#include "error.h"
#include "amtypes.h"

extern char units[];

int Find(sp,s2)
CharP sp,s2;
{ int len;
  len = strlen(s2);
  while(strncmp(sp,s2,len)){
     sp++;
     if (*sp == '\0') return(0);
     while(*sp != *s2){
        sp++;
        if (*sp == '\0') return(0);
     }
  }
  return(1);
}

CharP value(s1,s2,del)
CharP s1,s2;
char  del;
{ static char str[KSTR];
  CharP  sp,sps;
  int    len;

  len = strlen(s2);

  sp = s1;

  while(strncmp(sp,s2,len)){
     sp++;
     if (*sp == '\0') return(NULL);
     while(*sp != *s2){
        sp++;
        if (*sp == '\0') return(NULL);
     }
  }
  sp += len;

  sps = str;
  while(*sp == del) sp++;
  while(*sp != del){
     *sps++ = *sp++;
  }
  *sps = '\0';
  return(str);
}

int getI(key,header,x)
CharP key,header;
LongP x;
{ CharP sp;
  if(sp=value(header,key,' ')){
     sscanf(sp,"%ld",x);
     return(0);
  }else return(1);
}

int getX(key,header,x)
CharP key,header;
LongP x;
{ CharP sp;
  if(sp=value(header,key,' ')){
     sscanf(sp,"0x%lx",x);
     return(0);
  }else return(1);
}

int getR(key,header,x)
CharP   key,header;
DoubleP x;
{ CharP sp;
  if(sp=value(header,key,' ')){
     sscanf(sp,"%le",x);
     return(0);
  }else return(1);
}

int getS(key,header,x)
CharP key,header;
CharP x;
{ CharP sp,sp1,sp2;
  int   n,ncat;
  n = strlen(x);
  ncat = KSTR-n-2;
  if(sp=value(header,key,'\"')){                            /* was '"\n' */
     sp1 = sp;
     while(((*sp1==' ')||(*sp1=='\"'))&&(*sp1!='\0')) sp1++;
     sp2 = sp1+strlen(sp1)-1;
     while(((*sp2==' ')||(*sp2=='\"'))&&(sp2>sp1   )) sp2--;
     sp2++;
     *sp2 = '\0';
     strncpy(x,sp1,ncat-1); 
     return(0);
  }else return(1);
}

int getSW(key,header,x)
CharP key,header,x;
{ CharP sp;
  if(sp=value(header,key,' ')){
     sscanf(sp,"%s",x);
     return(0);
  }else return(1);
}

void printHeader(ah)
Aheader *ah;
{
  printf("dtype = %s\n"  ,ah->dtype      );
  printf("t1n2lk = %le\n",ah->t1n2lk     );
  printf("t1irig = %s\n" ,ah->t1irig     );
  printf("mask   = %d\n" ,ah->mask       );
  printf("bshift = %d\n" ,ah->bshift     );
  printf("type   = %d\n" ,ah->type       );
  printf("nb     = %d\n" ,ah->nb         );
  printf("np     = %ld\n",ah->np         );
  printf("dt     = %le\n",ah->dt         );
  printf("t1     = %le\n",ah->t1         );
  printf("t1skew = %le\n",ah->t1skew     );
  printf("ncal   = %d\n" ,ah->ncal       );
  printf("cal[0] = %le\n",ah->cal[0]     );
  printf("cal[1] = %le\n",ah->cal[1]     );
  printf("cal[2] = %le\n",ah->cal[2]     );
  printf("cal[3] = %le\n",ah->cal[3]     );
  printf("cal[4] = %le\n",ah->cal[4]     );
  printf("cal[5] = %le\n",ah->cal[5]     );
  printf("tag    = %s\n" ,ah->tag        );
  printf("data1  = %ld\n",(long)(ah->data1)      );
}

void Strcat(s1,s2)
char *s1,*s2;
{ int n,len;

  len = strlen(s1);
  if(len>255) s1[255] = 0;
  n = 255 - strlen(s1);
  strncat(s1,s2,n);
  strcat (s1,"\\");
  s1[255] = 0;
}

void getAheader(ah,fin)
Aheader *ah;
FILE    *fin;
{ CharP  cardp,hp,sp;
  char   card[KSTR];
  char   header[10000];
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
  hp    = header;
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
           if(isspace(c)){if(addspace){*hp++ = ' ';count++;addspace=0;}}
           else                       {*hp++ =  c ;count++;addspace=1;}
        }
     }
     *hp++ = '\n';
     *hp   = '\0';
  }

  ah->data1 = (double*)ftell(fin);

  if(!getI ("\ntype = " ,header,&ahI)) ah->type   = ahI;
  if(!getI ("nbytes = " ,header,&ahI)) ah->nb     = ahI;
  if(!getI ("np = "     ,header,&ahI)) ah->np     = ahI;
  if(!getX ("mask = "   ,header,&ahI)) ah->mask   = ahI;
  if(!getI ("bshift = " ,header,&ahI)) ah->bshift = ahI;
  if(!getR ("dt = "     ,header,&ahR)) ah->dt     = ahR;
  if(!getR ("t1n2lk = " ,header,&ahR)) ah->t1n2lk = ahR;
  if(!getR ("t1skew = " ,header,&ahR)) ah->t1skew = ahR;
  if(!getSW("dtype = "  ,header, ahS)) strcpy(ah->dtype ,ahS);
  if(!getSW("t1irig = " ,header, ahS)) strcpy(ah->t1irig,ahS);
  if(!getS ("tag0 = "   ,header, ahS)) Strcat(ah->tag   ,ahS);
  if(!getS ("tag1 = "   ,header, ahS)) Strcat(ah->tag   ,ahS);
  if(!getS ("tag2 = "   ,header, ahS)) Strcat(ah->tag   ,ahS);
  if(!getS ("tag3 = "   ,header, ahS)) Strcat(ah->tag   ,ahS);
  if(!getS ("tag4 = "   ,header, ahS)) Strcat(ah->tag   ,ahS);
  if(!getS ("tag5 = "   ,header, ahS)) Strcat(ah->tag   ,ahS);
  if(!getS ("tag6 = "   ,header, ahS)) Strcat(ah->tag   ,ahS);
  if(!getS ("tag7 = "   ,header, ahS)) Strcat(ah->tag   ,ahS);
  if(!getS ("tag8 = "   ,header, ahS)) Strcat(ah->tag   ,ahS);
  if(!getS ("tag9 = "   ,header, ahS)) Strcat(ah->tag   ,ahS);
  if(!getS ("tag10 = "  ,header, ahS)) Strcat(ah->tag   ,ahS);
  if(!getS ("tag11 = "  ,header, ahS)) Strcat(ah->tag   ,ahS);
  if(!getS ("tag12 = "  ,header, ahS)) Strcat(ah->tag   ,ahS);
  if(!getS ("tag13 = "  ,header, ahS)) Strcat(ah->tag   ,ahS);
  if(!getS ("tag14 = "  ,header, ahS)) Strcat(ah->tag   ,ahS);
  if(!getS ("tag15 = "  ,header, ahS)) Strcat(ah->tag   ,ahS);
  if(!getS ("tag16 = "  ,header, ahS)) Strcat(ah->tag   ,ahS);
  if(!getS ("tag17 = "  ,header, ahS)) Strcat(ah->tag   ,ahS);
  if(!getS ("tag18 = "  ,header, ahS)) Strcat(ah->tag   ,ahS);
  if(!getS ("tag19 = "  ,header, ahS)) Strcat(ah->tag   ,ahS);

  if(getR("t1 = ",header,&(ah->t1))){
     if(getSW("t1irig = ",header,s)) ah->t1 = 0.0;
     else{
        sscanf(s,"%d:%d:%lf",&h,&m,&sec);
        ah->t1 = sec + (60.*m) + (3600.*h);
     }
  }

  ncalv=0;
  for(i=0; i<6; i++){
     sprintf(s,"V%ld = ",i);
     if(getR(s,header,&V[i])) break; else ncalv++;
  }
  if(ncalv<2){
     ncalv=2;
     V[0] = 0.0;
     V[1] = 1.0;
  }

  ncalp=0;
  for(i=0; i<6; i++){
     sprintf(s,"P%ld = ",i);
     if(getR(s,header,&P[i])) break; else ncalp++;
  }
  if(ncalp<2){
     ncalp=2;
     P[0] = 0.0;
     P[1] = 1.0;
  }

  ncali=0;
  for(i=0; i<6; i++){
     sprintf(s,"I%ld = ",i);
     if(getR(s,header,&I[i])) break; else ncali++;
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

