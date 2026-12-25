/***************************************
 Copyright 2015, by Greg Lobser as an
 unpublished work. All rights reserved.
 ***************************************/

#include <stdio.h>
#include <stdlib.h>
#include <memory.h>
#include <string.h>
#include <fcntl.h>
#include <signal.h>
#include <sys/time.h>
#include "amtypes.h"
#include "global.h"
#include "am.h"
#include "error.h"
#include "ClassRoot.h"
#include "ClassString.h"
#include "ClassName.h"
#include "ClassP.h"
#include "ClassUser.h"
#include "lex.h"

extern int   filesp;
extern void  FileStack();
extern void  pstack();
extern CharP knewline();
extern CharP fnewline();

extern char **pwordbuff; // Delete

int  Debug;
int  _i;
int  LINES,COLS;
int  ifparen=0;
char CommandString[KSTR];

#define pushname				\
   if (exc==exci){				\
      n = lookup(wrd+1,names);			\
      if (n==NULL) confusedword(wrd);		\
      push(doname,n);				\
   } else push(doname,install(wrd+1,&names));

BtabP names;

FILE *datfil;
char line[KSTR];
char STR[KSTR];
char *STRP;

int   amargc,amargi;
CharP amargv[100];

/**********************************************************************/

int printm(char message[])   /* print to Aftermath message screen */
{  static int nlines=1;
   char outm[KSTR+1];
   int  x, full, print, dump, c;
   int  COLSm1;

   COLSm1=COLS-1;
   x=0; print=0; dump=0; full=0;
   if (message[0]=='.') {
      if (message[1]=='b') {
         if (nlines==1) return(0);
         print=1; dump=1; nlines=1;
      }
      else return(0);
   }
   else if (message[0]=='\0') {
     strcat(message,"\n");
     outm[x] = *message;
  }
   else outm[x] = *message;

   for (;;) {
      if (!print) {
         if (*message != '\0') {
            outm[++x] = *(++message);
            if (*message == '\n') {
               outm[x+1]='\0'; x=(-1);
               printf("%s",outm);
               if (nlines++ == ndisplay){ print=1; full=1; }
            }
            else if (x == COLSm1) { 
               while (*message!=' ' && x>0) {
                  --message; --x; }
               if (x==0)                    { x=COLSm1;
                                              message+=COLSm1-1; }
               else if (x<COLSm1)           { ++x; }
               outm[x]='\n'; outm[x+1]='\0'; x=(-1);
               printf("%s",outm);
               if (nlines++ == ndisplay){ print=1; full=1; }
            }
         }
         else {
            if (*(message-1) != '\n') {
               outm[x]='\n'; outm[++x]='\0';
               printf("%s",outm);
               if (nlines++ == ndisplay){ print=1; full=1; }
               else return(0);
            }
            else return(0);
         }
      }
      if (print) {
         nlines=1; print=0;
         if ((!background)&&(full)) {
            printf(">> Type <CR> for next block, any other key exits <<\n");
            fgets(STR,KSTR,stdin);
            c = STR[0];
            if (c == Key_Return || c == Key_Linefd) return(0);
            else                                    return(1);
         } else return(0);
      }
   }
}  /* end printm */

/**********************************************************************/

void printa(CharP attn)   /* print attention lines */
{
   char outa[KSTR];
   int alines, nlines, nchars, i, COLSm1;
   char *ps;
   if (attn[strlen(attn)-1]!='\n') strcat(attn,"\n");
   printf("%s",attn); return; 
} /* end printa */

/**********************************************************************/

/*h#f*/ void prompt()
/*h# Pause execution and wait for user input at the keyboard.
  h# Continue when the <return> key is pressed.
*/
{
  CharP ps;
  CharP (*oldnewline)();

  printm((CharP)".b");
  oldnewline = newline;
  newline    = knewline;
     ps = newline();
     lexExecString(ps);
  newline = oldnewline;

}  /* end prompt */

/**********************************************************************/

/*h#f*/ void sprompt()
/*h# This command is waiting for further documentation.*/
{
  CharP (*oldnewline)();
  CharP ps;

  printm((CharP)".b");
  oldnewline = newline;
  newline    = knewline;
     ps = newline();
     push(dostr,ps);
     *ps = '\0';
  newline = oldnewline;

}  /* end sprompt */

/**********************************************************************/

/*h#f*/ void dostop()
/*h# This command is waiting for further documentation.*/
{ char st[KSTR];
  exc      = (Long (*)(char*, struct dict*)) exci;
  ifreturn = 0;
  storing  = 0;
  rstoring = 0;
  newline  = knewline;
  current  = dictexec;

  if (linecount>0){
     sprintf(st,"Aftermath error:  line %ld of file %s\n",
                 linecount,datfilname);
     printa(st);
  }
  do{ FileStack(0,NULL); } while(datfil != NULL);
  if(datfil) { fclose(datfil); datfil = NULL; }
  if(txtin)  { fclose(txtin);  txtin  = NULL; }
  if(txtout) { fclose(txtout); txtout = NULL; }
  if(pltf)   { fclose(pltf);   pltf   = NULL; }
  if(filp)   { fclose(filp);   filp   = NULL; }
  if(vfilp)  { fclose(vfilp);  vfilp  = NULL; }
  if(fedit)  { fclose(fedit);  fedit  = NULL; }

  fenceclear();

  *line =   '\0';
  linecount  = 0;
  cxsp       = 1;
  notstopped = 0;
  if(background) exit(1);
}

