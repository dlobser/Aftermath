#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

extern void prolog ();
extern void message();

FILE  *fin;
float  Size,height,width,margin,gutter;
int    landscape,ncol,icol; 
int    nfiles,nlines;
int    standard=0;
char   ftitle[256];

void message(){
printf("----------------------------------------------------\n");
printf("- Postscript ascii file listing utility\n"             );
printf("-\n"                                                   );
printf("- nscript [-] [-s#] [-l#|-p#] [-t<title>] files\n"     );
printf("-\n"                                                   );
printf("-   -   : Print standard input.\n"                     );
printf("-   -c  : Check and print summary. Don't print file.\n");
printf("-   -s# : font size in points (e.g. -s8)\n"            );
printf("-   -l# : landscape with # columns (e.g. -l2)\n"       );
printf("-   -p# : portrait with # columns (e.g. -p2)\n"        );
printf("-   -t  : title (standard input only)\n"               );
printf("-         (e.g. -t\"nscript.c\")\n"                    );
printf("-\n"                                                   );
printf("- Examples:\n"                                         );
printf("-\n"                                                   );
printf("- nscript -l2 nscript.c | lpr\n"                       );
printf("- type nscript.c | nscript -t\"nscript.c\" | lpr\n"    );
printf("- type nscript.c | nscript - | lpr\n"                  );
printf("----------------------------------------------------\n");
exit(0);
}

void CheckFiles(args)
char **args;
{ time_t t;
  int    i,j,k,kk,nf,pageno,count;
  float  pwidth;
  int    cwidth;
  char   fname[256],card1[256],card2[256],timestr[256];
  char   Orientation[256];
  char   *cp1,*cp2;
  int    panelno,LongestLine,nLongLines,lineCount,length;

  if(landscape) strcpy(Orientation,"Landscape");
  else          strcpy(Orientation,"Portrait" );

  pwidth = (width-((ncol-1)*gutter))/ncol;
  cwidth = (pwidth-margin)/(Size*.6);

  if(!nfiles){ 
     strcpy(fname,ftitle);
     fin      = stdin;
     standard = 1;
     nfiles   = 1;
  }

  nlines = (height-(margin*2)) / Size;

  printf("------------------------------------------------------------------\n");
  printf("- Orientation      = %s\n"         ,Orientation                      );
  printf("- Character Height = %.1f points\n",Size                             );
  printf("- # Panels         = %d\n"         ,ncol                             );
  printf("- Panel Width      = %.1f inches : %3d characters\n",pwidth/72,cwidth);
  printf("- Panel Height     = %.1f inches : %3d lines\n"     ,height/72,nlines);
  printf("------------------------------------------------------------------\n");

  nf = 1;
  for(i=1; i<=nfiles; i++){
     if(!standard){
        while(*args[nf] == '-') nf++;
        strcpy(fname,args[nf]);
        if((fin = fopen(fname,"rt"))==NULL){
           fprintf(stderr,"Unable to open file (%s)\n",fname);
           exit(1);
        }
     }

     printf("\n");
     printf("File: \"%s\"\n",fname);

     j           = 0;
     pageno      = 1;
     panelno     = 1;
     icol        = 1;
     panelno     = 1;
     LongestLine = 0;
     nLongLines  = 0;
     lineCount   = 1;

     fgets(card1,256,fin);
     while(!feof(fin)){
	if(*card1 == 12){
           j=0;
	}
	if(j==0){
           if(icol==1){
              pageno++;
           }
           panelno++;
           icol++;
        }
        strcpy(card2,"");
        count=0;
        cp1 = card1; cp2 = card2;
        while(*cp1 != '\0'){
	   if(*cp1=='\t'){
              kk = count;
              for(k=0; k<(8-(kk%8)); k++){ *cp2++ = ' '; count++; }
              cp1++;
           }
           else if(*cp1=='\b'){
              cp2--;
              cp1++;
           }
           else if(*cp1==12){
              cp1++;
           }
           else{
              *cp2++ = *cp1++;
              count++;
           }
        }
        if(cp2 > card2) cp2--;
        *cp2 = '\0';

        length = strlen(card2);
        if(length>LongestLine) LongestLine = length;
        if(length>cwidth)      nLongLines++;

        j++; 
        if(j==nlines){
           if(icol>ncol){
              icol=1;
           }
           j=0;
        }
        fgets(card1,256,fin);
        lineCount++;
     }

     if(!standard) fclose(fin);
     printf("     # Lines      = %d\n"           ,lineCount-1);
     printf("     # Panels     = %d\n"           ,panelno  -1);
     printf("     # Pages      = %d\n"           ,pageno   -1);
     printf("     # long lines = %d\n"           ,nLongLines );
     printf("     Longest line = %d characters\n",LongestLine);
     nf++;
  }
}

