#include <stdio.h>
#include <fcntl.h>
#include <string.h>
#include <ctype.h>
#include <memory.h>
#include <math.h>
#include <stdlib.h>

/* #define Pr(s) printf("s\n") */
#define Pr(s) printf(s)

FILE   *fin,*fout;
char   Fname[256],Units[256],Key[256],Value[256],FnameOut[256];
int    doList,doShow,doSet,doAdd,doNp,doSummary;
int    doEu,doEun,doCounts,doVolts;
int    badsize;
double ta,tb;
double V[6],P[6],I[6];

long   nb,np,npcalc,ncal,datap;
double dt,t1,t2,cal[6];
char   tag[256];

int maxlength=200;

void message()
{ 
system("cls");
Pr("-------------------------------------------------------------------\n");
Pr("- ahead - The ascii header manager for Aftermath data files\n");
Pr("- \n");
Pr("- ahead -cmd [ -cmd ] files\n");
Pr("-\n");
Pr("-    where cmd is any of the following:\n");
Pr("-\n");
Pr("- list    - list the header (as is)\n");
Pr("- show    - display a table of header contents (one line/file)\n");
Pr("- summary - display a summary table (analyze for mean, rms, etc)\n");
Pr("- set     - modify a value in the header   Ex. -set:P0=1.0\n");
Pr("- add     - add a new entry to the header   Ex. \"-add:Channel=radial accel\"\n");
Pr("-         - A new file is written with \".ahead\" appended to the file name.\n");
Pr("- fixnp   - set the np entry to the calculated file length\n");
Pr("-           Allowable units are any of:\n");
Pr("-              eu eun volts counts\n");
Pr("-\n");
Pr("-    and zero or more of the following:\n");
Pr("-\n");
Pr("- start   - set the analysis start time    Ex. -start:1.0\n");
Pr("- end     - set the analysis end time      Ex. -end:10.1\n");
Pr("- units   - set units for summary analysis Ex. -units:counts\n");
Pr("-\n");
Pr("- Example:  ahead -start:1.0 -end:2.0 -units:volts -summary *\n");
Pr("-------------------------------------------------------------------\n");
exit(0);
}


void SizeExit()
{ if(badsize){
/*
        printf("\n---------------------------------\n");
        printf("np incompatible with file length.\n\n");
        printf("File           = %s\n",Fname);
        printf("np             = %ld\n",*np);
        printf("np(Calculated) = %ld\n",*npcalc);
        printf("---------------------------------\n");
*/
     printf("----------------------------------------\n");
     printf("- File:  %s\n",Fname);
     printf("-\n");
     printf("- np             = %ld\n",np);
     printf("- np(Calculated) = %ld\n",npcalc);
     printf("-\n");
     printf("- Aborting:  Incompatible file size.\n");
     printf("----------------------------------------\n");
     exit(1);
  }
}

void init()
{ doList    = 1;
  doShow    = 0;
  doSet     = 0;
  doAdd     = 0;
  doNp      = 0;
  doSummary = 0;

  badsize   = 0;

  doEu  = 1;
  doEun = doCounts = doVolts = 0;

  strcpy(Key,"");
  strcpy(Value,"");
  strcpy(Units,"eu");

  ta = 0.0;
  tb = 0.0;
}

int Find(sp,s2)
char *sp,*s2;
{ int len;
  len = strlen(s2);
  while(strncmp(sp,s2,len)){
     sp++;
     if (*sp == '\0') return(0);
     while(*sp != *s2){
        sp++;
        if (*sp == '\0') return(0);
     }
  }
  return(1);
}

char *value(s1,s2)
char *s1,*s2;
{ static char str[256];
  char *sp,*sps;
  int  len;

  len = strlen(s2);

  sp = s1;

  while(strncmp(sp,s2,len)){
     sp++;
     if (*sp == '\0') return(NULL);
     while(*sp != *s2){
        sp++;
        if (*sp == '\0') return(NULL);
     }
  }
  sp += len;

  sps = str;
  while(isspace(*sp)) sp++;
  while(!isspace(*sp)){
     *sps++ = *sp++;
  }

  *sps = '\0';
  return(str);
}

int getI(key,header,x,Stop)
char *key,*header;
long *x;
int  Stop;
{ char *sp;
  if(sp=value(header,key)){
     sscanf(sp,"%ld",x);
     return(0);
  }
  return(1);
}

int getR(key,header,x,Stop)
char *key,*header;
double *x;
int  Stop;
{ char *sp;
  if(sp=value(header,key)){
     sscanf(sp,"%le",x);
     return(0);
  }
  return(1);
}

