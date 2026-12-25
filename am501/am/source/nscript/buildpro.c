#include <stdio.h>
#include <ctype.h>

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

int main(argc,argv)
int argc;
char *argv[];
{ char card[256],card1[256],card2[256],*cp;
  int i,L1,L2;

  *card1='\0';

  gets(card); cp = card;

  printf("#include <stdio.h>\n");
  printf("void prolog(fp,bb,bs)\n");
  printf("char *bb,*bs;\n");
  printf("FILE *fp;\n");
  printf("{\n");

  printf("fprintf(fp,\"%%%%!PS-Adobe-1.0\\n\");\n");

  printf("fprintf(fp,\"%%%%%%%%Pages: 1\\n\");\n");
  printf("fprintf(fp,\"%%%%%%%%EndComments\\n\");\n");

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
  return(0);
}

