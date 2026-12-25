#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>

#define maxline 80

int eol;

int iswrite(c)
char c;
{ static int k;

  k=1;

  if (c=='\0')    k=0;
  if (isspace(c)) k=0;
  if (c=='\0')    eol=1;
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
  while(!((*lp==0)||(isspace(*lp)))) { 
     *Wp++ = *lp; lp++; 
  }
  *line = lp;
  *Wp = '\0';
  return(Word);
}

main(argc,argv)
int argc;
char *argv[];
{ char card[256],card1[256],card2[256],*cp;
  int i,L1,L2;

  *card1='\0';

  gets(card); cp = card;

  printf("#include <stdio.h>\n");
  printf("void prolog(fp,bb,bs,tit)\n");
  printf("char *bb,*bs,*tit;\n");
  printf("FILE *fp;\n");
  printf("{\n");

  printf("fprintf(fp,\"%%%%!PS-Adobe-2.0 EPSF-2.0\\n\");\n");

  printf("if(!strncmp(tit,\"amplotfile\",10))");
  printf("fprintf(fp,\"%%%%%%%%Title: %%s\\n\",tit+11);\n");
  printf("else fprintf(fp,\"%%%%%%%%Title: %%s\\n\",tit);\n");
/*
  printf("fprintf(fp,\"%%%%%%%%Title: %%s\\n\",tit);\n");
*/
  printf("if(bb != NULL)");
  printf("fprintf(fp,\"%%s\\n\",bb);\n");
  printf("else fprintf(fp,\"%%%%%%%%BoundingBox: 0 0 612 792\\n\");\n");
  printf("if(bs != NULL)");
  printf("fprintf(fp,\"%%s\\n\",bs);\n");

  printf("fprintf(fp,\"%%%%%%%%Pages: 1\\n\");\n");
  printf("fprintf(fp,\"%%%%%%%%CreationDate: September 10, 1992\\n\");\n");
  printf("fprintf(fp,\"%%%%%%%%EndComments\\n\");\n");
  printf("fprintf(fp,\"%%%%%%%%BeginPreview: 64 64 1 16\\n\");\n");
  printf("fprintf(fp,\"%%%%%%%%FFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFF\\n\");\n");
  printf("fprintf(fp,\"%%%%%%%%FFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFF\\n\");\n");
  printf("fprintf(fp,\"%%%%%%%%FFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFF7FFF83FF\\n\");\n");
  printf("fprintf(fp,\"%%%%%%%%FFFFFFFFBFFE00FFFFFFFFBFBEF8007FFFFFFF7FBDF0003FFFFFFF9FBBC8001F\\n\");\n");
  printf("fprintf(fp,\"%%%%%%%%FFFFFFEFB708000FFE1FFFF7AF04000FFC0FFFF75E8403FFFC0FFFF75C8E01FF\\n\");\n");
  printf("fprintf(fp,\"%%%%%%%%FA0FFFF7385FC07FF90FFFEF303FF83FE04FFFEC303FFC1FE020501008FFBFFF\\n\");\n");
  printf("fprintf(fp,\"%%%%%%%%F608981007FE7FFFF01908200021FFFFE0210420001FFFFFE0210420001FFFFF\\n\");\n");
  printf("fprintf(fp,\"%%%%%%%%F0190820001FFFFFF60898100021FFFFE020501007FE7C1FE04FFFEC30FFB83F\\n\");\n");
  printf("fprintf(fp,\"%%%%%%%%F90FFFE7307FF07FFA0FFFF7389FC0FFFC0FFFFF590F03E7FC0FFFF75A040407\\n\");\n");
  printf("fprintf(fp,\"%%%%%%%%FE1FFFF7AE08000FFFFFFFEFB708001FFFFFFF9FBB08003FFFFFFF7FBDC8007F\\n\");\n");
  printf("fprintf(fp,\"%%%%%%%%FFFFFFBFBEF401FFFFFFFFFFBFFF07FFFFFFFFFF7FFFFFFFFFFFFFFFFFFFFFFF\\n\");\n");
  printf("fprintf(fp,\"%%%%%%%%FFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFF\\n\");\n");
  printf("fprintf(fp,\"%%%%%%%%FFC7FFFFFFFFFF3FFFBF7FFFFFFFEFBFFFBF7FFFFFFFEFBF87060E3A22E1C1A7\\n\");\n");
  printf("fprintf(fp,\"%%%%%%%%FBBF7DDDF57EEF9BC3BF7C1DF570EFBBBBBF7DFDF56EEFBBBBBF75DDF56EEEBB\\n\");\n");
  printf("fprintf(fp,\"%%%%%%%%C50F8E3865317111FFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFF\\n\");\n");
  printf("fprintf(fp,\"%%%%%%%%FFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFF\\n\");\n");
  printf("fprintf(fp,\"%%%%%%%%EndPreview\\n\");\n");

  while(!feof(stdin)){
     strcpy(card2,word(&cp));
     while(!eol){
        L2 = strlen(card2);
        L1 = strlen(card1);
        if ((L1+L2+1)>maxline){
           printf("fprintf(fp,\"");
           printf("%s",card1);
           printf("\\n\");\n");
           strcpy(card1,card2);
        }
        else{
           strcat(card1," ");
           strcat(card1,card2);
        }
        strcpy(card2,word(&cp));
     }
     gets(card); cp = card;
  }
  printf("fprintf(fp,\"");
  printf("%s",card1);
  printf("\\n\");\n");
  printf("}\n");
  exit(0);
}

