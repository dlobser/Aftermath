/***************************************
 Copyright 2015, by Greg Lobser as an
 unpublished work. All rights reserved.
 ***************************************/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
// #include <malloc.h>
#include <dirent.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include "global.h"
#include "errormsg.h"
#include "amtypes.h"
#include "ClassStringP.h"
#include "ClassRoot.h"
#include "ClassOMatrix.h"
#include "ClassList.h"
#include "am.h"
#include "lex.h"

DictP    dictstr;
MessageP dostr;

char S[KSTR+1];

void ClassStringInit()
{ dostr = (MessageP)malloc(sizeof(*dostr));

  dostr->get    = getstr;
  dostr->put    = putstr;
  dostr->prn    = prnstr;
  dostr->id     = idstr;
  dostr->exc    = excstr;
  dostr->ctx    = ctxstr;
  dostr->cmp    = cmpstr;

  dictstr     = dcobj1(NULL,NULL,NULL);

  dcinstall("+"                 ,doexec,stringappend   ,dictstr);
  dcinstall("/"                 ,doexec,stringtoken    ,dictstr);
  dcinstall("ascii"             ,doexec,strascii       ,dictstr);
  dcinstall("bindec"            ,doexec,bindec         ,dictstr);
  dcinstall("copyedits"         ,doexec,copyedits      ,dictstr);  /*HELP*/
  dcinstall("cut"               ,doexec,stringcut      ,dictstr);
  dcinstall("efind"             ,doexec,mtrxefind      ,dictstr);
  dcinstall("elist"             ,doexec,mtrxelist      ,dictstr);
  dcinstall("enmatrices"        ,doexec,mtrxenmatrices ,dictstr);
  dcinstall("expandampath"      ,doexec,expandampath   ,dictstr);
  dcinstall("file?"             ,doexec,fileexist      ,dictstr);
  dcinstall("find"              ,doexec,stringfind     ,dictstr);
  dcinstall("findeach"          ,doexec,stringfindeach ,dictstr);
  dcinstall("findi"             ,doexec,stringfindi    ,dictstr);
  dcinstall("getenv"            ,doexec,environment    ,dictstr);
  dcinstall("hexdec"            ,doexec,hexdec         ,dictstr);
  dcinstall("hms"               ,doexec,hms            ,dictstr);
  dcinstall("incheck"           ,doexec,incheckstr     ,dictstr);
  dcinstall("index"             ,doexec,stringindex    ,dictstr);
  dcinstall("interpret"         ,doexec,interpretstr   ,dictstr);
  dcinstall("infile"            ,doexec,intxtfile      ,dictstr);
  dcinstall("length"            ,doexec,stringlen      ,dictstr);
  dcinstall("load"              ,doexec,doload         ,dictstr);
  dcinstall("Load"              ,doexec,doreload       ,dictstr);
  dcinstall("logfile"           ,doexec,dologfile      ,dictstr);
  dcinstall("lower"             ,doexec,stringlower    ,dictstr);
  dcinstall("message"           ,doexec,stringmessage  ,dictstr);
  dcinstall("number?"           ,doexec,stringifnumber ,dictstr);
  dcinstall("out"               ,doexec,writetxt       ,dictstr);
  dcinstall("outfile"           ,doexec,outtxtfile     ,dictstr);
  dcinstall("outs"              ,doexec,writestr       ,dictstr);
  dcinstall("printf"            ,doexec,doprintf       ,dictstr);
  dcinstall("recentfm"          ,doexec,stringrecentfm ,dictstr);
  dcinstall("recentfc"          ,doexec,stringrecentfc ,dictstr);
  dcinstall("recentdm"          ,doexec,stringrecentdm ,dictstr);
  dcinstall("recentdc"          ,doexec,stringrecentdc ,dictstr);
  dcinstall("replace"           ,doexec,stringreplace  ,dictstr);
  dcinstall("replacenp"         ,doexec,stringreplacenp,dictstr);
  dcinstall("strip"             ,doexec,stringstrip    ,dictstr);
  dcinstall("stripall"          ,doexec,stringstripall ,dictstr);
  dcinstall("stripleft"         ,doexec,stringstripl   ,dictstr);
  dcinstall("stripright"        ,doexec,stringstripr   ,dictstr);
  dcinstall("system"            ,doexec,dosystem       ,dictstr);
  dcinstall("upper"             ,doexec,stringupper    ,dictstr);
  dcinstall("view"              ,doexec,stringview     ,dictexec);

  dcinstall("lex"               ,doexec,dolex          ,dictstr);
}

/********** String Methods **********/

void getstr(d)
CharP d;
{ CharP s;
  Long  l;
  s = (cp)(spd(sp));
  strncpy(d,s,KSTR); 
}

void putstr(d)
CharP *d;
{ int l;
  sp++;
  l = strlen(*d);
  if (l==0) l=1;
  if (l>KSTR) l=KSTR;
  strncpy((char*)(stk+sp),(char*)(*d),KSTR);
  sp += 1 + (l-1)/sizeof(stk);
  *d = NULL;
}

void excstr(c,d)
MessageP c;
CharP    d;
{ CharP s;
  Long  l;
  LongP i1,i2;
  if (storing){
     if(addstoring){
        push(c,d);
        swap();
        stringappend();
     }

     i1 = (LongP)(*(stk+sp-1));
     i2 = (LongP) c;
     if (i1==i2){
        s = (cp)(spd(sp));
        strncpy(d,s,KSTR);
        pop();
     }
     else wrongtype("string")
     if(rstoring) push(c,d);
  }
  else{
     Lastc = c;
     Lastd = d;
     push(c,d);
  }
  clearStoring();
}

