#include <stdio.h>
#include <string.h>
#include "global.h"

int main(int argc, char **argv)
{ int i,j;
  char Path[KSTR],Fin[KSTR],Fname[KSTR],S[KSTR];
  FILE *fp;

  strcpy(Path,argv[1]);
  for(i=2; i<argc; i++){
     strcpy(Fname,argv[i]);
     strcpy(Fin,Path);
     strcat(Fin,"/");
     strcat(Fin,argv[i]);
     if((fp=fopen(Fin,"r"))==NULL){
        printf("Unable to open (%s)\n",Fname);
     }
     else{
        fgets(S,KSTR,fp);
        while(!feof(fp)){
           if(strstr(S,"dcinstall")&&(strstr(S,"dict"))){
              j = strlen(S)-1;
              while(!isprint(S[j])&&j>0){ S[j]=0; j--; }
              printf("%s: %s\n",Fname,S);
           }
           fgets(S,KSTR,fp);
        }
        fclose(fp);
     }
  }
  return(0);
}
