#include <stdio.h>
#include <string.h>
#include "global.h"

#define DEBUG 0

int ifhelp(s)
char *s;
{
  if(DEBUG) fprintf(stderr,"ifhelp-in\n");
  while(*s != '\0') if((*s=='h')&&(*(s+1)=='#')) return(1); else s++;
  if(DEBUG) fprintf(stderr,"ifhelp-out\n");
  return(0);
}

void trailing(s)
char *s;
{ char *s2;
  int   n;
  if(DEBUG) fprintf(stderr,"trailing-in\n");

  s2 = s + strlen(s)-1;

  while((s2>s)&&(isspace(*s2))) s2--;

  if(s2-s > 1){
     if((*s2 == '/')&&(*(s2-1) == '*')){
        s2 -= 2;
        while((s2>s)&&(isspace(*s2))) s2--;
     }
  }
  *(s2+1) = '\0';
  if(DEBUG) fprintf(stderr,"trailing-out\n");
}

void parens(s)
char *s;
{ char *s2;
  int   n;
  if(DEBUG) fprintf(stderr,"parens-in\n");

  s2 = s + strlen(s)-1;

  while((s2>s)&&(*s2 != '(') ) s2--;

  *s2 = '\0';
  if(DEBUG) fprintf(stderr,"parens-out\n");
}

void Puts(s)
char *s;
{ char card[KSTR];
  
  if(DEBUG) fprintf(stderr,"Puts-in\n");
  card[0] = *s; card[1] = '\0';

  if(*(s+1) == ' ') strcat(card,s+2); else strcat(card,s+1);
  puts(card);
  if(DEBUG) fprintf(stderr,"Puts-out\n");
}

void varput(s,c,g)
char *s,c,*g;
{ char class[KSTR],var[KSTR],text[KSTR],*sp,*sc,*sv,*st;
  if(DEBUG) fprintf(stderr,"varput-in\n");

  sc = class;
  sv = var;
  st = text;

  sp  = s;
  *sc = '\0';
  *sv = '\0';
  *st = '\0';
  
  while((*sp != '(')&&(*sp != '\0'))  sp++; sp++;
  while((*sp == ' ')&&(*sp != '\0'))  sp++;
  while((*sp != ':')&&(*sp != '\0')){ if(*sp != ' ') *sc++ = *sp; sp++; } *sc = '\0'; sp++;
  while((*sp == ' ')&&(*sp != '\0'))  sp++;
  while((*sp != ')')&&(*sp != '\0')){ if(*sp != ' ') *sv++ = *sp; sp++; } *sv = '\0'; sp++;
  while((*sp == ' ')&&(*sp != '\0'))  sp++;
  while(               *sp != '\0' )  *st++ = *sp++;                      *st = '\0';
  printf("%c%s`%s`%s`%s\n",c,g,var,class,text);
  if(DEBUG) fprintf(stderr,"varput-out\n");
} 
  
void helpline(s)
char *s;
{ char card[KSTR],*s1,*s2;

  if(DEBUG) fprintf(stderr,"helpline-in s = (%s)\n",s);

  while(*s != '\0'){
     if((*s!='h')||(*(s+1)!='#')) s++;
     else{
        s+= 2;
        if(*s == 'i'){
           if(strchr("ABCDEFabcdef123456",*(s+1))){
              s1 = s+1;
              s2 = card;
              while(strchr("ABCDEFabcdef123456",*s1)) *s2++ = *s1++;
              *s2 = '\0';
              s = s1-1;
              varput(s+1,'I',card);
           }
           else{
              varput(s+1,'i',""); 
           }
        }
        else if(*s == 'o'){
           if(strchr("ABCDEFabcdef123456",*(s+1))){
              s1 = s+1;
              s2 = card;
              while(strchr("ABCDEFabcdef123456",*s1)) *s2++ = *s1++;
              *s2 = '\0';
              s = s1-1;
              varput(s+1,'O',card);
           }
           else{
              varput(s+1,'o',""); 
           }
        }
        else if(*s == '='){
           if(strchr("ABCDEFabcdef123456",*(s+1))){
              s1 = s+1;
              s2 = card;
              while(strchr("ABCDEFabcdef123456",*s1)) *s2++ = *s1++;
              *s2 = '\0';
              s = s1-1;
              varput(s+1,'E',card);
           }
           else{
              varput(s+1,'e',""); 
           }
        }
        else if(*s == 'f'){
           while( *s != 'v'  ) s++; 
           while(!isspace(*s)) s++; 
           while( isspace(*s)) s++;

           strcpy(card,"f ");
           strcat(card,s);
           trailing(card);
           parens(card);
           Puts(card);
        }
        else{

           strcpy(card,"h ");
           strcat(card,s+1);
           Puts(card);
        }
     }
  }
  if(DEBUG) fprintf(stderr,"helpline-out\n");
}

int main(argc,argv)
int    argc;
char **argv;
{ char  card[KSTR],Path[KSTR],Fin[KSTR],Fname[KSTR];
  int   nfiles,i;
  FILE *fp;

  nfiles = argc-1;

  strcpy(Path,argv[1]);
  for(i=2; i<=nfiles; i++){
     strcpy(Fin,Path);
     strcat(Fin,"/");
     strcat(Fin,argv[i]);
     strcpy(Fname,argv[i]);
     if(DEBUG) fprintf(stderr,"file = (%s)\n",Fname);
     fp = fopen(Fin,"r");
     fgets(card,KSTR,fp);
     card[strlen(card)] = '\0';
     while(!feof(fp)){
        if(ifhelp(card)){
           trailing(card);
           helpline(card);
        }
        fgets(card,KSTR,fp);
        card[strlen(card)-1] = '\0';
     }
     fclose(fp);
  }
  return(0);

}
  