CharP prnstr()
{ static char s[1024],s1[1024];

  strcpy(s1,(char*)spd(sp)); s1[KSTR-3] = '\0';
  sprintf(s,"\"%s\"",s1);
  return(s);
}

CharP idstr()
{ return("string"); }

struct dict *ctxstr()
{ return(dictstr); }

Long  cmpstr()
{ CharP s0,s1;
  s0 = (CharP) spd(sp);
  s1 = (CharP) spd(spi(1,sp));
  pop(); pop();
  return(strcmp(s1,s0));
}

/********** Local Functions **********/
/********** Installed Functions **********/

/*h#f*/ void dologfile()
/*h# Open a file for logging an Aftermath session. If the file already
  h# exists it will be overwritten. When logging is turned on, commands are
  h# written to the file along with most output that is displayed to the
  h# screen. After a logging file has been opened, logging is then turned
  h# on with the command "logon" and turned off with the command "logoff".*/

{ char fname[KSTR];

  get(fname); pop();  /*h#i(string:fname)Path name of the logging file*/

  logfile = fopen(fname,"wb");
  logging = 1;
}

/*h#f*/ void bindec()
/*h# Convert from binary (in a string) to a decimal number*/
{ Long i,j;
  char s[KSTR];
  CharP sp;

  get(s); pop();                  /*h#i(string:s)Binary representation*/

  sp = s;
  j=0;
  for (i=0; i<strlen(s); i++) {
     j <<= 1;
     if (*sp++ == '1') j|=1;
  }
  Resultpi(doint,&j);                 /*h#o(int:d)Decimal number*/
}

/*h#f*/ void hexdec()
/*h# Convert from hex (in a string) to a decimal number*/
{ Long i,j;
  char s[KSTR];
  CharP sp;

  get(s); pop();                  /*h#i(string:s)Hexadecimal representation*/

  sscanf(s,"%lx",&j);

  Resultpi(doint,&j);                 /*h#o(int:d)Decimal number*/
}

/*h#f*/ void strascii()
/*h# Return the ascii code for the first character of a string.*/
{ Long i;
  char s[KSTR];

  get(s); pop(); /*h#i(string:s)*/

  if(strlen(s)==0) i = 0;
  else             i = (Long)(s[0]);

  Resultpi(doint,&i); /*h#o(int:d)Ascii code*/
}

/*h#f*/ void copyedits()
/*h# This command is waiting for further documentation.*/
{ char fname[KSTR],fnamein[KSTR],cmd[KSTR];

  get(fnamein); pop(); /*h#i(string:fnamein)*/

  strcpy(fname,fnamein);
  sprintf(cmd,"rcp %s.e .",fname);
  system(cmd);
  LocalEdits = 1;
}

/*h#f*/ void doload()
/*h# Open an Aftermath source file. The contents of the file will be
  h# interpreted as if it had been typed in at the keyboard. The name of
  h# the file is required to end with the characters ".am". These are
  h# normally not included, since they are appended automatically. For
  h# example, the following two are equivalent:
  h#
  h# Example: "ClassInput"    load
  h#          "ClassInput.am" load
  h#
  h# Source files may also contain commands to load other source files.
  h# Aftermath keeps track of which files have been loaded, and if an
  h# attempt is made to load a file again, the file is not reloaded. This
  h# makes it possible for multiple files to access common source files.*/

{ char  fname[KSTR],fname2[KSTR],card[KSTR];
  char  st[KSTR];
  CharP s;
  Long   i;

  get(fname2); pop();  /*h#i(string:fname)Path name of the source file*/
  strcpy(card,":");
  strcat(card,fname2);
  if(!lookup(card,names)){
     FileStack(1,fname2);
     if (datfil==NULL){
        sprintf(st,"File %s not found! Stopping.\n",datfilname);
        printa(st);
        dostop();
     }
     else{
        newline = fnewline;
        install(card,&names);
        if(!background){
	   if(!Debug){
              printf("Interpreting \"");
              for(i=1; i<filesp; i++) printf(".");
              printf("%s\"\n",fname2);
           }
        }
     }
  }
}

/*h#f*/ void doreload()
/*h# Normally, with the "load" command, a source file can not be loaded, or
  h# interpreted more than once. This command forces the file to be
  h# reinterpreted. This does require some care, however. Execution will be
  h# stopped if names are defined which have already been
  h# defined. Normally, source files which are reloaded will reset values
  h# of already existing variables.*/

{ char  fname[KSTR],fname2[KSTR],card[KSTR];
  char  st[KSTR];
  CharP s;
  Long   i;

  get(fname2); pop(); /*h#i(string:fname)Path name of the source file*/

  FileStack(1,fname2);
  if (datfil==NULL){
     sprintf(st,"File %s not found!\n",datfilname);
     printa(st);
  }
  else{
     newline = fnewline;
     if(!background){
        if(!Debug){
           printf("Interpreting \"");
           for(i=1; i<filesp; i++) printf(".");
           printf("%s\"\n",fname2);
        }
     }
  }
}

/*h#f*/ void doprintf()
/*h# Write a string to the standard output*/