void getAheader(nb,np,npcalc,dt,t1,ncal,cal,tag,type,datap)
long   *nb,*np,*npcalc,*ncal,*datap;
double *dt,*t1,*cal;
char   *tag,*type;
{ char   card[256],*cardp;
  char   header[20000],*hp;
  char   s[256],*sp;
  char   c;
  long   i,j,NU,ffirst,flast;
  int    addspace,count,done,len,gotit,ncalv,ncalp,ncali;

  strcpy(s,"end-of-header"); sp = s;

  *nb   = 0;
  *np   = 0;
  *dt   = 0.;
  *t1   = 1.e+10;
  *ncal = 0;  

  done  = 0;
  count = 0;
  hp    = header;
  for(i=0; i<maxlength; i++){
     fgets(card,256,fin); 
     if(feof(fin)) return;
     cardp = card;
     addspace = 1;
     if(feof(fin)) exit(1);
     len  = strlen(card);
     done = Find(cardp,sp);
     if(!done){
        for(j=0; j<strlen(card); j++){
           c=card[j];
           if(isspace(c)){if(addspace){*hp++ = ' ';count++;addspace=0;}}
           else                       {*hp++ =  c ;count++;addspace=1;}
        }
        *hp = '\0';
     }
     if(done)break;
  }
  if(i==maxlength) return;

  *datap = ftell(fin);

  getI("nbytes = ",header,nb   ,1);
  getI("np = "    ,header,np   ,1);
  getR("dt = "    ,header,dt   ,1);
  getR("t1 = "    ,header,t1   ,1);


  if(*nb!=0){
     ffirst = ftell(fin); fseek(fin,0,2); 
     flast  = ftell(fin);
     *npcalc = (flast-ffirst)/(*nb);

     if((*npcalc!=(*np))&&(*npcalc>0)){
        badsize = 1;
     }
  }

  ncalv=0;
  for(i=0; i<6; i++){
     sprintf(s,"V%ld = ",i);
     if(getR(s,header,&V[i],0)) break; else ncalv++;
  }

  ncalp=0;
  for(i=0; i<6; i++){
     sprintf(s,"P%ld = ",i);
     if(getR(s,header,&P[i],0)) break; else ncalp++;
  }

  ncali=0;
  for(i=0; i<6; i++){
     sprintf(s,"I%ld = ",i);
     if(getR(s,header,&I[i],0)) break; else ncali++;
  }

  /*
  if(ncali==0){
     printf("The I1 & I0 parameters appear to be missing\n");
     printf("from the header of \"%s\"\n",Fname);
     printf("Values of I1=1.0 and I0=0.0 are being assumed.\n");
  }
  */

  if(!strcmp(type,"eu")){
     if(I[1] != 0.0) for(i=0; i<ncalp; i++) *(cal+i) = I[1]*P[i];
     else            for(i=0; i<ncalp; i++) *(cal+i) =      P[i]; 
     *cal += I[0];
     *ncal = ncalp;
  }
  else if(!strcmp(type,"eun")){
     for(i=0; i<ncalp; i++) *(cal+i) = P[i];
     *ncal = ncalp;
  }
  else if (!strcmp(type,"volts")){
     for(i=0; i<ncalv; i++) *(cal+i) = V[i];
     *ncal = ncalv;
  }
  else if (!strcmp(type,"counts")){
     *(cal+0) = 0.0;
     *(cal+1) = 1.0;
     *ncal    = 2;
  }
  else {
     printf("Asking for an improper type of calibration.  Sorry.\n");
     exit(1);
  }

  if((*nb==0)||(*dt==0.0)||(*t1>1.e9)){
     printf("Data appears to be missing from the header of \"%s\"\n",Fname);
     exit(1);
  }
}

void DoList()
{ int done,len,i;
  char card[256];

  done = 0;
  fseek(fin,0,0);

  printf("\n----------------------------------\n");
  printf("File Header Listing for \"%s\"\n\n",Fname);

  for(i=0; i<maxlength; i++){
     fgets(card,256,fin);
     printf("%s",card);
     if(!strncmp(card,"end-of-header",13)){
        printf("----------------------------------\n");
        return;
     }
  }
}

