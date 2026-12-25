/***************************************
 Copyright 2015, by Greg Lobser as an
 unpublished work. All rights reserved.
 ***************************************/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "error.h"
#include "global.h"
#include "ClassRoot.h"
#include "ClassString.h"

FILE *docfp,*Docfp;

FILE *NextDocFile(n)
int n;
{ static int ifile=0;
  char arg[KSTR],fname[KSTR];

  Docfp = NULL;
  if (n!=0){
     ifile = amargc;
     return(NULL);
  }
  else{
     if (ifile<=0) return(NULL);
     do{ ifile--;
        if (ifile) strcpy(arg,amargv[ifile]);
        else       strcpy(arg,"am");

        strcpy(fname,arg);
        strcat(fname,".am");
        if (Docfp!=NULL) fclose(Docfp);
        Docfp = fopen(fname,"rb");
        if (Docfp==NULL){
           strcpy(fname,(char*)getenv("AMPATH"));
           strcat(fname,"/");
           strcat(fname,arg);
        }
        else strcpy(fname,arg);

        strcat(fname,".doc");
        Docfp = fopen(fname,"rb");

     } while((Docfp==NULL)&&(ifile>0));

     return(Docfp);
  }
}

int document(cname,wname)
CharP cname,wname;
{  char lp[KSTR],compstr[KSTR];
   char w1[KSTR],w2[KSTR],w3[KSTR];
   int  newfile,newrec,ncomp,any,lw,lc,notfound;
   char st[KSTR];

   notfound = 1;
   
   any      = (!strcmp(cname,"any"));
   lc       = strlen(cname);
   lw       = strlen(wname);

   if (docfp!=NULL) fclose(docfp);
   NextDocFile(1);
   while((docfp=NextDocFile(0))!=NULL){
      newfile=0;
      while(!newfile){
         do{ fgets(lp,KSTR,docfp); 
             newfile = feof(docfp);
             if (!newfile){
                newrec = 0;
                if (!strncmp(lp,"--",2)){
                   sscanf(lp,"-- %s %s",w2,w1);
                   if(!strcmp(wname,w2)) newrec=1;
                   if(!any) if(strcmp(cname,w1)) newrec=0;
                }
            }
         } while((!newrec)&&(!newfile));

         if (!newfile){
            notfound = 0;
      //### sprintf(msgtitle_buf,"<%s> %s",w1,w2);

            do{ fgets(lp,KSTR,docfp);
                newfile = feof(docfp);
                if (!newfile){
                   newrec = !strncmp(lp,"--",2);
                   if (!newrec) { 
                      if (*lp=='\n') strcpy(lp," ");
                      sprintf(st,"%s",lp);
                      if (printm(st)) return(0); 
                   }
                }
            } while ((!newrec)&&(!newfile));
            if (printm(".b")) return(0);
         }
     }
  }
  return(notfound);
} 

void STACKError(cname,wname)
CharP cname,wname;
{  char st[KSTR];

   sprintf(st,"Stack type error encountered with \"<%s> %s\"",cname,wname); 
   printm(st);

   sprintf(st,"$%s explain",wname);
   push(dostr,st);
   interpretstr();
   dostop();
/*
   printm("Following is an explanation on the proper use of this word:");
   printm(" ");

   if (document(cname,wname)){
      sprintf(st,"Documentation not available for \"<%s> %s\"",cname,wname);
      printm(st);
      printm(".b");
   }
*/
   dostop();
} 