{ char s[KSTR];

  get(s); pop();    /*h#i{string:s)*/
  printf("%s\n",s);
}

/*h#f*/ void environment()
/*h# Return the value of an environmental variable in the current
  h# Unix environment.
  h#
  h# Example: "EDITOR" getenv  (returns "emacs") */

{ char vin[KSTR],vout[KSTR];
  CharP s;

  get(vin); pop();            /*h#i(string:var)*/

  if ((s=getenv(vin))!=NULL){
     if(strlen(s)>255){
        s[252] = 0;
        strcat(s,"...");
     }
     strcpy(vout,s);
     Resultps(dostr,vout);        /*h#o(string:vout)Current value of (var)*/
  }
  else Resultps(dostr,"");
}

/*h#f*/ void mtrxefind()
/*h# Check the existence of a matrix in an 'e' matrix file. If found,
  h# return the matrix dimensions.
  h#
  h# Example:  "x.dat" "matrix_name" efind */
{ Long    i,nr,nc,n,zero;
  char    mname[KSTR];
  double  xo,dx;
  FILE   *fp;
  char    Fname[KSTR+1],Mname[KSTR+1],Mfind[KSTR+1],Magic[KSTR+1];
  Long    position,position1,position2,ksize;
  int     wsize;
  int     found;

  get(Mfind); pop(); /*h#i(string:Mfind)*/
  get(Fname); pop(); /*h#i(string:Fname)*/

  zero = 0;

  fp    = fopen(Fname,"rb");

  fseek(fp,0,0);
  Fgets(Magic,KSTR,fp);
  if(strcmp(Magic,"ESC")){
     sprintf(S,"This matrix file is not an aftermath 'e' matrix file."); printm(S);
     dostop();
     return;
  }
  fread(&position,sizeof(Long),1,fp);

  found = 0;
  while(position && !found){
     Fgets(Mname,KSTR,fp);
     fread(&ksize,sizeof(Long),1,fp);
     fread(&wsize,sizeof(int ),1,fp);
     fread(&nr   ,sizeof(Long),1,fp);
     fread(&nc   ,sizeof(Long),1,fp);

     if((nr>0)&&(nc>0)){
        if(!strcmp(Mfind,Mname)){
           found = 1;
           push(doint,&nr);
           push(doint,&nc);
        }
     }
     fseek(fp,position,0);
     fread(&position,sizeof(Long),1,fp);
  }
  fclose(fp);
  Resultpi(doboolean,&found); /*h#o(boolean:found)*/

}

/*h#f*/ void mtrxelist()
/*h# Listing of matrices in an 'e' matrix file.
  h#
  h# Example:  "x.dat" elist */
{ Long    i,nr,nc,n,zero;
  char    mname[KSTR];
  double  xo,dx;
  FILE   *fp;
  char    Fname[KSTR+1],Mname[KSTR+1],Magic[KSTR+1];
  Long    position,position1,position2,ksize;
  int     wsize;
  int     found;

  get(Fname); pop(); /*h#i(string:Fname)*/

  zero = 0;

  fp    = fopen(Fname,"rb");

  fseek(fp,0,0);
  Fgets(Magic,KSTR,fp);
  if(strcmp(Magic,"ESC")){
     sprintf(S,"This matrix file is not an aftermath 'e' matrix file."); printm(S);
     dostop();
     return;
  }

  i=0;
  Fread(&position,sizeof(Long),1,fp);
  while(position){
     Fgets(Mname,KSTR,fp);
     Fread(&ksize,sizeof(Long),1,fp);
     Fread(&wsize,sizeof(int ),1,fp);
     Fread(&nr   ,sizeof(Long),1,fp);
     Fread(&nc   ,sizeof(Long),1,fp);

     if((nr>0)&&(nc>0)){
        if(wsize==sizeof(double)) sprintf(S,"%5ld:  %5ld %5ld d [%s]",i,nr,nc,Mname);
        else                      sprintf(S,"%5ld:  %5ld %5ld f [%s]",i,nr,nc,Mname);
        if(printm(S)) return;
     }
     fseek(fp,position,0);
     Fread(&position,sizeof(Long),1,fp);
     i++;
  }

  fclose(fp);

}

/*h#f*/ void mtrxenmatrices()
/*h# Count the number of matrices in an 'e' matrix file.
  h#
  h# Example:  "x.dat" enmatrices */
{
  Long     n;
  FILE    *fp;
  char     Fname[KSTR+1],Magic[KSTR+1];
  Long     position;

  get(Fname);    pop(); /*h#i(string:Fname)*/
  
  fp = fopen(Fname,"rb");

  fseek(fp,0,0);
  Fgets(Magic,KSTR,fp);
  if(strcmp(Magic,"ESC")){
     sprintf(S,"This matrix file is not an escape matrix file."); printm(S);
     dostop();
     return;
  }

  Fread(&position,sizeof(Long),1,fp);

  n=0;
  while(position){
     n++;
     fseek(fp,position,0);
     Fread(&position,sizeof(Long),1,fp);
  }
  Resultpi(doint,&n); /*h#o (int:n)# matrices*/

  fclose(fp);

}