void DoShow()
{ 
  printf("  ");
  printf("%-12s"  ,Fname);
  printf("%10ld"  ,np   );
  printf("%11.3le",dt   );
  printf("%10.3lf",t1   );
  printf("%11.3lf",t2   );
  printf("%11.3le",V[0] );
  printf("%11.3le",V[1] );
  printf("%11.3le",P[0] );
  printf("%11.3le",P[1] );
  printf("%11.3le",I[0] );
  printf("%11.3le",I[1] );
  printf("\n");
}

void DoSummary()
{ double *dp,*d,rr;
  double mdev,sdev,svar,spl,mean,Max,Min,skew,kurt;
  double sum,ave,s2;
  long i,j,i1,i2,counts,NP;
  short    int  counts2;
  unsigned char counts1;
  unsigned char *rp,c;
  int      LastPos,Pos;
  long     ncross;
  double   zcross;

  i1 = 0;
  i2 = np;
  NP = np;

  fseek(fin,datap,0);

  if(ta!=tb){
     i1 =      (ta-t1)/dt;
     i2 = 1. + (tb-t1)/dt;
     NP = i2-i1;
     if((i1<0)||(i2<0)||(i2<i1)||(i2>np)){
        Pr("Apparent timing error!\n");
        Pr("\n");
        printf("File:  %s\n",Fname);
        printf("ta (requested) = %le\n",ta);
        printf("tb (requested) = %le\n",tb);
        printf("t1 (file)      = %le\n",t1);
        printf("t2 (file)      = %le\n",t2);
        exit(1);
     }
  }

  if(i1>0) fseek(fin,i1*nb,1);

  dp = (double *)malloc(sizeof(double)*NP);
  d  = dp;

  if(nb==2){
     rp = (char*)(&counts2);
     for(i=i1; i<i2; i++){
        fread(&counts2,nb,1,fin);
        if(feof(fin)){
           printf("Early end of file!\n");
           printf("File:  %s\n",Fname);
           exit(1);
        }
        c     = rp[0];  /* swap bytes */
        rp[0] = rp[1];
        rp[1] = c;
        j=ncal-1;
        rr=cal[j];
        while(j>0) rr = rr*counts2 + cal[--j];
        *d++ = rr;
     }   
  }
  else if(nb==1){
     for(i=i1; i<i2; i++){
        fread(&counts1,nb,1,fin);
        if(feof(fin)){
           printf("Early end of file!\n");
           printf("File:  %s\n",Fname);
           exit(1);
        }
        j=ncal-1;
        rr=cal[j];
        while(j>0) rr = rr*counts1 + cal[--j];
        *d++ = rr;
     }   
  }

  d   = dp;
  sum = 0.0;
  for(i=0; i<NP; i++) sum += *d++;
  ave = sum/NP;

  d   = dp;
  Min = Max = *d;
  LastPos = Pos = ((*d-ave) > 0.0);
  ncross  = 0;
  svar = skew = kurt = 0.0;
  for(i=0; i<NP; i++){
     if(*d > Max) Max = *d;
     if(*d < Min) Min = *d;
     mdev  = (*d++)-ave;

     Pos = (mdev>0.0);
     if(LastPos!=Pos){
        LastPos  =  Pos;
        ncross++;
     }

     svar += (s2  = mdev*mdev);
     skew += (s2 *= mdev);
     kurt += (s2 *= mdev);
  }
  zcross = ncross/(2.0*NP*dt);
  svar  /= (NP-1);
  sdev   = sqrt(svar);
  spl    = 20.*log10(sdev/2.9e-9);

  if (svar>0.0){
     skew /= (NP*svar*sdev);
     kurt /= (NP*svar*svar); kurt -= 3.0;
  }

  printf("  ");
  printf("%-12s"  ,Fname);
  printf("%13.5le",zcross);
  printf("%13.5le",ave);
  printf("%13.5le",sdev);
  printf("%13.5le",spl);
  printf("%13.5le",skew);
  printf("%13.5le",kurt);
  printf("%13.5le",Min);
  printf("%13.5le",Max);
  printf("\n");

  free(dp);
}

