/***************************************
 Copyright 2015, by Greg Lobser as an
 unpublished work. All rights reserved.
 ***************************************/

#include <stdio.h>
#include <string.h>
#include "ClassRootP.h"
#include "stack.h"
#include "am.h"
#include "amtypes.h"
#include "global.h"

void pstack()
{ int lines,plines,kount;
  char card[KSTR];

  plines=LINES-PLINES-ALINES-7;
  lines = kount = 0;
  spsave = sp;
  while(sp>spbot) {
     strcpy(card,prn());
     lines+=(strlen(card)+3)/COLS + 1;
     if (lines>plines) break;
     printf("%2d: %s\n",kount,card);
     pop();
     kount++;
  }
  sp = spsave;
}

/*h#f*/ void dopstack()
/*h# Print the current stack to the screen just as it is normally displayed at
  h# at the command prompt.*/
{ int lines,plines,kount;

  plines=10;
  lines = kount = 0;
  spsave = sp;
  if(logging) fprintf(logfile,"--------------------\n");
  while(sp>spbot) {
     lines+=(strlen(prn())+3)/COLS + 1;
     if (lines>plines) break;
     printf("%2d: %s\n",kount,prn());
     if(logging) fprintf(logfile,"     %2d: %s\n",kount,prn());
     pop();
     kount++;
  }
  if(logging) fprintf(logfile,"--------------------\n");
  sp = spsave;
}