/*h#f*/ void expandampath()
/*h# Search for a file within AMPATH and AMPATHX and
     return the expanded path/filename.*/
{ static int result;
  char PATH[KSTR],AMpath[KSTR],AMpathx[KSTR],*pp,*ap,*vp;
  char     Fname[KSTR+1],Fname2[KSTR+1],Magic[KSTR+1];
  Long      T=1;
  Long      F=0;
  int      i,k;
  FILE    *fp;

  get(Fname);    pop(); /*h#i(string:Fname)*/
  
  k = 0;
  while((result=AMopen(Fname,Fname2,k,&fp))==0) k++;

  if(result>0){
     Resultps(dostr,Fname2); /*h#o(string:Fname)*/
     Resultpi(doboolean,&T);  /*h#o(boolean:test)*/
  }
  else{
     Resultpi(doboolean,&F);  /*h#o(boolean:test)*/
  }

}

/*h#f*/ void fileexist()
/*h# Check on the existence of a file.*/
{ FILE  *scratch;
  char   s[KSTR];
  Long   fe;

  get(s); pop();  /*h#i(string:s)Path name of the file*/

  fe=0;
  scratch = NULL;

  if ((scratch = fopen(s,"rb"))!=NULL) fe=1;

  Resultpi(doboolean,&fe); /*h#o(boolean:fe)true if the file was found*/
  if(scratch!=NULL) fclose(scratch);
}

/*h#f*/ void hms()
/*h# Convert from seconds to hours, minutes, and seconds. There is also
  h# a function by the same name that converts from hours, minutes, and
  h# seconds to seconds.
  h#
  h# Example: 34215.1230    hms  (returns "9:30:15.123")
  h#          "9:30:15.123" hms  (returns 34215.1230)    */
{ Long hr,tmin;
  double sec,time1;
  char s[KSTR];

  get(s); pop();  /*h#i(string:s)hours, minutes, seconds*/

  sscanf(s,"%ld:%ld:%lf",&hr,&tmin,&sec);
  time1 = (((60.*hr)+tmin)*60.)+sec;
  Resultpr(doreal,&time1); /*h#o(real:time)seconds*/
}

/*h#f*/ void stringindex()
/*h# This function allows for either writing to or reading from a string.*/
{ char s1[KSTR],s2[KSTR],s3[KSTR],range[KSTR];
  char sa[KSTR],sb[KSTR];
  CharP sp1,sp2,sp3;
  Long   i,i1,i2,in,len,icolon;

  if (AssertItem(0,1,dostr))          StackError("string","index");
  if (AssertItem(1,2,doint,dostr))    StackError("string","index");
  
  get(&s2); pop(); /*h#iA3b2(string:s2)*/

  if(!AssertItem(0,1,doint)){
     get(&in); pop(); /*h#iA2b1(int:i)*/
     len = strlen(s2);
     if(in<0) in += len;

     if((in>(len-1))||(in<0)){
        printf("Index (%ld) is out of range.\n",in);
        ioerror=1; 
        dostop();
     }
     sp2 = s2+in;

     if (storing) {
       get(&s1); pop(); /*h#iA1(string:s1)*/
       sp1 = s1;
       strncpy(sa,s2,in);                   sa[in]              = 0;
       strncpy(sb,s2+in+1,strlen(s2)-in-1); sb[strlen(s2)-in-1] = 0;
       strcat(sa,s1);
       strcat(sa,sb);

       for(i=0; i<strlen(s1); i++) *sp2++ = *sp1++;
       if(in+strlen(s1) > len) *sp2 = 0;
       storing = 0;
       strncpy(Lastd,sa,KSTR);
       Result(dostr,sa); /*h@ob1(string:s2)*/

     }
     else {
       sp3 = s3;
       *sp3++ = *sp2;
       *sp3   = 0;
       Resultps(dostr,s3); /*h#ob1(string:s3)*/
     }
  }
  else{
     get(&range); pop(); /*h#iA2b1(string:range)*/

     sa[0]=0;
     sb[0]=0;
     icolon = strchr(range,':')-range;
     strncpy(sa,range,icolon);                          sa[icolon]                 = 0;
     strncpy(sb,range+icolon+1,strlen(range)-icolon-1); sb[strlen(range)-icolon-1] = 0;

     if(strlen(sa)>0) sscanf(sa,"%ld",&i1); else i1 = 0;
     if(strlen(sb)>0) sscanf(sb,"%ld",&i2); else i2 = strlen(s2)-1;

     len = strlen(s2);

     if(i1<0)   i1 += len;
     if(i2<0)   i2 += len;
     if(i1>i2){ i=i1; i1=i2; i2=i; }

     if((i2>(len-1))||(i1<0)||(i1>i2)){
        printa("Range of indices is out of range.\n");
        ioerror=1; 
        dostop();
     }

     sp2 = s2;

     if (storing) {
       get(&s1); pop(); /*h#iA1(string:s1)*/
       sp1 = s1;

       strncpy(sa,s2,i1);                   sa[i1]              = 0;
       strncpy(sb,s2+i2+1,strlen(s2)-i2-1); sb[strlen(s2)-i2-1] = 0;
       strcat(sa,s1);
       strcat(sa,sb);
       storing = 0;
       strncpy(Lastd,sa,KSTR);
       Result(dostr,sa); /*h@ob1(string:s2)*/
     }
     else {
       sp3 = s3;
       for(i=i1; i<=i2; i++) *sp3++ = *(sp2+i);
       *sp3   = 0;
       Resultps(dostr,s3); /*h#ob1(string:s3)*/
     }
  }
}