/**********************************************************************/

/*h#f*/ void doexit()
/*h# This command is waiting for further documentation.*/
{
//FILE *flog;
//char s[KSTR],tim[KSTR],pth[KSTR],*pthp;
//char tkamcmd[KSTR];
//int i;
//double t;
//Long   n;

  exit(0);
}

/**********************************************************************/

CharP knewline()
{ static char s[KSTR];
  CharP ps;
  int nc, line;

  *s = 0;
  ps = s-1;

  while ((*(++ps) = getchar()) != eol)
     if (ps-s+1 == 255) {
        printa((CharP)"Error:  Input dimension has been exceeded");
        ps--;
        dostop(); *ps = nul; return(s);
     }

  *ps   = nul;

  return(s);
}

/**********************************************************************/

void interpreter(int stat,int dummy)
{ Long done,i;

  if (stat==3) ; /* on_exit(interpreter,0); */
  else {
     exit(0);
  }

  done  = 0;
  while (!done) {
    notstopped=1;
     if (newline==knewline) { 
        if (!background) {
           printm((CharP)".b");
           printf("----------\n");
           pstack(); 
           printf(">> ");
        }
        else exit(0);
     }
     strcpy(line,newline());
     lexExecString(line); lexExecString("");
     if (newline!=knewline) { 
        strcpy(line,newline());
        lexExecString(line); lexExecString("");
     }
  }
}

/*HELP*/
/*h#f*/ void command_string(){}
/*h# A string can be entered on the command line when Aftermath is started
  h# up with the command line argument -c. For example,
  h#
  h#    am -i -c="Run One" myjob
  h#
  h# interprets the Aftermath input file "myjob.am", and returns to the
  h# Aftermath prompt. Inside the program or at the prompt, the string "Run
  h# one" is returned on the stack with
  h#
  h#    command_string*/
/*h#o(string:s)*/

int main(int argc, CharP *argv) 
{
int   i,j,k,result;
int   Background=0;
char *sp;
CharP s;
char  Sver[KSTR],S[KSTR];
char  fname[80],note[KSTR],card[KSTR],Fname2[KSTR+1];
FILE *fp;

strcpy(CommandString,"");
strcpy(Sver         ,"");
strcpy(fname        ,"");
strcpy(note         ,"");
strcpy(card         ,"");
strcpy(Fname2       ,"");

names = tabobject((CharP)"top");

sapinit();

push(dostr,(CharP)""); lexExecString((CharP)":command_string");

Debug=0;
for(i=1; i<argc; i++){
   if(*argv[i]=='-'){
      strcpy(S,argv[i]);
      sp=S;
      if (strcmp(sp,"-c=debug")==0) Debug=1;
   }
}   

amargi = 1;
amargc = 0;
amargv[amargc++] = argv[0];
amargv[amargc++] = (CharP)"aminit";
for(i=1; i<argc; i++) {
   if (*argv[i]!='-'){
      amargv[amargc++]=argv[i];
      background = 1;
   }
   else {
      j=0;
      while (*(++argv[i])>0) {
         note[j++] = *argv[i];
      }
      note[j]='\0';
      printf("");
      if      (strncmp(note,"back",4)==0){ Background=1; }
      else if (strncmp(note,"b"   ,1)==0){ Background=1; }
      else if (strncmp(note,"i"   ,1)==0){ Background=2; }
      else if (strncmp(note,"c="  ,2)==0){
         strcat(CommandString,note+2);
         push(dostr,note+2);
         lexExecString((CharP)"::command_string");
	 if(!Debug){
            push(dostr,"command_string = (");
            push(dostr,")");
            lexExecString((CharP)"command_string swap + + view");
         }
      }
   }
}
if(Background==1) background=1;
if(Background==2) background=0;

LINES = 22; COLS = 120;

if (!background){
   sprintf(Sver,"%d.%d%d",version1,version2,version3);
   printf("\nWelcome to the Aftermath (v%s)\n",Sver);
}

if (amargc>1) {
   strcpy(fname,amargv[1]);

   strcpy(card,":");
   strcat(card,fname);
   if(!lookup(card,names)){
      FileStack(1,fname);
      if (datfil==NULL){
         if(strncmp(fname,"aminit",6)){
            printf("Input file (%s) not found!\n",fname);
            dostop();
         }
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
else background=0;

 interpreter(3,0);
}  /* end main */