void PrintFiles(args)
char **args;
{ time_t t;
  int    i,j,k,kk,nf,pageno,count;
  char   fname[256],card1[256],card2[256],timestr[256];
  char   *cp1,*cp2;

  t = time(NULL);
  strcpy(timestr,ctime(&t)); timestr[strlen(timestr)-1] = '\0';

  if(!nfiles){ 
     strcpy(fname,ftitle);
     fin      = stdin;
     standard = 1;
     nfiles   = 1;
  }

  prolog(stdout);
  printf("%%%%EndProlog\n");

  if(Size != 9.0){
     printf("%.2f setSize\n",Size);
  }
  nlines = (height-(margin*2)) / Size;

  nf = 1;
  for(i=1; i<=nfiles; i++){
     if(!standard){
        while(*args[nf] == '-') nf++;
        strcpy(fname,args[nf]);
        if((fin = fopen(fname,"rt"))==NULL){
           fprintf(stderr,"Unable to open file (%s)\n",fname);
           exit(1);
        }
     }

     j      = 0;
     pageno = 1;
     icol   = 1;

     fgets(card1,256,fin);
     while(!feof(fin)){
	if(*card1 == '`'){
           printf("endpage\n");
           j=0;
           icol=1;
           *card1 = ' ';
	}
	if(j==0){
           if(icol==1){
              printf("%%%%Page:%d\n",pageno);
              printf("save\n");
              if(ncol>1)    printf("/npage %d def\n",ncol);
              if(landscape) printf("land\n");
              else          printf("port\n");
              printf("page\n");
              printf("(%s) Filename\n",fname);
              printf("(%s) Time\n",timestr);
              printf("(Page %d) Pageno\n",pageno++);
           }
           else printf("page\n");
           printf("Firstline\n");
           icol++;
        }
        strcpy(card2,"");
        count=0;
        cp1 = card1; cp2 = card2;
        while(*cp1 != '\0'){
	   if(*cp1=='\t'){
              kk = count;
              for(k=0; k<(8-(kk%8)); k++){ *cp2++ = ' '; count++; }
              cp1++;
           }
           else if(*cp1=='\b'){
              cp2--;
              cp1++;
           }
           else if(*cp1==12){
              cp1++;
           }
           else{
              if((*cp1 == '(')||(*cp1 == ')')||(*cp1 == '\\')) *cp2++ = '\\';
              *cp2++ = *cp1++;
              count++;
           }
        }
        if(cp2 > card2) cp2--;
        *cp2 = '\0';
        printf("(%s) p\n",card2);
        j++; 
        if(j==nlines){
           printf("endpage\n");
           if(icol>ncol){
              icol=1;
           }
           j=0;
        }
        fgets(card1,256,fin);
     }
     if(j) printf("endpage\n");
     if(icol<=ncol) printf("showpage restore");
     if(!standard) fclose(fin);
     fprintf(stderr,"Printing %s: %d pages\n",fname,pageno-1); 
     nf++;
  }
}

int main(argc,argv)
int   argc;
char *argv[];
{ int    i,j,k,kk,n;
  int    checking;
  char   card[256];

  nlines    = 70;
  Size      = 0.0;
  ncol      = 1;
  icol      = 1;
  landscape = 0;
  height    = 700.;
  width     = 504.;
  margin    = 4;
  gutter    = 4;
  checking  = 0;

  strcpy(ftitle,"Standard Input");

  nfiles = argc-1;
  if(nfiles==0) message();

  for(i=1; i<argc; i++){
    if(*argv[i] == '-'){
       nfiles--; 
       strcpy(card,argv[i]+1);
       if(*card == 'c'){
          checking = 1;
       }
       if(*card == 's'){
          sscanf(card+1,"%f",&Size);
       }
       if(*card == 'l'){
          if(strlen(card)>1) sscanf(card+1,"%d",&ncol);
          else               ncol = 1;
          landscape = 1  ;
          height    = 484;
          width     = 720;
       }
       if(*card == 'p'){
          if(strlen(card)>1) sscanf(card+1,"%d",&ncol);
          else               ncol = 1;
          landscape = 0  ;
          height    = 700;
          width     = 504;
       }
       if(*card == 't'){
          strcpy(ftitle,card+1);
       }
    }
  }

  if(Size==0.0){
     if(ncol==1) Size = 9.0;
     else        Size = 7.0;
  }

  if(checking) CheckFiles(argv);
  else         PrintFiles(argv);

  return(0);
}