/*h#f*/ void incheckstr()
/*h# Check the next line of an input text file without
  h# actually advancing into the file.
  h#
  h# Example: "End-of-file" incheck*/
{ char s1[KSTR],s2[KSTR];
  Long t=1;
  Long f=0;
  Long pos,n;

  get(s1); pop();  /*h#i(string:s)Contains an Aftermath command*/

  if (txtin==NULL) Resultps(doboolean,&f);
  else {
     pos = ftell(txtin);

     n = strlen(s1);
     s2[0] = 0;
     fread(s2,1,n,txtin);
     s2[n]=0;
     if(!strcmp(s1,s2)) push(doboolean,&t); /*h#o(boolean:t)*/
     else               push(doboolean,&f); /*h#o(boolean:f)*/

     fseek(txtin,pos,0);
  }
}

/*h#f*/ void interpretstr()
/*h# Interpret the contents of a string as if it had been typed 
  h# directly at the keyboard.
  h#
  h# Example: "2.0 sqrt" interpret  (returns 1.4142)*/
{ char s[KSTR];

  get(s); pop();  /*h#i(string:s)Contains an Aftermath command*/

  lexExecString(s);
}

/*h#f*/ void intxtfile()
/*h# Open an ascii file for input. Subsequent reading from the file is
  h# accomplished with the command "in". The file is closed with the
  h# command "closein". The file is closed automatically if any
  h# errors are encountered in execution.*/

{ char s[KSTR];

  get(s); pop(); /*h#i(string:fname)File path name*/

  if ((txtin = fopen(s,"rb"))==NULL) {
     printa("Unable to open input text file.\n");
     dostop();
  }
  ifinclosed=0;
}

/*h#f*/ void outtxtfile()
/*h# Open an ascii file for output. If the file already exists, it will be
  h# overwritten. Text is then written to the file with the command "out",
  h# and the file can be closed witht he command "closeout".*/

{ char s[KSTR];

  get(s); pop();

  if ((txtout = fopen(s,"wb"))==NULL) {
     printa("Unable to open output text file.\n");
     dostop();
  }
}

/*h#f*/ void stringappend()
/*h# Concatenate two strings. For example,
  h#
  h#    "Hello, " "World" +   (returns "Hello, World")*/
{ char s1[KSTR],s2[KSTR];
  int  n;

  get(s2); pop();             /*h#i(string:s2)*/
  get(s1); pop();             /*h#i(string:s1)*/
  n = KSTR-strlen(s1);
  if(n>0) strncat(s1,s2,n);
  Resultps(dostr,s1);             /*h#o(string:s3)Concatenation of s1 & s2*/
} 

/*h#f*/ void stringcut()
/*h# Extract a subsstring from a string. Indexing starts at zero.
  h#
  h# Example: 2 4 "123456" cut   (returns "345")*/
{ char s1[KSTR],s2[KSTR];
  Long i1,i2,n;

  if (AssertStack(3,doint,doint,dostr)) StackError("string","cut");

  get(s1);  pop();  /*h#i(string:s)*/
  get(&i2); pop();  /*h#i(int:i2)Second index into s*/
  get(&i1); pop();  /*h#i(int:i1)First index into s*/

  strcpy(s2,s1+i1);
  n = i2-i1+1;
  if (n<strlen(s2)) *(s2+i2-i1+1) = '\0';
  Resultps(dostr,s2);   /*h#o(string:s2)The extracted substring*/
}

/*h#f*/ void stringfind()
/*h# Locate string (s2) within another string (s1).*/
{ char s1[KSTR],s2[KSTR];
  CharP s;
  Long   t;

  if (AssertStack(2,dostr,dostr)) StackError("string","find");

  get(s2); pop(); /*h#i(string:s2)*/
  get(s1); pop(); /*h#i(string:s1)*/

  s = strstr(s1,s2);
  if(s==NULL) t=0; else t=1;
  Resultpi(doboolean,&t);  /*h#o(boolean:t)True if s2 was found in s1*/
}

/*h#f*/ void stringfindi()
/*h# Locate string (s2) within another string (s1) and return its location.*/
{ char s1[KSTR],s2[KSTR];
  CharP s;
  Long   t,i;

  if (AssertStack(2,dostr,dostr)) StackError("string","find");

  get(s2); pop(); /*h#i(string:s2)*/
  get(s1); pop(); /*h#i(string:s1)*/

  s = strstr(s1,s2);
  if(s==NULL) i=-1; else i = s-s1;
  Resultpi(doint,&i);  /*h#o(integer:i)position of s2 in s1, -1 if not found*/
}

/*h#f*/ void stringfindeach()
/*h# Locate each character of string (s2) within another string (s1).*/
{ char s1[KSTR],s2[KSTR],s3[KSTR];
  CharP s;
  Long   t;
  long  i,n;

  if (AssertStack(2,dostr,dostr)) StackError("string","find");

  get(s2); pop(); /*h#i(string:s2)*/
  get(s1); pop(); /*h#i(string:s1)*/
  n = strlen(s2);

  strcpy(s3," ");
  t = 1;
  for(i=0; i<n; i++){
     s3[ 0 ] = s2[ i ];
     s = strstr(s1,s3);
     t = t && (s!=NULL);
  }
  Resultpi(doboolean,&t);  /*h#o(boolean:t)True if s2 was found in s1*/
}

/*h#f*/ void stringlen()
/*h# Return the length of a string.*/