void DoSet()
{ char card[256],card1[256],card2[256],replace[256],s[256];
  int  i,len;
  long fpos;
  len = strlen(Key);

  fseek(fin,0,0);

  for(i=0; i<maxlength; i++){
     fpos = ftell(fin);
     fgets(card,256,fin);
     strcpy(card2,card);
     strcpy(card1,strtok(card2," 	="));
     if(!strcmp(card1,Key)){
        strcpy(replace,Key);
        strcat(replace,"	=	");

        if(!strncmp(Key,"tag",3)){
           strcpy(s,"\"");
           strcat(s,Value);
           strcat(s,"\"");
        }
        else{
           strcpy(s,Value);
        }

        if(strlen(replace)+strlen(s) > (strlen(card)-1)){
           card[strlen(card)-1] = '\0';
           printf("\n------------------------------\n");
           printf("Replacement text will not fit!\n");
           printf("File:  %s\n",Fname);
           printf("Header Entry:  \"%s\"\n",card);
           printf("------------------------------\n");
           exit(1);
        }
        else{
           strcat(replace,"                                          ");
           strcat(replace,"                                          ");
           strcat(replace,"                                          ");
           replace[strlen(card)-strlen(s)-1] = '\0';
           strcat(replace,s);
           fseek(fin,fpos,0);
           fprintf(fin,"%s\n",replace);
        }
        return;
     }
  }
  printf("File:\"%s\"   Key = \"%s\" not found!\n",Fname,Key);
}

void DoAdd()
{ char card[256],card1[256],card2[256],replace[256],s[256];
  char c;
  int  i,len;
  long fpos;
  len = strlen(Key);

  sprintf(FnameOut,"%s.ahead",Fname);
  if ((fout=fopen(FnameOut,"wb"))==NULL){
     printf("Unable to open outfile file \"%s\"\n",FnameOut);
     exit(1);
  }

  fseek(fin,0,0);

  fgets(card,256,fin);
  while(strncmp(card,"end-of-header",13)){
     fputs(card,fout);
     fgets(card,256,fin);
  }
  fprintf(fout,"%s	=	%s\n",Key,Value);
  fputs(card,fout);

  c = fgetc(fin);
  while(!feof(fin)){
     fputc(c,fout);
     c = fgetc(fin);
  }
  fclose(fout);
  return;
}

