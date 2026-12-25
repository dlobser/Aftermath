#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>

#define maxline 80

extern void prolog();

int eol,par,rotate,ifborder,ifpage;
int  bbx1,bby1,bbx2,bby2;
char command[256],*pp,*hp;
char bbox[256],bsize[256];

void documentation()
{
  printf("--------------------------------------------------------------\n");
  printf("- Print aftermath postscript plot file(s).                   -\n");
  printf("-                                                            -\n");
  printf("- psam files [ -n<#copies> ]                                 -\n");
  printf("-                                                            -\n");
  printf("-    -n : number of copies                                   -\n");
  printf("-    -r : rotate the page                                    -\n");
  printf("-    -b : draw a border around the bounding box              -\n");
  printf("-    -p : set the bounding box to the page boundaries        -\n");
  printf("-                                                            -\n");
  printf("- Examples:                                                  -\n");
  printf("-                                                            -\n");
  printf("-    psam amplotfile* -n2 | lpr                              -\n");
  printf("-    psam amplotfile* > ~/AMPLOTFILE                         -\n");
  printf("--------------------------------------------------------------\n");
  exit(0);
}

/***************************************/

int iswrite(c)
char c;
{ static int k;

  k=1;

  if (c==')')    {par--; return(k);}
  if(par<0)       par = 0;
  if (par)        return(k);

  if (c=='(')    {par++; return(k);  }
  if (c=='\0')   {k=0; eol=1; par=0; }

  if (isspace(c)) k=0;
  if (c=='%')     eol=1;
  return(k);
}

char *word(line)
char **line;
{ static char Word[256],*lp,*Wp;
  static char NullString='\0';

  eol = 0;
  lp  = *line;
  Wp  = Word;
  *Wp = '\0';

  while (!iswrite(*lp)){
     if (eol){
        *line = lp;
        return(Word);
     } 
     else lp++;
  }
  while(iswrite(*lp)){
     *Wp++ = *lp; lp++; 
  }
  *line = lp;
  *Wp = '\0';
  return(Word);
}

/***************************************/

void getBoundingBox(fn)
char *fn;
{ FILE *fp;
  char card[256];

  bbx1 = bby1 = bbx2 = bby2 = 0;

  fp = fopen(fn,"r");
  if(!fp) return;

  fseek(fp,0,0);
  fgets(card,256,fp);
  while(!feof(fp)){
     card[strlen(card)-1] = '\0';
     if(!strncmp(card,"%%BoundingBox",13)){
        strcpy(bbox,card);
        sscanf(card,"%*14s %d %d %d %d",&bbx1,&bby1,&bbx2,&bby2);
        if(ifpage){
           bbx1 = bby1 = 0;
           bbx2 = 612;
           bby2 = 792;
           sprintf(bbox,"%%BoundingBox 0 0 612 792");
        }
        if(ifborder)if((bbx1<18)||(bby1<18)||(bbx2>594)||(bby2>774)) rotate=1;

        fgets(card,256,fp);
        card[strlen(card)-1] = '\0';
        if(!strncmp(card,"%%BoundingShape",15))strcpy(bsize,card);

        fclose(fp);
        return;
     }
     fgets(card,256,fp);
  }
  fclose(fp);
}

void catfile(fn)
char *fn;
{ FILE *fc;
  char fname[256],line[256],card1[256],card2[256],*cp;
  char c;
  int j,L1,L2;

  fprintf(stderr,"catfile  fn = (%s)\n",fn);

  fc = fopen(fn,"r");
  if (!fc) return;

  strcpy(card1,"");
  fgets(line,256,fc); cp = line;
  while((*line == '%')&&(*(line+1) == '%')){
     printf("%s",line);
     fgets(line,256,fc);
  }
  while(!feof(fc)){ 
     if (strncmp(line,"%include",8)){
        strcpy(card2,word(&cp));
        while(!eol){
           L2 = strlen(card2);
           L1 = strlen(card1);
           if (((L1+L2+1)>maxline)||(*card2 == '(')){
              printf("%s\n",card1);
              strcpy(card1,card2);
	   }
           else{
              strcat(card1," ");
              strcat(card1,card2);
	   }
           strcpy(card2,word(&cp));
       	}
     }
     else{
        printf("%s\n",card1); 
        strcpy(card1,"");
        strcpy(fname,line+9);
        j = strlen(fname)-1; 
        while(isspace(fname[j])&&(j>0)) j--;
        fname[j+1] = '\0';   
        catfile(fname);
     }
     fgets(line,256,fc); cp = line;
     while((*line == '%')&&(*(line+1) == '%')){
        printf("%s",line);
        fgets(line,256,fc);
     }
  }
  printf("%s\n",card1);
  fclose(fc);
}

main(argc,argv)
int argc;
char *argv[];
{ long i,i1,i2,size,qsize;
  char s[256],s1[256],fname[256],card[256],uname[256],*av;
  char title[256];
  int  w,ncopies,nfiles;
  int  icopy;
  FILE *fc;

  nfiles   = argc-1;
  ncopies  = 0;
  rotate   = 0;
  ifborder = 0;
  ifpage   = 0;

  for (i=1; i<argc; i++){
     av = argv[i];
     if ((*av == '-')||(*av == '+')){
        av++;
        nfiles--;
        if (*av == 'n'){ 
           av++; 
           sscanf(av,"%u",&ncopies); 
           if (ncopies>30) ncopies=2;
           if (ncopies==0) exit(0);
        }
        else if((*av == 'r')||(*av == 'l')){
           rotate = 1;
        }
        else if(*av == 'b'){
           ifborder = 1;
        }
        else if(*av == 'p'){
           ifpage = 1;
        }
     }
  }

  if (nfiles<1) documentation();

  strcpy(title,"");
  strcpy(bbox,"");
  strcpy(bsize,"");
  for(i=1; i<argc; i++){
     av = argv[i];
     if ((*av != '-')&&(*av != '+')){
        getBoundingBox(argv[i]);
        strcpy(title,argv[i]);
     }
  }

  prolog(stdout,bbox,bsize,title); 
  printf("%%%%EndProlog\n");
  if(rotate) printf("306 396 translate 90 rotate -306 -396 translate\n");

  icopy=0;
  for(i=1; i<argc; i++){
     av = argv[i];
     if ((*av != '-')&&(*av != '+')){
        icopy++;
        printf("%%%%Page:%d\n",icopy);
        if (ncopies>0){
           printf("/#copies %u def\n",ncopies);
        }
        getBoundingBox(av);
        if(ifborder){
           printf("0 setlinewidth\n");
           printf("%d %d moveto\n",bbx1,bby1);
           printf("%d %d lineto\n",bbx2,bby1);
           printf("%d %d lineto\n",bbx2,bby2);
           printf("%d %d lineto\n",bbx1,bby2);
           printf("%d %d lineto\n",bbx1,bby1);
           printf("stroke\n");
        }
        catfile(av);
     }
  }
  printf("end\n");
}