{ Long n;
  n = strlen((char*)(spd(sp))); /*h#i(string:s)*/
  pop();
  Resultpi(doint,&n);      /*h#o(int:n)String length*/
}

/*h#f*/ void stringlower()
/*h# Change all characters in a string to lower case, if applicable.*/

{ char s[KSTR];
  CharP sp;

  get(s); pop();  /*h#i(string:s)*/

  sp = s;
  while(*sp!='\0'){ if (isupper(*sp)) *sp=tolower(*sp); sp++; }
  Resultps(dostr,s);  /*h#o(string:s)String is modified and returned.*/
}

/*h#f*/ void stringmessage()
/*h# Move a string into the message buffer. The message buffer is then
  h# displayed with paging. With the Aftermath gui interface, the text is
  h# displayed in the command window.*/

{ char st[KSTR];

  sprintf(st,"%s",(char*)spd(sp));  /*h#i(string:s)String to be moved.*/
  if(printm(st)) dostop();
  pop();
}

/*h#f*/ void stringifnumber()
/*h#Check if a string is a number, i.e. it follows a pattern up to
  h#-1.234567890e+2 */
{ char st[KSTR];
  char *del_plus = "-+";
  char *del_deci = ".";
  char *del_digi = "0123456789";
  char *del_e    = "eE";

  char *del1        = "-+.0123456789";
  char *del_pls     = ".0123456789";
  char *del_dot     = "0123456789";
  char *del_dig     = ".0123456789";
  char *del_digdot  = "0123456789eE";
  char *del_digdote = "0123456789";
  char *del_short   = ".+-eE";
  char *del;
  
  Long  fn;
  int  c;
  int  i,n;
  int  ifpls,ifdot,ife;

  get(st); pop(); /*h#i(string:st)*/

  n     = strlen(st);
  fn    = 1;
  del   = del1;
  ifpls = ifdot = ife = 0;

  for(i=0; i<n; i++){
     c = st[i];
     if(strchr(del,c)==0) fn=0;
     else{
        if(!ifpls){
           ifpls = 1;
           if(     strchr(del_plus,c)!=0){ del = del_pls;              }
           else if(strchr(del_deci,c)!=0){ del = del_dot;     ifdot=1; }
           else                          { del = del_dig;              }
        }
        else if(!ifdot){
           if(     strchr(del_deci,c)!=0){ del = del_digdot;  ifdot=1; }
        }
        else if(!ife){
           if(strchr(del_e,c)!=0){
              del = del_digdote; ife  =1;
              if(n-i < 2) fn = 0;
              else{ c = st[i+1]; if(strchr(del_plus,c)!=0) i++;
                    c = st[i+1]; if(strchr(del_digdote,c)==0) fn=0;
                    i++;
              }
           }
        }
     }
  }
  if(n==0) fn=0;
  if(n==1) if(strchr(del_short,st[0])) fn=0;

  Resultpi(doboolean,&fn); /*h#o(boolean:fn)true if the string is a number*/
}

/*h#f*/ void stringrecent()
/*h# Return the name of the most recent file.*/
{ ListP Lout,Lif;
  char Sdir[KSTR],Spwd[KSTR],Name[KSTR],Styp[KSTR],Smod[KSTR];
  DIR           *dir;
  struct dirent *ent;
  struct stat    st;
  long           nsec,n,idev;
  char           atime[KSTR];
  long           checktime;
  int            ifdir,ifmod;

  if (AssertStack(4,doint,dostr,dostr,dostr)) StackError("string","recent");

  get(Styp);       pop(); /*h#i(string:Sdirl)d for directories, f for files*/
  get(Smod);       pop(); /*h#i(string:Smod)c for creation time, m for modification time*/
  get(Sdir);       pop(); /*h#i(string:Sdir)Path to the directory to be searched*/
  get(&checktime); pop(); /*h#i(int:ltime)Return files that are newer than this time.*/  

  Lout = (ListP)(malloc(sizeof(*Lout)));
  Lout->c = NULL;
  Lout->d = NULL;
  Lout->n = NULL;

  if((Styp[0]=='d')||(Styp[0]=='D')) ifdir = 1; else ifdir = 0;
  if((Smod[0]=='m')||(Smod[0]=='M')) ifmod = 1; else ifmod = 0;

  strcpy(Spwd,getcwd(Spwd,KSTR));
  chdir(Sdir);
  dir = opendir(".");
 
  nsec = 0;
  while((ent = readdir(dir)))
  {
    lstat(ent->d_name, &st);
    if((ifdir&&(st.st_mode&S_IFDIR))||
       (!ifdir && !(st.st_mode&S_IFDIR))){

       if(ifmod) n = st.st_mtime;
       else      n = st.st_ctime;

       idev = st.st_mode;
       if(n>checktime){
          Lif    = (ListP)(malloc(sizeof(*Lout)));
          Lif->c = NULL;
          Lif->d = NULL;
          Lif->n = NULL;

          push(doint,&n);          storing=1; (dooary->exc)(dooary,Lif);
          push(dostr,ent->d_name); storing=1; (dooary->exc)(dooary,Lif);
          push(dooary,Lif);
          storing=1;
          (dooary->exc)(dooary,Lout);
       }

       if(n>nsec){
          nsec = n;
          strcpy(Name,ent->d_name);
       }
    }
  }
  closedir(dir);
  chdir(Spwd);

  push   (dooary,Lout); /*h#o(list:Lout)List containing the file names that were found.*/
  Resulti(doint,&nsec); /*h#=(int:nsec)Number of seconds since 1970 of the most recent file*/
}

