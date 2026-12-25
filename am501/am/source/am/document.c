/***************************************
 Copyright 2015, by Greg Lobser as an
 unpublished work. All rights reserved.
 ***************************************/

#include <stdio.h>
#include <string.h>
#include "global.h"

int doc(cmp,fname)
CharP cmp,fname;
{  FILE *fp;
   char line[KSTR],compstr[KSTR];
   int  newrec,ncomp;
   char st[KSTR];

   strcpy(compstr,"%% ");
   strcat(compstr,cmp);
   ncomp = strlen(compstr);
   fp = fopen(fname,"rb");

   if (fp==NULL) return(1);

   do{ fgets(line,KSTR,fp); 
       if (feof(fp)) return(1);
       newrec = !strncmp(compstr,line,ncomp);
   } while(!newrec);

   do{ fgets(line,KSTR,fp);
       if (feof(fp)) return(0);
       newrec = !strncmp("%%",line,2);
       if (!newrec) { sprintf(st,"%s",line); printa(st); }
   } while (!newrec);
} 
