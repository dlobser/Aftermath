/***************************************
 Copyright 2015, by Greg Lobser as an
 unpublished work. All rights reserved.
 ***************************************/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#include "global.h"
#include "am.h"
#include "ClassString.h"
#include "ClassInt.h"
#include "ClassReal.h"
//#include "ClassComplex.h"
#include "ClassRoot.h"
#include "lex.h"

#define special "=@!;{}()\\]`"

extern void FileStack();

int version1 =  5,
    version2 =  0,
    version3 =  3;

#define  connect ','

       CharP (*newline)();

extern CharP parse();
extern CharP knewline();
extern CharP fnewline();

Long linecount;

int nb=0;

char in(char c, CharP t)
{ while((*t)&&(c != *t)) t++;
  return(*t);
}

CharP parse(CharP *s,CharP c)
{ char w[KSTR],w1[KSTR];
  CharP pw;
  
  pw   = w;
  w[0] = '\0';
  
  (*s)--;

  while (in(*(++(*s)),c));

  if(in(**s,special)){
    w[0] = **s;
    w[1] = '\0';
    (*s)++;
    return(w);
  }

  if (*(*s)=='"') { 
                  while ((*(*s))&&(*(*s+1)!='"')) *pw++ = *(*s)++ ;
                  *pw++ = *(*s)++;
                  (*s)++; 
                  }
  else if (*(*s)=='\'') { 
                  while ((*(*s))&&(*(*s+1)!='\'')) *pw++ = *(*s)++ ;
                  *pw++ = *(*s)++;
                  (*s)++; 
                  *w = '"'; 
                  }
  else{
            while ((*(*s))&&(!in(*(*s),c))&&(!in(*(*s),special))){
                        *pw++ = *(*s)++ ;
                  }
      }
  *pw = nul;

  if (((**s)==connect)&&(!ifparen)){
     **s=' '; 
     if(isalpha(*(*s+1))) reading=2; 
     else{
        printa("Syntax error - misplaced comma!");
        dostop();
     }
     strcpy(w1,"<");
     strcat(w1,w);
     strcpy(w,w1);
  }
printf("w = (%s)\n",w);
  return(w);
}

CharP fnewline()
{ static char s[KSTR];
  char fname[KSTR],card[KSTR];
  CharP ps,s2;
  unsigned char  c;
  Long  i;
  int  k;
  char st[KSTR];

  linecount++;
  k = EOF;
  do{ 
     ps = s-1;
     while ((c = *(++ps) = k = getc(datfil)), (c!=13)&&(c!=10)&&(c<128)); 
     if (k==EOF) FileStack(0,NULL);
  } while((k==(EOF))&&(datfil!=NULL));
  
  *ps = nul;
  if (k==EOF){
    if(datfil){ fclose(datfil); datfil=NULL; }
     linecount=0;
     if (amargi<(amargc-1)){
        amargi++;

        if (!strcmp(amargv[amargi],"stdin")){
           fgets(s,KSTR,stdin); push(dostr,s);
           lexExecString("STARTPIPE");
           while(fgets(s,KSTR,stdin)!=NULL){
              push(dostr,s);
              lexExecString("DOPIPE");
           }
           lexExecString("ENDPIPE");
           exit(0);
        }

/*      strcpy(fname,"./");  */
        strcpy(fname,"");

        strcat(fname,amargv[amargi]);

        strcpy(card,":");
        strcat(card,fname);
        if(!lookup(card,names)){
           FileStack(1,fname);
           if (datfil==NULL){
              sprintf(s,"File %s not found!\n",fname);
              printa(s);
              newline = knewline;
           }
           else{
              newline = fnewline;
              install(card,&names);
              if(!background){
                 if(!Debug){
                    printf("Interpreting \"");
                    for(i=1; i<filesp; i++) printf(".");
                    printf("%s\"\n",fname);
		 }
              }
           }
        }
     }
     else{
         newline = knewline;
     }
  }
  return(s);
}

Int number(w)
CharP w;
{ Long k;
  double x;
  CharP x1,x2;
  //  struct complex y;
  int ifint,ifreal;

  ifint = ifreal = 0;

  if (strchr(w,'.')==NULL){
          if (sscanf(w,"%ld",&k)>0) ifint  = 1;
  }
  else if (sscanf(w,"%lf",&x)>0) ifreal = 1;

  if((ifint||ifreal)&&strchr(w,':')){
     Resultps(dostr,w);
     return(1);
  }
  else if (ifint){
      Resultpi(doint,&k); 
      return(1); 
  }
  else if (ifreal){
      Resultpr(doreal,&x);
      return(1);
  } 
  return(0);
}