/*h#f*/ void stringrecentfm()
/*h# Return the name of the most recent file using last modification times.*/
{ 
  if (AssertStack(2,doint,dostr)) StackError("string","recentfm");

  push(dostr,"modification");
  push(dostr,"file"        );
  stringrecent();

  /*h#i(string:Sdir)Path to the directory to be searched*/
  /*h#i(int:ltime)Return files that are newer than this time.*/  
  /*h#o(list:Lout)List containing the file names that were found.*/
  /*h#=(int:nsec)Number of seconds since 1970 of the most recent file*/
}

/*h#f*/ void stringrecentfc()
/*h# Return the name of the most recent file using creation times*/
{ 
  if (AssertStack(2,doint,dostr)) StackError("string","recentfc");

  push(dostr,"creation");
  push(dostr,"file"    );
  stringrecent();

  /*h#i(string:Sdir)Path to the directory to be searched*/
  /*h#i(int:ltime)Return files that are newer than this time.*/  
  /*h#o(list:Lout)List containing the file names that were found.*/
  /*h#=(int:nsec)Number of seconds since 1970 of the most recent file*/
}

/*h#f*/ void stringrecentdm()
/*h# Return the name of the most recent directory using last modification times.*/
{ 
  if (AssertStack(2,doint,dostr)) StackError("string","recentdm");

  push(dostr,"modification");
  push(dostr,"directory"   );
  stringrecent();

  /*h#i(string:Sdir)Path to the directory to be searched*/
  /*h#i(int:ltime)Return files that are newer than this time.*/  
  /*h#o(list:Lout)List containing the file names that were found.*/
  /*h#=(int:nsec)Number of seconds since 1970 of the most recent file*/

}

/*h#f*/ void stringrecentdc()
/*h# Return the name of the most recent directory using creation times.*/
{ 
  if (AssertStack(2,doint,dostr)) StackError("string","recentdc");

  push(dostr,"creation");
  push(dostr,"directory" );
  stringrecent();

  /*h#i(string:Sdir)Path to the directory to be searched*/
  /*h#i(int:ltime)Return files that are newer than this time.*/  
  /*h#o(list:Lout)List containing the file names that were found.*/
  /*h#=(int:nsec)Number of seconds since 1970 of the most recent file*/
}

/*h#f*/ void stringreplace()
/*h# Replace characters within string with another character or string.
  h# Each character in s3 is examined one at a time. If it is found in s1
  h# then it is replaced with the entire string s2;
  h#
  h# Example: "i" "oo" "hip" replace (returns "hoop")*/

{ char s1[KSTR],s2[KSTR],s3[KSTR],sout[KSTR];
  CharP sp3,spo;
  char  c;

  Stack(3); AssertS(dostr,dostr,dostr);
  if(stkerror) StackError("string","replace"); 

  get(s3); pop();  /*h#i(string:s3)*/
  get(s2); pop();  /*h#i(string:s2)*/
  get(s1); pop();  /*h#i(string:s1)*/

  strcpy(sout,"");

  sp3 = s3;
  spo = sout;

  while(c = *sp3++){
     if(strchr(s1,c)){ strcat(sout,s2); spo = sout+strlen(sout); }
     else            { *spo++ = c; *spo = '\0';                  }
  }

  Resultps(dostr,sout); /*h#o(string:sout)*/

}

/*h#f*/ void stringreplacenp()
/*h# Replace nonprintable characters within a string with a printable character.
  h#
  h# Example: "#" "hip" replacenp (returns "hip")*/

{ char s1[KSTR],s2[KSTR],sout[KSTR];
  CharP sp1,sp2,spo;
  char  c,crep;

  Stack(2); AssertS(dostr,dostr);
  if(stkerror) StackError("string","replacenoprint"); 

  get(s2); pop();  /*h#i(string:s2)*/
  get(s1); pop();  /*h#i(string:s1)*/

  strcpy(sout,"");

  sp1  = s1;
  sp2  = s2;
  spo  = sout;
  crep = *sp1;

  while(c = *sp2++){
     if(isprint(c)) *spo++ = c;
     else           *spo++ = crep;
     *spo = '\0';
  }

  Resultps(dostr,sout); /*h#o(string:sout)*/

}

/*h#f*/ void stringstrip()
/*h# Strip off any leading or trailing white space from a string.
  h#
  h# Example: "   Hello,  world!   " strip  (returns "Hello,  world!" )*/

{ char s[KSTR],s2[KSTR];
  CharP sp;
  int i,i1,i2;

  get(s); pop();  /*h#i(string:s)*/
  strcpy(s2,s);

  i1 = 0;            sp = s2;    while(isspace(*sp)){ sp++; i1++; }
  i2 = strlen(s2)-1; sp = s2+i2; while(isspace(*sp)){ sp--; i2--; }

  sp = s;
  for(i=i1; i<=i2; i++){
    *sp++ = s2[i];
  }
  *sp = '\0';

  Resultps(dostr,s);  /*h#o(string:s)The string is modified and returned.*/
}

/*h#f*/ void stringstripall()
/*h# Strip off any leading or trailing white space from a string. Also,
  h# reduce any multiple adjacent characters of whitespace to a single space.
  h#
  h# Example: "   Hello    again,  world!   " strip  (returns "Hello again, world!" )*/