main(argc,argv)
int  argc;
char *argv[];
{ struct signal *s;
  double *t,tr;
  double r,rr,rtim,rte,tadj;
  char finame[256],foname[256],card[256],*cardp;
  char typ,nbytes,*hp;
  char c,st[256];
  long i,ne,NU,data2,i1,npold,mask;
  long data,nte,tim;
  unsigned int sl,sf,si;
  unsigned char Signed;
  int  j,te,failure,readcheck;
  char opentype[256];

  if(argc==1) message();

  init();

  strcpy(opentype,"rb");

  for(i=1; i<argc; i++){
     if(*argv[i] == '-'){
        if(!strcmp(argv[i]+1,"list")){
           doList    = 1;
           doSummary = 0;
           doShow    = 0;
           doSet     = 0;
           doAdd     = 0;
	   doNp      = 0;
        }
        else if(!strcmp(argv[i]+1,"show")){
           doList    = 0;
           doSummary = 0;
           doShow    = 1;
           doSet     = 0;
           doAdd     = 0;
	   doNp      = 0;
        }
        else if(!strcmp(argv[i]+1,"summary")){
           doList    = 0;
           doSummary = 1;
           doShow    = 0;
           doSet     = 0;
           doAdd     = 0;
	   doNp      = 0;
        }
        else if(!strncmp(argv[i]+1,"set",3)){
           doList    = 0;
           doSummary = 0;
           doShow    = 0;
           doSet     = 1;
           doAdd     = 0;
	   doNp      = 0;
           strcpy(opentype,"rb+");
           strcpy(card,argv[i]);
           strtok(card,":");
           strcpy(Key,strtok(NULL,"="));
           strcpy(Value,strtok(NULL,"="));
        }
        else if(!strncmp(argv[i]+1,"add",3)){
           doList    = 0;
           doSummary = 0;
           doShow    = 0;
           doSet     = 0;
           doAdd     = 1;
	   doNp      = 0;
           strcpy(opentype,"rb");
           strcpy(card,argv[i]);
           strtok(card,":");
           strcpy(Key,strtok(NULL,"="));
           strcpy(Value,strtok(NULL,"="));
        }
        else if(!strcmp(argv[i]+1,"fixnp")){
           strcpy(opentype,"rb+");
           doList    = 0;
           doSummary = 0;
           doShow    = 0;
           doSet     = 0;
           doAdd     = 0;
	   doNp      = 1;
        }
        else if(!strncmp(argv[i]+1,"start",5)){
           sscanf(argv[i],"-start:%le",&ta);
        }
        else if(!strncmp(argv[i]+1,"end",3)){
           sscanf(argv[i],"-end:%le",&tb);
        }
        else if(!strncmp(argv[i]+1,"units",5)){
           sscanf(argv[i],"-units:%s",Units);
           if(!strcmp(Units,"eu")) { 
              doEu = 1; doEun=0; doCounts=0; doVolts=0; 
           }
           else if(!strcmp(Units,"eun")) { 
              doEu = 0; doEun=1; doCounts=0; doVolts=0; 
           }
           else if(!strcmp(Units,"counts")) { 
              doEu = 0; doEun=0; doCounts=1; doVolts=0; 
           }
           else if(!strcmp(Units,"volts")) { 
              doEu = 0; doEun=0; doCounts=0; doVolts=1; 
           }
           else{
              printf("\n------------------------------------\n");
              printf("Don't understand these units: %s\n",Units);
              printf("Try one of the following:\n\n");
              printf("   eu eun volts counts\n\n");
              printf("and you will be much happier :-)\n");
              printf("------------------------------------\n");
              exit(1);
           }
        }
        else{
           printf("\n------------------------------------\n");
           printf("Don't understand this option: %s\n",argv[i]);
           printf("------------------------------------\n");
           message();
        }
     }
  }

  if(doShow){
     printf("  Contents of Aftermath Ascii File Headers:\n\n");

     printf("  ");
     printf("%-12s"," File Name");
     printf("%10s" ,"Length "   );
     printf("%11s" ,"Delta-t "  );
     printf("%10s" ,"Start  "   );
     printf("%11s" ,"End  "     );
     printf("%11s" ,"V0  "      );
     printf("%11s" ,"V1  "      );
     printf("%11s" ,"P0  "      );
     printf("%11s" ,"P1  "      );
     printf("%11s" ,"I0  "      );
     printf("%11s" ,"I1  "      );
     printf("\n");

     printf("  ");
     printf("%-12s","-----------");
     printf("%10s" ,"---------"  );
     printf("%11s" ,"----------" );
     printf("%10s" ,"---------"  );
     printf("%11s" ,"----------" );
     printf("%11s" ,"----------" );
     printf("%11s" ,"----------" );
     printf("%11s" ,"----------" );
     printf("%11s" ,"----------" );
     printf("%11s" ,"----------" );
     printf("%11s" ,"----------" );
     printf("\n");   
  }
  else if(doSummary){
     printf("  Summary of Aftermath Data Files:\n");
     printf("  Calibration Type:     %s\n"    ,Units);
     if(ta==tb){
        printf("  Analysis start time:  Start of file\n"  ,ta);
        printf("  Analysis end time:    End of file\n\n",tb);
     }
     else{
        printf("  Analysis start time:  %.3f\n"  ,ta);
        printf("  Analysis end time:    %.3f\n\n",tb);
     }
     printf("  ");
     printf("%-12s"," File Name");
     printf("%13s" ,"Freq(zc)  ");
     printf("%13s" ,"Mean  ");
     printf("%13s" ,"Std Dev  ");
     printf("%13s" ,"SPL (dB)  ");
     printf("%13s" ,"Skewness  ");
     printf("%13s" ,"Kurtosis  ");
     printf("%13s" ,"Minimum  ");
     printf("%13s" ,"Maximum  ");
     printf("\n");
     printf("  ");

     printf("%-12s","-----------");
     printf("%13s" ,"------------");
     printf("%13s" ,"------------");
     printf("%13s" ,"------------");
     printf("%13s" ,"------------");
     printf("%13s" ,"------------");
     printf("%13s" ,"------------");
     printf("%13s" ,"------------");
     printf("%13s" ,"------------");
     printf("\n");
  }

  fin = NULL; 
  for(i=1; i<argc; i++){
     if(*argv[i] != '-'){

        strcpy(Fname,argv[i]);
        if (fin!=NULL) fclose(fin);
        if ((fin=fopen(Fname,opentype))==NULL){
           printf("Unable to open \"%s\"\n",Fname);
           exit(1);
        }

        getAheader(&nb,&np,&npcalc,&dt,&t1,&ncal,cal,tag,Units,&datap);

        t2 = t1 + ((np-1)*dt);

        if((nb!=0)&&(np!=0)){
           if(doList){
              DoList();
           }
           else if(doShow){
              SizeExit();
              DoShow();
              fclose(fin);
           }
           else if(doSummary){
              SizeExit();
              if(npcalc>0) DoSummary();
              else         fclose(fin);
           }
        }

        if(doNp){
           strcpy(Key,"np");
           sprintf(Value,"%ld",npcalc);
           DoSet();
        }
        if(doSet){
           DoSet();
        }
        if(doAdd){
           DoAdd();
        }

     }
  }

}
