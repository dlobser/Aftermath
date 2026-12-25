#include <stdio.h>
#include <ctype.h>
#include <stdlib.h>

long Min(long i1, long i2) { if(i1<i2) return(i1); else return(i2); }
long Max(long i1, long i2) { if(i1>i2) return(i1); else return(i2); }

void message(){
  printf("==========================================================\n");
  printf("= Hex dump of either a binary or ascii file.\n");
  printf("= \n");
  printf("=   dumph filename [nlines]\n");
  printf("= \n");
  printf("= If 'nlines' is left out, then a dump of the entire file\n");
  printf("= is displayed and the program exits. Otherwise, nlines\n");
  printf("= is the number of lines to display at a time. The program\n");
  printf("= will then wait for interactive input:\n");
  printf("= \n");
  printf("=   f : Forward one page. This is the default.\n");
  printf("=   b : Back one page.\n");
  printf("=   e : End the dump and exit.\n");
  printf("=   g : Go to a byte location, e.g. g1000\n");
  printf("=   l : Change the number of lines, e.g. l20\n");
  printf("=   + : Move forward by n bytes, e.g. +1024\n");
  printf("=   - : Move backward by n bytes, e.g. -1024\n");
  printf("==========================================================\n");
  exit(0);
}

main(argc,argv)
int argc;
char *argv[];
{ int i,j,done,nlines,ifinteract;
  unsigned char data[1024],c;
  char s[256],*sp;
  long i1,k,nc,nend,n;
  FILE *fin;

  i1         = 0;
  done       = 0;
  nlines     = 32;
  ifinteract = 0;

  if(argc<2) message();
  if(argc>2){ ifinteract=1; sscanf(argv[2],"%d",&nlines); }

  fin = fopen(argv[1],"r");
  if(fin==NULL){
     printf("Unable to open (%s). Stopping.\n",argv[1]);
     exit(0);
  }

  fseek(fin,0,2);
  nend = ftell(fin);
  if(!ifinteract){ nlines = 64; }

  do{
     printf("\n");
     fseek(fin,i1,0);

     n=Min(1024,nend-i1);
     n=Min(n,nlines*16);

     fread(data,1,n,fin);

     for(i=0; i<n; i+=16){
        k=i;
        printf("%10ld:  ",i1+k);
        for (j=0; j<16; j+=2){
           if(k<n){printf("%02x" ,data[k++]);}
           else {printf("  ");  k++; }
           if(k<n){printf("%02x ",data[k++]);}
           else {printf("   "); k++; }
        }
        k=i;
        for(j=0; j<16; j++){
           if(k<n){ c=data[k++];
                    if (isprint(c)) printf("%c",c); else printf("."); }
           else   { printf(" ");                                      }
        }
        printf("\n");
     }

     if(ifinteract){
        printf("\nStrike f b e g l + -\n");

        fgets(s,256,stdin); sp = s; c = *sp; sp++;
  
        switch(c){
           case 'f': i1 += (nlines*16);          break;
           case 'b': i1 -= (nlines*16);          break;
           case 'e': done=1;                     break;
           case 'g': sscanf(sp,"%ld",&i1);       break;
           case 'l': sscanf(sp,"%d" ,&nlines);   
                     if(nlines>64) nlines=64;
                     if(nlines<1)  nlines=1;     break;
           case '+': sscanf(sp,"%ld",&k); i1+=k; break;
           case '-': sscanf(sp,"%ld",&k); i1-=k; break;
           default:  i1 += (nlines*16);
        }
        if(i1>=nend) i1 -= nlines*16;
        i1 = Max(i1,0);
     }
     else{
        i1 += (nlines*16);
        if(i1>=nend) done=1;
     }
     
  }while(!done);
}