{ char s[KSTR],s2[KSTR];
  CharP sp, sp2;
  char  lc,c;
  int i,i1,i2;

  get(s); pop();  /*h#i(string:s)*/
  strcpy(s2,s);

  i1 = 0;            sp = s2;    while(isspace(*sp)){ sp++; i1++; }
  i2 = strlen(s2)-1; sp = s2+i2; while(isspace(*sp)){ sp--; i2--; }

  sp = s;
  for(i=i1; i<=i2; i++){
    *sp++ = s2[i];
  }
  *sp = '\0';

  strcpy(s2,s);
  sp  = s;
  sp2 = s2;

  lc = *sp++ = *sp2++;
  for(i=1; i<strlen(s2); i++){
     c = *sp2++;
     if(isspace(c)) c = ' ';

     if(lc==' '){ if(!(c==' ')){ *sp++ = c; lc = c; }
     }else{                      *sp++ = c; lc = c; }
  }
  *sp = '\0';
  Resultps(dostr,s);  /*h#o(string:s)The string is modified and returned.*/
}

/*h#f*/ void stringstripl()
/*h# Strip off any leading white space from a string.
  h#
  h# Example: "   Hello,  world!   " strip  (returns "Hello,  world!   " )*/

{ char s[KSTR],s2[KSTR];
  CharP sp;
  int i,i1,i2;

  get(s); pop();  /*h#i(string:s)*/
  strcpy(s2,s);

  i1 = 0;            sp = s2;    while(isspace(*sp)){ sp++; i1++; }
  i2 = strlen(s2)-1;

  sp = s;
  for(i=i1; i<=i2; i++){
    *sp++ = s2[i];
  }
  *sp = '\0';

  Resultps(dostr,s);  /*h#o(string:s)The string is modified and returned.*/
}

/*h#f*/ void stringstripr()
/*h# Strip off trailing white space from a string.
  h#
  h# Example: "   Hello,  world!   " strip  (returns "   Hello,  world!" )*/

{ char s[KSTR],s2[KSTR];
  CharP sp;
  int i,i1,i2;

  get(s); pop();  /*h#i(string:s)*/
  strcpy(s2,s);

  i1 = 0;
  i2 = strlen(s2)-1; sp = s2+i2; while(isspace(*sp)){ sp--; i2--; }

  sp = s;
  for(i=i1; i<=i2; i++){
    *sp++ = s2[i];
  }
  *sp = '\0';

  Resultps(dostr,s);  /*h#o(string:s)The string is modified and returned.*/
}

/*h#f*/ void stringtoken()
/*h# Return the next word in s1 that is delimited by the characters
  h# contained in s2.
  h#
  h# Example:  " 1.0 , 2.0 , 3.0" " ," /  (returns "1.0" " , 2.0 , 3.0")*/

{ char s1[KSTR],s2[KSTR],s3[KSTR];
  CharP s,sa;
  int   n;

  if (AssertStack(2,dostr,dostr)) StackError("string","/");

  get(s2); pop();         /*h#i(string:s2)*/
  get(s1); pop();         /*h#i(string:s1)*/

  n = strspn(s1,s2);
  s = (strpbrk(s1+n,s2));
  if (s!=NULL){
     push(dostr,s);            /*h#o(string:w)The extracted from s1*/
     strcpy(s3,"");
     strncat(s3,s1+n,s-s1-n);
     Resultps(dostr,s3);           /*h#o(string:s3)Remainder of the string s1*/
  }
  else{
     push(dostr,"");
     Resultps(dostr,s1+n);
  }
}

/*h#f*/ void stringupper()
/*h# Change all characters in a string to upper case, if applicable.*/

{ char s[KSTR];
  CharP sp;

  get(s); pop();  /*h#i(string:s)*/

  sp = s;
  while(*sp!='\0'){ if (islower(*sp)) *sp=toupper(*sp); sp++; }
  Resultps(dostr,s);  /*h#o(string:s)The string is modified and returned.*/
}

/*h#f*/ void stringview()
/*h# Display the ascii representation of an object to the screen. This is
  h# normally used to display intermediate results during program
  h# execution.*/

{ char st[KSTR];

  cnvs_internal();
  sprintf(st,"%s\n",(char*)spd(sp));    /*h#i(any:object)*/
  printa(st);
  pop();
  if(logging) fprintf(logfile,"%s",st);
}

/*h#f*/ void writestr()
/*h# Write a string to the currently opened text file, without writing
  h# an end-of-line. A text file is opened with the command "outfile",
  h# and closed with the command "closeout".*/

{ char s[KSTR];

  outcheck;

  get(s); pop(); /*h#i(string:s)Text to be written to the file*/

  if (fprintf(txtout,"%s",s)<0) {
     printa("Error in writing to a text file.\n");
     ioerror=1; 
     dostop();
  } else ioerror=0;
} 

/*h#f*/ void writetxt()
/*h# Write a string to the currently opened text file. A text file is
  h# opened with the command "outfile", and closed with the command
  h# "closeout".*/

{ char s[KSTR];

  outcheck;

  get(s); pop(); /*h#i(string:s)Text to be written to the file*/

  if (fprintf(txtout,"%s\n",s)<0) {
     printa("Error in writing to a text file.\n");
     ioerror=1; 
     dostop();
  } else ioerror=0;
} 

