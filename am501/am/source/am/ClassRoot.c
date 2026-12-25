/***************************************
 Copyright 2015, by Greg Lobser as an
 unpublished work. All rights reserved.
 ***************************************/

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
// #include <malloc.h>
#include <math.h>
#include <sys/param.h>
#include <sys/types.h>
#include <time.h> 
#include <ctype.h>
#include <string.h>
#include "errormsg.h"
#include "error.h"
#include "global.h"
#include "amtypes.h"
#include "am.h"
#include "lex.h"

#include "ClassRootP.h"

#include "ClassP.h"
#include "ClassBoolean.h"
#include "ClassClass.h"
#include "ClassExname.h"
#include "ClassInt.h"
#include "ClassList.h"
#include "ClassMark.h"
#include "ClassOMatrix.h"
#include "ClassMatrix.h"
#include "ClassName.h"
#include "ClassObj.h"
#include "ClassReal.h"
#include "ClassRoot.h"
#include "ClassSignal.h"
#include "ClassString.h"
#include "ClassUser.h"
#include "ClassVector.h"
#include "ClassXary.h"

/* #include "db.h" */

#define MAXFENCE 100

#define fenceset() fencecount++; \
  if(fencelevel) if(fencestk[fencelevel]>sp) fencestk[fencelevel] = sp

extern DictP    dictstr;

extern Long cnvint();
/* extern Long spi(); */

struct dict    *dictexec;
struct dict    *currentbase;
struct message *doexec;

char S_lastdefinition[KSTR];
FILE *txtin;
FILE *txtout;
FILE *filestk[10];
char *filestknames[10];
Long linecounts[10];
int  filesp=0;
Long ioerror;
long randomseed;
int  SaveStoring;
char treeline[KSTR+1];

Long fencestk[MAXFENCE];
int  fencelevel=0;
Long fencecount=0;

struct message *stackclasses[20];
Long   nsc,stkerror;

struct message *Lastc;
void           *Lastd;
Long            Lastdi;
double          Lastdr;
char            Lastds[KSTR];

char *wordbuff,**pwordbuff,*wb;
Long  nwords,maxword,maxword1;

void ClassRootInit()
{
  doexec    = (pmsg)malloc(sizeof(*doexec));

  doexec->get    = getexec;
  doexec->put    = putexec;
  doexec->prn    = prnexec;
  doexec->id     = idexec;
  doexec->exc    = excexec;
  doexec->ctx    = ctxexec;
  doexec->cmp    = cmpexec;

  dictexec = dcobj1(NULL,NULL,NULL);

/*dcinstall((CharP)"#"               ,doexec,currentobj        ,dictexec); */
  dcinstall("thisobj"         ,doexec,currentobj        ,dictexec);
  dcinstall("thisclass"       ,doexec,currentclass      ,dictexec); /*==HELP*/
  dcinstall("["               ,doexec,doopensquare      ,dictexec); /*==HELP*/
  dcinstall("]"               ,doexec,doclosesquare     ,dictexec); /*==HELP*/
  dcinstall(";"               ,doexec,dosemicolon       ,dictexec);
  dcinstall("@"               ,doexec,Dup               ,dictexec);
  dcinstall("!"               ,doexec,drop              ,dictexec); /*==HELP*/
  dcinstall("="               ,doexec,doequal           ,dictexec); /*==HELP*/
  dcinstall("=>"              ,doexec,setstoring        ,dictexec);
  dcinstall("=>>"             ,doexec,setrstoring       ,dictexec);
  dcinstall("-->"             ,doexec,setstoring        ,dictexec);
  dcinstall("-->>"            ,doexec,setrstoring       ,dictexec);
  dcinstall("+>"              ,doexec,setaddstoring     ,dictexec);
  dcinstall("+>>"             ,doexec,setaddrstoring    ,dictexec);
  dcinstall("->"              ,doexec,setsubstoring     ,dictexec);
  dcinstall("->>"             ,doexec,setsubrstoring    ,dictexec);
  dcinstall("*>"              ,doexec,setmulstoring     ,dictexec);
  dcinstall("*>>"             ,doexec,setmulrstoring    ,dictexec);
  dcinstall("/>"              ,doexec,setdivstoring     ,dictexec);
  dcinstall("/>>"             ,doexec,setdivrstoring    ,dictexec);
  dcinstall("aftermathTagOff" ,doexec,doAftermathTagOff ,dictexec); /*==HELP*/
  dcinstall("aftermathTagOn"  ,doexec,doAftermathTagOn  ,dictexec); /*==HELP*/
  dcinstall("amoeba_nmax"     ,doexec,varnmax           ,dictexec); /*==HELP*/
  dcinstall("begin"           ,doexec,dooparen          ,dictexec); /*==HELP*/
  dcinstall("bpo"             ,doexec,varnbands         ,dictexec); /*==HELP*/
  dcinstall("bye"             ,doexec,doexit            ,dictexec); /*==HELP*/
  dcinstall("cd"              ,doexec,docd              ,dictexec); /*==HELP*/
  dcinstall("class"           ,doexec,buildclass        ,dictexec); /*==HELP*/
  dcinstall("class?"          ,doexec,isclass           ,dictexec); /*==HELP*/
  dcinstall("classname"       ,doexec,getid             ,dictexec); /*==HELP*/
  dcinstall("clock"           ,doexec,getcutime         ,dictexec); /*==HELP*/
  dcinstall("closein"         ,doexec,closein           ,dictexec); /*==HELP*/
  dcinstall("closelog"        ,doexec,docloselog        ,dictexec); /*==HELP*/
  dcinstall("closeout"        ,doexec,closeout          ,dictexec); /*==HELP*/
  dcinstall("clr"             ,doexec,clr               ,dictexec); /*==HELP*/
  dcinstall("cmp"             ,doexec,docmp             ,dictexec); /*==HELP*/
  dcinstall("cnvi"            ,doexec,cnvi              ,dictexec); /*==HELP*/
  dcinstall("cnvn"            ,doexec,cnvn              ,dictexec); /*==HELP*/
  dcinstall("cnvoary"         ,doexec,cnvoary           ,dictexec); /*==HELP*/
  dcinstall("cnvr"            ,doexec,cnvr              ,dictexec); /*==HELP*/
  dcinstall("cnvs"            ,doexec,cnvs              ,dictexec); /*==HELP*/
  dcinstall("compiling"       ,doexec,doCompiling       ,dictexec); /*==HELP*/
  dcinstall("counts"          ,doexec,SetCounts         ,dictexec); /*==HELP*/
  dcinstall("datasizes"       ,doexec,datasizes         ,dictexec); /*==HELP*/
  dcinstall("date"            ,doexec,getDate           ,dictexec); /*==HELP*/
/*dcinstall("dbfirst"         ,doexec,dbfirst           ,dictexec); */
/*dcinstall("dbnext"          ,doexec,dbnext            ,dictexec); */
/*dcinstall("dberr"           ,doexec,dberr             ,dictexec); */
  dcinstall("dctree"          ,doexec,dcprtree          ,dictexec); /*====HELP*/
  dcinstall("debug"           ,doexec,debug1            ,dictexec); /*==HELP*/
  dcinstall("def"             ,doexec,DEFINE            ,dictexec); /*==HELP*/
  dcinstall("Def"             ,doexec,Define            ,dictexec); /*==HELP*/
  dcinstall("default"         ,doexec,dodefault         ,dictexec); /*==HELP*/
  dcinstall("defo"            ,doexec,defineobj         ,dictexec); /*====HELP*/
  dcinstall("dpi"             ,doexec,vardpi            ,dictexec); /*==HELP*/
  dcinstall("drop"            ,doexec,pop               ,dictexec); /*==HELP*/
  dcinstall("dup"             ,doexec,Dup               ,dictexec);
  dcinstall("editsoff"        ,doexec,doeditsoff        ,dictexec); /*==HELP*/
  dcinstall("editson"         ,doexec,doeditson         ,dictexec); /*==HELP*/
  dcinstall("end"             ,doexec,docparen          ,dictexec); /*==HELP*/
  dcinstall("endpage"         ,doexec,pltendpage        ,dictexec); /*==HELP*/
  dcinstall("endplot"         ,doexec,pltendplot        ,dictexec); /*==HELP*/
  dcinstall("epsilon"         ,doexec,doEpsilon         ,dictexec); /*==HELP*/
  dcinstall("eq"              ,doexec,eq                ,dictexec); /*==HELP*/
  dcinstall("eu"              ,doexec,SetEu             ,dictexec); /*==HELP*/
  dcinstall("eun"             ,doexec,SetEun            ,dictexec); /*==HELP*/
  dcinstall("exec"            ,doexec,funcexec          ,dictexec); /*==HELP*/
  dcinstall("exit"            ,doexec,exitfile          ,dictexec); /*==HELP*/
  dcinstall("false"           ,doexec,dofalse           ,dictexec); /*==HELP*/
  dcinstall("fence"           ,doexec,fenceget          ,dictexec); /*==HELP*/
  dcinstall("editsfullrange?" ,doexec,vareditsfull      ,dictexec); /*==HELP*/
  dcinstall("ge"              ,doexec,ge                ,dictexec); /*==HELP*/
  dcinstall("getpid"          ,doexec,GetPid            ,dictexec); /*==HELP*/
  dcinstall("getstore"        ,doexec,GetStoring        ,dictexec); /*==HELP*/
  dcinstall("grid3d"          ,doexec,pltgrid3d         ,dictexec); /*==HELP*/
  dcinstall("gt"              ,doexec,gt                ,dictexec); /*==HELP*/
  dcinstall("hamming"         ,doexec,HammingWindow     ,dictexec); /*==HELP*/
  dcinstall("hanning"         ,doexec,HanningWindow     ,dictexec); /*==HELP*/
  dcinstall("here"            ,doexec,dohere            ,dictexec); /*==HELP*/
  dcinstall("in"              ,doexec,readtxt           ,dictexec); /*==HELP*/
  dcinstall("inclosed?"       ,doexec,testinclosed      ,dictexec); /*==HELP*/
  dcinstall("inparse"         ,doexec,inparsetxt        ,dictexec); /*==HELP*/
  dcinstall("inparsecsv"      ,doexec,inparsecsv        ,dictexec); /*==HELP*/
  dcinstall("inparse1"        ,doexec,inparse1txt       ,dictexec); /*==HELP*/
  dcinstall("installededits"  ,doexec,doinstallededits  ,dictexec); /*==HELP*/
  dcinstall("int?"            ,doexec,isint             ,dictexec); /*==HELP*/
  dcinstall("invisible"       ,doexec,invisible         ,dictexec); /*==HELP*/
  dcinstall("ioerror"         ,doexec,getioerror        ,dictexec); /*==HELP*/
  dcinstall("keycodes"        ,doexec,getkeycodes       ,dictexec); /*==HELP*/
  dcinstall("keystring"       ,doexec,getkeystring      ,dictexec); /*==HELP*/
  dcinstall("land"            ,doexec,pltland           ,dictexec); /*==HELP*/
  dcinstall("lastc"           ,doexec,getlastc          ,dictexec); /*==HELP*/
  dcinstall("lastdefinition"  ,doexec,lastdefinition    ,dictexec); /*==HELP*/
  dcinstall("le"              ,doexec,le                ,dictexec); /*==HELP*/
  //### dcinstall("lexon"           ,doexec,setlexon          ,dictexec); /*==HELP*/
  //###   dcinstall("lexoff"          ,doexec,setlexoff         ,dictexec); /*==HELP*/
  dcinstall("linscale"        ,doexec,vctorlinscale     ,dictexec); /*==HELP*/
  dcinstall("list?"           ,doexec,isoary            ,dictexec); /*==HELP*/
  dcinstall("localedits"      ,doexec,dolocaledits      ,dictexec); /*==HELP*/
  dcinstall("logon"           ,doexec,dologon           ,dictexec); /*==HELP*/
  dcinstall("logoff"          ,doexec,dologoff          ,dictexec); /*==HELP*/
  dcinstall("lt"              ,doexec,lt                ,dictexec); /*==HELP*/
  dcinstall("matrix?"         ,doexec,ismatrix          ,dictexec); /*==HELP*/
  dcinstall("name?"           ,doexec,isname            ,dictexec); /*==HELP*/
  dcinstall("nan"             ,doexec,donan             ,dictexec); /*==HELP*/
  dcinstall("nan?"            ,doexec,doifnan           ,dictexec); /*==HELP*/
  dcinstall("ndisplay"        ,doexec,varndisplay       ,dictexec); /*==HELP*/
  dcinstall("ne"              ,doexec,ne                ,dictexec); /*==HELP*/
  dcinstall("newread"         ,doexec,doNewRead         ,dictexec); /*==HELP*/
  dcinstall("nfix"            ,doexec,getnfix           ,dictexec); /*==HELP*/
  dcinstall("obj"             ,doexec,buildobj          ,dictexec); /*====HELP*/
  dcinstall("object?"         ,doexec,isobj             ,dictexec); /*==HELP*/
  dcinstall("omatrix?"        ,doexec,isomatrix         ,dictexec); /*==HELP*/
  dcinstall("ordered?"        ,doexec,dowithin          ,dictexec); /*==HELP*/
  dcinstall("over"            ,doexec,over              ,dictexec); /*==HELP*/
  dcinstall("p300"            ,doexec,P300Window        ,dictexec); /*==HELP*/
  dcinstall("p301"            ,doexec,P301Window        ,dictexec); /*==HELP*/
  dcinstall("p310"            ,doexec,P310Window        ,dictexec); /*==HELP*/
  dcinstall("p320"            ,doexec,P320Window        ,dictexec); /*==HELP*/
  dcinstall("parse"           ,doexec,parsetxt          ,dictexec); /*==HELP*/
  dcinstall("parse1"          ,doexec,parse1txt         ,dictexec); /*==HELP*/
  dcinstall("pi"              ,doexec,dopi              ,dictexec); /*HELP*/
  dcinstall("pltclose"        ,doexec,pltclose          ,dictexec); /*==HELP*/
  dcinstall("port"            ,doexec,pltport           ,dictexec); /*==HELP*/
  dcinstall("Private"         ,doexec,invisible         ,dictexec); /*==HELP*/
  dcinstall("Private?"        ,doexec,ifvisible         ,dictexec);
  dcinstall("prompt"          ,doexec,prompt            ,dictexec); /*==HELP*/
  dcinstall("pstack"          ,doexec,dopstack          ,dictexec); /*==HELP*/
  dcinstall("Public"          ,doexec,visible           ,dictexec); /*==HELP*/
  dcinstall("putstore"        ,doexec,PutStoring        ,dictexec); /*==HELP*/
  dcinstall("pwd"             ,doexec,dopwd             ,dictexec); /*==HELP*/
  dcinstall("quit"            ,doexec,doexit            ,dictexec); /*==HELP*/
  dcinstall("randomu"         ,doexec,doran2            ,dictexec);
  dcinstall("randomuold"      ,doexec,doran1            ,dictexec); /*==HELP*/
  dcinstall("randomg"         ,doexec,dogasdev          ,dictexec); /*==HELP*/
  dcinstall("randomseed"      ,doexec,dorandomseed      ,dictexec);
  dcinstall("readcheckoff"    ,doexec,doreadcheckoff    ,dictexec); /*==HELP*/
  dcinstall("readcheckon"     ,doexec,doreadcheckon     ,dictexec); /*==HELP*/
  dcinstall("readingoff"      ,doexec,readingoff        ,dictexec); /*==HELP*/
  dcinstall("real?"           ,doexec,isreal            ,dictexec); /*==HELP*/
  dcinstall("rectangular"     ,doexec,RectangularWindow ,dictexec); /*==HELP*/
  dcinstall("return"          ,doexec,doreturn          ,dictexec); /*==HELP*/
  dcinstall("root"            ,doexec,superroot         ,dictexec); /*==HELP*/
  dcinstall("rot"             ,doexec,rot               ,dictexec); /*==HELP*/
  dcinstall("rwriting?"       ,doexec,ifrwriting        ,dictexec); /*==HELP*/
  dcinstall("sbread"          ,doexec,sbitread          ,dictexec); /*==HELP*/
  dcinstall("setroot"         ,doexec,setroot           ,dictexec); /*==HELP*/
  dcinstall("setuser"         ,doexec,setuser           ,dictexec); /*==HELP*/
  dcinstall("showctx"         ,doexec,showcxstk         ,dictexec); /*==HELP*/
  dcinstall("signal?"         ,doexec,issignal          ,dictexec); /*==HELP*/
  dcinstall("sprompt"         ,doexec,sprompt           ,dictexec); /*==HELP*/
  dcinstall("stacksize"       ,doexec,getstksize        ,dictexec); /*==HELP*/
  dcinstall("stop"            ,doexec,dostop            ,dictexec); /*==HELP*/
  dcinstall("stkreverse"      ,doexec,stkreverse        ,dictexec); /*==HELP*/
  dcinstall("string?"         ,doexec,isstr             ,dictexec); /*==HELP*/
  dcinstall("swab?"           ,doexec,varswab           ,dictexec); /*==HELP*/
  dcinstall("swap"            ,doexec,swap              ,dictexec); /*==HELP*/
  dcinstall("time"            ,doexec,gettime           ,dictexec); /*==HELP*/
  dcinstall("true"            ,doexec,dotrue            ,dictexec); /*==HELP*/
  dcinstall("user"            ,doexec,superuser         ,dictexec); /*==HELP*/
  dcinstall("vector?"         ,doexec,isvector          ,dictexec); /*==HELP*/
  dcinstall("version"         ,doexec,version           ,dictexec); /*==HELP*/
  dcinstall("visible"         ,doexec,visible           ,dictexec); /*==HELP*/
  dcinstall("volts"           ,doexec,SetVolts          ,dictexec); /*==HELP*/
  dcinstall("vtime"           ,doexec,gettime2          ,dictexec); /*==HELP*/
  dcinstall("function?"       ,doexec,isxary            ,dictexec); /*==HELP*/
  dcinstall("windowfactor"    ,doexec,getwindowfactor   ,dictexec); /*==HELP*/
  dcinstall("windowname"      ,doexec,getwindowname     ,dictexec); /*==HELP*/
  dcinstall("words2"          ,doexec,showwords         ,dictexec); /*==HELP*/
  dcinstall("words"           ,doexec,getwords          ,dictexec); /*==HELP*/
  dcinstall("wordsx"          ,doexec,getwordsx         ,dictexec); /*==HELP*/
  dcinstall("wordtree"        ,doexec,prtree            ,dictexec); /*==HELP*/
  dcinstall("writing?"        ,doexec,ifwriting         ,dictexec); /*==HELP*/
  dcinstall("zeroread?"       ,doexec,doZeroRead        ,dictexec); /*==HELP*/

}

/********** Class Methods **********/

void getexec(d)
void (*d)();
{ (*d)(); }

void putexec(d)
union { void (*ff)();
        ppointer pp; } d;
{ sp++;
  *(stk+sp)=(*d.pp); 
}

char *prnexec()
{ static char s[40]; 
  sprintf(s,"{executable}"); 
  return(s);
}

char *idexec()
{ return("root"); }

void excexec(c,d,thisobj)
void (*d)();
struct dict *thisobj;
{ (*d)(thisobj); }

struct dict *ctxexec()
{ return(dictexec);  }

Long  cmpexec()
{ Long t1,t2;
  Long *i1,*i2;
  t1 = (spd(sp)==spd(spi(1,sp)));
  i1 = (Long *)(spc(sp));
  i2 = (Long *)(spc(spi(1,sp)));
  t2 = (*i1 == *i2);
  pop(); pop();
  if (t1&&t2) return(0); else return(1);
}


/********** Local Functions **********/

//### void setlexon()
//### { execString = lexExecString; }
//### 
//### void setlexoff()
//### { //### execString = amExecString;
//### }

/*h#f*/ void stkreverse()
/*h# Reverse the order of all items on the stack. */
{ spointer spx,spy,spt;
  Long      sizex,sizey,i,n;

  n = stksize();

  for(i=1; i<n; i++){
     spx   = spr(spi(i-1,sp));
     spy   = spr(spi(i,sp));
     spt   = (spointer)(stk+sp+1);
     sizex = spt-spx;
     sizey = spx-spy;
     memcpy(spt,spy,sizey*sizeof(spx));
     memcpy(spy,spx,sizex*sizeof(spx));
     memcpy(spy+sizex,spt,sizey*sizeof(spx));  /*h#o(any:value)*/
  }

}

/*h#f*/ void docloselog()
/*h# Close the log file. See <string> logfile for further information on a log file. */
{ if(logfile){
     fclose(logfile); logfile=NULL;
  }
}

/*h#f*/ void dologon()
/*h# Start recording to the currently opened log file. See <string> logfile
  h# for further information on a log file.*/
{ logging = 1; }

/*h#f*/ void dologoff()
/*h# Stop recording to the currently opened log file. See <string> logfile
  h# for further information on a log file. The log file remains open, although
  h# recording to it has been stopped.*/
{ logging = 0; }

/*###*/ Long AssertItem(stack,n,f0,f1,f2,f3,f4)
Long stack,n;
struct message *f0,*f1,*f2,*f3,*f4;
{ struct message **args,*Args[10],*class;
  Long t;
  int i,N;

  Args[0] = f0;
  Args[1] = f1;
  Args[2] = f2;
  Args[3] = f3;
  Args[4] = f4;
  args = Args;

  t = spi(stack,sp);
  if (t==spbot) return(2);
  class = *spc(t);
  for (i=0; i<n; i++) if (class==(*args++)) return(0);
  
  return(1);
}

/*###*/ Long AssertStack(n,f0,f1,f2,f3,f4,f5,f6,f7,f8,f9,f10,f11,f12,f13,f14,f15,f16)
Long n;
struct message *f0,*f1,*f2,*f3,*f4,*f5,*f6,*f7,*f8,*f9,*f10;
struct message *f11,*f12,*f13,*f14,*f15,*f16;
{ struct message **args,*Args[17];
  Long t;
  int i,N;

  Args[0]  = f0;  Args[1]  = f1;
  Args[2]  = f2;  Args[3]  = f3;
  Args[4]  = f4;  Args[5]  = f5;
  Args[6]  = f6;  Args[7]  = f7;
  Args[8]  = f8;  Args[9]  = f9;
  Args[10] = f10; Args[11] = f11;
  Args[12] = f12; Args[13] = f13;
  Args[14] = f14; Args[15] = f15;
  Args[16] = f16;

  args = Args;
  N    = n;
  for (i=0; i<n; i++){
     N--;
     t = spi(N,sp);
     if (t==spbot)                  return(2);
     else if ((*spc(t)!=(*args++))) return(1);
  }
  return(0);
}

int AMopen(char*fname,char*fname2,int k,FILE **dfil)
{ static int result;
  char PATH[1024],AMpath[1024],AMpathx[1024],*pp,*ap,*vp,*amp,lastc,c;
  int i;

  strcpy(fname2,"");

  if(k==0){
     strcpy(PATH,"");
     strcat(PATH,fname);
     *dfil = fopen(PATH,"rb");
     if(*dfil!=NULL){ strcpy(fname2,PATH); return(1); }
     else             return(0);
  }
  AMpath[0]=0;
  AMpathx[0]=0;
  if((vp=getenv("AMPATH" ))!=NULL) strcpy(AMpath,vp);
  if((vp=getenv("AMPATHX"))!=NULL){
     amp   = AMpathx;
     lastc = ';';
     while((c=*vp)!=0){
        if(lastc==';'){
           if((c!=' '    )&&
              (c!='	')&&
              (c!='\n'   )&&
              (c!=';'    )   ) *amp++ = lastc = *vp;
        }else{
           if((c==' '    )||
              (c=='	')||
              (c=='\n'   )||
              (c==';'    )   ) *amp++ = lastc = ';';
           else                *amp++ = lastc = *vp;
        }
        vp++;
        *amp = '\0';
     }
  }
  if(AMpathx[0]!=0){
     strcpy(PATH,AMpathx);
     if(PATH[strlen(PATH)-1]=='/') PATH[strlen(PATH)-1] = 0;
     if(PATH[strlen(PATH)-1]==';') PATH[strlen(PATH)-1] = 0;
     strcat(PATH,";");
     strcat(PATH,AMpath);
     strcpy(AMpath,PATH);
     PATH[0]=0;
  }
  ap = AMpath;  
  pp = PATH;
  for(i=0; i<(k-1); i++){
     while((*ap!=';')&&(*ap!=0)) ap++;
     if(*ap==0) return(-1);
     if(*ap==';') ap++;
  }
  while((*ap!=';')&&(*ap!=0)) *pp++ = *ap++;
  *pp = 0;

  if(PATH[0]==0) return(-1);
  if(PATH[strlen(PATH)-1]!='/') strcat(PATH,"/");
  strcat(PATH,fname);
  *dfil = fopen(PATH,"rb");
  if(*dfil!=NULL){ strcpy(fname2,PATH); return(1); }
  else           return(0);
}

/*###*/ void FileStack(int pushfile,char *fnamein)
{ char fname[KSTR],fname2[KSTR],card[KSTR],*s;
  int k,result;
 
  if(pushfile){

     if(Debug){
        Dashes(filesp);
	printf("FileStack push: fnamein datfilname = (%s)(%s)\n",fnamein,datfilname);
     }
     strcpy(fname,fnamein);
     card[0] = 0;
     if(strlen(fname)>3){ strncpy(card,fname+strlen(fname)-3,3); card[3]=0; }
     if(strcmp(card,".am")) strcat(fname,".am");

     k = 0;
     while((result=AMopen(fname,fname2,k,&datfil))==0) k++;
     if(result>0){
        if (filesp>0) linecounts[filesp] = linecount;
        filesp++;
        linecount = 0;
        strcpy(filestknames[filesp],datfilname);
        strcpy(datfilname,fname);
        filestk[filesp] = datfil;
        strcpy(datfilname,fname);
     }
  }
  else{
     if(datfil){ fclose(datfil); datfil=NULL;  }
     if(filesp>0) filesp--;
     if(filesp>0){
        datfil = filestk[filesp];
        strcpy(datfilname,filestknames[filesp]);
        linecount = linecounts[filesp]+1;
	if(Debug){
	   Dashes(filesp);
	   printf("FileStack pop: fnamein datfilname = (%s)(%s)\n",fnamein,datfilname);
        }
     }
     else datfil = NULL;
  }
}

/*h#f*/ void Spl()
/*h# Calculate sound pressure level in dB for a given RMS level by the
  h# following formula:
  h#
  h#                 spl = 20 * log10(rms/2.9e-9)*/
{ double rms,s;

  get(&rms); pop();            /*h#i(real:rms)*/

  s = 20.0 * log10(rms/2.9e-9);
  Resultpr(doreal,&s);             /*h#o(real:spl)*/
}

/*###*/ int chk(s,family,cmdname,errnumber,txt)
Long            s;
struct message *family;
char           *cmdname;
int             errnumber;
char           *txt;
{ struct message *c;
  char st[KSTR];

  c = (struct message *)(*spc(spi(s,sp)));
  if (c!=family) {
     sprintf(st,"Error #%d with \"%s\"\n",errnumber,cmdname);
     printm(st);
     if (*txt!='\0') {
        sprintf(st,"Correct usage:\n\n   %s\n\n",txt);
        printm(st);
     }
     else            printm("\n");
     dostop();
  }
  return(c==family);
}

/*h#f*/ void cnvi()
/*h# Convert the top item on the stack to an integer.*/
{ Long i;
  if (cnvint(0,&i)){
     pop();              /*h#i(any:a)*/
     Resultpi(doint,&i); /*h#o(int:i)*/
  }
  else{
     printa("Unable to convert to an integer.");
     dostop(); return;
  }
}

/*###*/ Long cnvreal(Long s, double *x)
{ struct message *c;
  char st[KSTR];
  Long   i,a,spold;

  spold=sp;
  for (i=0; i<s; i++) pop();
  c = (struct message *)(*spc(sp));
  if (c==doreal) {
     (doreal->get)(x);
     sp=spold;
     return(1); 
  }
  if (c==doint){
     get(&a);
     *x = a;
     sp=spold;
     return(1); 
  }
  if (c==dostr){
     get(st);
     sscanf(st,"%le",x);
     return(1); 
  }
  else{
     printa("These operands are incompatible!\n");
     sp=spold;
     return(0); 
  }
}

/*###*/ void displaymessage()
{ char st[KSTR];

  sprintf(st,"%s\n",(char*)spd(sp));
  printm(st);
  pop();
}


/*h#f*/ void doCompiling()
/*h# Set the current state to compiling mode.*/
{ exc = excc; }

/*h#f*/ void dosemicolon()
/*h# Typically used at the end of a command, this clears the stack.*/
{
   /*h#i(any:a1,a2,...)*/
   sp = fence();
}

/*h#f*/ void dosystem()
/*h# Execute an operating system command.*/
{ char s[KSTR];

  get(s); pop(); /*h#i(string:command)*/

  system(s);
}

/*h#f*/ void doZeroRead()
/*h# This command is waiting for further documentation.*/
{ Resultpi(doint,&zeroread); /*h#o(int:zeroread)*/
}

/*h#f*/ void doNewRead()
/*h# This command is waiting for further documentation.*/
{ zeroread = 0; }

/*###*/ void execnew(super1,object)
struct dict *super1;
struct dict *object;
{ char *n;
  struct dict *d;

  n = lookup("create",names);
  cxpush(object);
  d = find(n,&super1);
  if (d!=NULL) ((d->family)->exc)(d->family,d->data,super1);
  cxpop();
}

/*###*/ double gasdev(idum)
long *idum;
{ static int iset=0;
  static double gset;
  double fac,r,v1,v2;

  if(*idum<0) iset=0;
  if (iset==0){
     do{
        v1 = 2.*ran2(idum)-1.0;
        v2 = 2.*ran2(idum)-1.0;
        r  = (v1*v1)+(v2*v2);
     } while (r>=1.0);
     fac = sqrt(-2.*log(r)/r);
     gset = v1*fac;
     iset = 1;
     return(v2*fac);
  }
  else{
     iset=0;
     return(gset);
  }
}

/*h#f*/ void nearestint()
/*h# Find the nearest integer to a real number.*/
{ double f;
  Long n;

  get(&f); pop();    /*h#i(real:f)*/

  n = floor(f+0.5);
  Resultpi(doint,&n);    /*h#o(int:n)*/
}

/*###*/ double ran1(idum)
long *idum;
{ static Long ix1,ix2,ix3;
  static double r[98];
  static double temp;
  static int iff=0;
  int j;

  if ((*idum<0)||(iff==0)){
     iff=1;
     ix1 = (*idum)%IC1;
     ix1 = (IA1*ix1+IC1) % M1;
     ix2 = ix1 % M2;
     ix1 = (IA1*ix1+IC1) % M1;
     ix3 = ix1 % M3;
     for (j=1; j<=97; j++){
        ix1 = (IA1*ix1+IC1) % M1;
        ix2 = (IA2*ix2+IC2) % M2;
        r[j] = (ix1+ix2*RM2)*RM1;
     }
     *idum = 1;
  }
  ix1 = (IA1*ix1+IC1) % M1;
  ix2 = (IA2*ix2+IC2) % M2;
  ix3 = (IA3*ix3+IC3) % M3;
  j   = 1+((97*ix3)/M3);
  temp=r[j];
  r[j]=(ix1+ix2*RM2)*RM1;
  return(temp);
}

/*###*/ double ran2(idum)
long *idum;
{ static double r;
  int    i,n;
  double r1;

  r = 3. * ran1(idum);
  n  = (int)r;
  for(i=0; i<n; i++) r = ran1(idum);
  return(r);
}

/*h#f*/ void sqrtr()
/*h# Calculate the square root of a real number.*/
{ double r;

  get(&r); pop();  /*h#i(real:r)*/

  r = sqrt(r);
  Resultpr(doreal,&r); /*h#o(real:r)*/
} 

/*###*/ Long test(s,family)
Long s;
struct message *family;
{ Long t;

  t = spi(s,sp);
  if (t==spbot)                                 return(0);
  else if ((struct message *)(*spc(t))==family) return(1);
  else                                          return(0);
}

/*###*/ void gettree1(thisdict)
struct dict *thisdict;
{ char st[KSTR],buff[KSTR];

  if (thisdict!=NULL){
     gettree1(thisdict->left);
     if (thisdict->name!=NULL) {
        if (thisdict->visible){
           if(thisdict->family != NULL){
              if(thisdict->data != NULL){
                 nwords++;
                 if(strlen(thisdict->name)>maxword) maxword = strlen(thisdict->name);
              }
           }
        }
     }
     gettree1(thisdict->right); 
  }

}

/*###*/ void gettree2(thisdict)
struct dict *thisdict;
{ char st[KSTR],buff[KSTR];

  if (thisdict!=NULL){
     gettree2(thisdict->left);
     if (thisdict->name!=NULL) {
        if (thisdict->visible){
           if(thisdict->family != NULL){
              if(thisdict->data != NULL){
                 strcpy(pwordbuff[nwords],thisdict->name);
                 nwords++;
                 if(strlen(thisdict->name)>maxword) maxword = strlen(thisdict->name);
              }
           }
        }
     }
     gettree2(thisdict->right); 
  }

}

/*###*/ void showtree(thisdict)
struct dict *thisdict;
{ char st[KSTR];

  if (thisdict!=NULL){
     showtree(thisdict->left);
     if (thisdict->name!=NULL) {
        if (thisdict->visible){
           if ((strlen(treeline)+strlen(thisdict->name))<COLS-2){
              strcat(treeline,"  ");
              strcat(treeline,thisdict->name);
           }
           else {
              sprintf(st,"%s\n",treeline);
              printm(st);
              *treeline = '\0';
              strcpy(treeline,thisdict->name);
           }
        }
     }
     showtree(thisdict->right); 
  }
}

/********** Installed Functions **********/

/*h#f*/ void DEFINE()
/*h# This command is waiting for documentation.*/
{ char           *n;
  ppointer        d;
  struct message *c;
  MatrixP         m1,m2;
  Long            size,nr,nc;

  if (AssertItem(1,1,doname,NULL,NULL,NULL,NULL)) StackError("root","define");

  /*h#i(any:a)*/
  /*h#i(name:n)*/

  c  = (struct message *)(*spc(sp));
  n  = (cp)(spd(spi(1,sp)));
  strcpy(S_lastdefinition,n);
  size  = (Long)(*(stk+sp));
  if (*(stk+sp-2)==NULL){

     if (c==dostr) d=(ppointer)(malloc(KSTR));
     else d = (ppointer)(malloc(sizeof(*stk)*size));

     if (test(0,doxary)){
        d = spd(sp);
        if (dcinstall(n,c,d-4,current)==NULL){ dostop(); return; }
     }
     else {
        memcpy(d,spr(sp),size*sizeof(d)); 
        if (dcinstall(n,c,d,current)==NULL){ dostop(); return; }
     }
  }
  else{
     if(c==domatrix){
        get(&m1);
        if(m1->temp){
           pop();
           nr = m1->nr;
           nc = m1->nc;
           m2 = matobject(nr*nc);
           apply_mtrxcpy(m1,m2);
           push(domatrix,m2);
           c  = (struct message *)(*spc(sp));
           n  = (cp)(spd(spi(1,sp)));
        }
     }

     d=(ppointer)(spd(sp));

     if(c==domatrix){ get(&m1); m1->temp = 0; }

     if (dcinstall(n,c,d,current)==NULL){ dostop(); return; }
  }

  if(notstopped){
     pop();
     pop();
  }
  else{
     swap();
     pop();
  }
}

/*h#f*/ void Define()
/*h# This command is waiting for documentation.*/
{ char           *n,na[KSTR];
  ppointer        d;
  struct message *c;
  Long             size;

  if (AssertItem(1,1,doname,NULL,NULL,NULL,NULL)) StackError("root","define");

  /*h#i(any:a)*/
  /*h#i(name:n)*/

  c  = (struct message *)(*spc(sp));
  n  = (cp)(spd(spi(1,sp)));
  if (*n!=':') strcpy(na,":"); else strcpy(na,"");
  strcat(na,n);
  size  = (Long)(*(stk+sp));
  if (*(stk+sp-2)==NULL){
     if (c==dostr) d=(ppointer)(malloc(KSTR));
     else d = (ppointer)(malloc(sizeof(*stk)*size));

     if (test(0,doxary)){
        d = spd(sp);
        if (dcinstall(na,c,d-4,current)==NULL){
           swap(); pop(); dostop(); return;
        }
     }
     else {
        memcpy(d,spr(sp),size*sizeof(d)); 
        if (dcinstall(na,c,d,current)==NULL){
           swap(); pop(); dostop(); return;
        }
     }
  }
  else{
     d=(ppointer)(spd(sp));
     if (dcinstall(na,c,d,current)==NULL){
        swap(); pop(); dostop(); return;
     }
  }
  pop();
  pop();
}

/*h#f*/ void GetPid()
/*h# Return the pid of the current process.*/
{ Long pid;
 pid = getpid();
  Resultps(doint,&pid); /*h#o(int:login)Process id*/
}

void clearStoring()
{ storing    = 0;
  rstoring   = 0;
  addstoring = 0;
  substoring = 0;
  mulstoring = 0;
  divstoring = 0;
}

/*h#f*/ void GetStoring()
/*h# This command is waiting for further documentation.*/
{ storing = SaveStoring;
}

/*h#f*/ void PutStoring()
/*h# This command is waiting for further documentation.*/
{ SaveStoring=storing; 
  storing = 0;
}

/*h#f*/ void SetCounts()
/*h# This command is waiting for further documentation.*/
{ strcpy(units,"counts"); }

/*h#f*/ void SetEu()
/*h# This command is waiting for further documentation.*/
{ strcpy(units,"eu");     }

/*h#f*/ void SetEun()
/*h# This command is waiting for further documentation.*/
{ strcpy(units,"eun");    }

/*h#f*/ void SetVolts()
/*h# This command is waiting for further documentation.*/
{ strcpy(units,"volts");  }

/*h#f*/ void buildclass()
/*h# This command is waiting for documentation.*/
{ struct dict *d,*old,*super1;
  int vsave;
  Long tst;

  if (test(0,doclass)){                           /*h#i(class:c)*/
     super1 = ctx(0,&tst); 
     if (super1==currentbase) super1=dictclass;
     pop();
  }
  else super1 = dictclass;
  d = dcobj1(super1,NULL,NULL);
  if (test(0,doxary)){
     old = current;
     current = d;
     Resultps(doname,"create");                   /*h#i(xlist:func)The "create" function*/
     swap();
     vsave=visibility;
     visibility=0;
     DEFINE();
     visibility=vsave;
     current = old;
  }
  push(doclass,d); /*h#o(class:d)*/
}

/*h#f*/ void buildobj()
/*h# This command is waiting for documentation.*/
{ struct dict *d,*old,*super1;
  Long tst;
  int  vsave;
  char *use = "class --- object";

//  chk(0,doclass,"obj",1,use);

  vsave = visibility;
  super1 = ctx(0,&tst);
  pop();
  d = dcobj1(super1,NULL,NULL);
  old = current;
  current = d;
  execnew(super1,d);
  current = old;
  push(doobj,d);
  visibility = vsave;
}

/*h#f*/ void closein()
/*h# This command is waiting for further documentation.*/
{ if(txtin){ fclose(txtin); txtin=NULL; }
  txtin = NULL;
  ifinclosed=1;
}

/*h#f*/ void closeout()
/*h# This command is waiting for further documentation.*/
{ if(txtout){ fclose(txtout); txtout=NULL; }
  txtout = NULL;
}

/*h#f*/ void clr()
/*h# This command is waiting for further documentation.*/
{ sp = spbot; /*h#i(any:a1...an)*/
}

Long cnvint(s,x)
Long s,*x;
{ struct message *c;
  double a;
  char st[KSTR];
  Long   i,spold;
  spold=sp;
  for (i=0; i<s; i++) pop();
  c = (struct message *)(*spc(sp));
  if (c==doint){
     (doint->get)(x);
     sp=spold;
     return(1); }
  if (c==doreal) {
     get(&a);
     *x = a;
     sp=spold;
     return(1); }
  if (c==dostr){
     (dostr->get)(st);
     sscanf(st,"%ld",x);
     return(1); 
  }
  else{
     printa("These operands are incompatible!\n");
     sp=spold;
     return(0); }
}

/*h#f*/ void cnvn()
/*h# This command is waiting for further documentation.*/
{ char s[KSTR];
  if ((MessageP)(spc(sp))!=dostr){
     strcpy(s,prn());
     if (*s!='"'){
        pop();               /*h#i(any:a)*/
        Resultps(dostr,s);   /*h#o(name:n)*/
     }
  }
  get(s); pop();
  Resultps(doname,install(s,&names));
}

/*h#f*/ void cnvoary()
/*h# This command is waiting for further documentation.*/
{ struct list *L;
  if (test(0,doxary)){  /*h#i(any:a)*/
     get(&L); pop();
     Resultp(dooary,L); /*h#o(list:L)*/
  }
}

/*h#f*/ void cnvr()
/*h# This command is waiting for documentation.*/
{ double r;

  if (cnvreal(0,&r)){      /*h#i(any:a)*/
     pop();
     Resultpr(doreal,&r);  /*h#o(real:r)*/
  }
  else{
     printa("Unable to convert to a real number.");
     dostop(); return;
  }
}

/*h#f*/ void cnvs()
/*h# This command is waiting for documentation.*/
{ char s[KSTR];
  if ((MessageP)(spc(sp))!=dostr){
     strcpy(s,prn());              /*h#i(any:a)*/
     s[KSTR-1] = '\0';
     if (*s!='"'){
        pop();
        Resultps(dostr,s);         /*h#o(string:s)*/
     }
  }
}

/*###*/ void cnvs_internal()
{ char s[KSTR];
  if ((MessageP)(spc(sp))!=dostr){
     strcpy(s,prn());
     if (*s!='"'){
        pop();
        Resultps(dostr,s);
     }
  }
}

/*h#f*/ void currentclass(thisobj)
/*h# This command is waiting for documentation.*/
struct dict *thisobj;
{ struct dict *d;

  d = *(cxstk+cxsp-1);
  if(d==NULL) push(doclass,NULL);
  else        push(doclass,d->name); /*h#o(class:c)*/
}

/*h#f*/ void currentobj(thisobj)
/*h# Place the current object on the stack.*/
struct dict *thisobj;
{ struct dict *d;

  d = *(cxstk+cxsp-1);
  Resultp(doobj,d); /*h#o(any:a)*/
}

/*h#f*/ void dberr()
/*h# This command is waiting for documentation.*/
{ Resultpi(doboolean,&dberrval); 
  dberrval=0; 
}

/*
/ *h#f* / void dbfirst()
/ *h# This command is waiting for documentation.* /
{ int i,j,nform;
  char *s;

  if (AssertStack(1,doint)) StackError("root","dbfirst");

  get(&dbargc); pop();

  for(i=dbargc; i>0; i--){
     get(dbargv[i]); pop();
  }
  get(&dbnfld); pop();
  for(nform=(dbnfld-1); nform>=0; nform--){ get(dbfld[nform]); pop(); }
  get(dbargv[0]); pop();
  if (dbread(&dbargc,dbargv)) dberrval=0; else dberrval=1;
}
*/

/*
/ *h#f* / void dbnext()
/ *h# This command is waiting for documentation.* /
{ char *s;

  dbargc=0;
  if (dbread(&dbargc,dbargv)) dberrval=0; else dberrval=1;
}
*/

/*h#f*/ void debug1()
/*h# This command is waiting for further documentation.*/
{ char st[KSTR];

  if (stksize()==0) {printf("<empty stack>\n"); return;}

  Dup();
  cnvs();
  get(st); pop();
  printf("%s\n",st);
}

/*h#f*/ void defineobj(thisobj)
/*h# This command is waiting for documentation.*/
struct dict *thisobj;
{ struct dict *current1;

  current1 = current;
  current  = (struct dict *)(thisobj);
  if ((current!=NULL)&&(current!=currentbase)) DEFINE();
  current    = current1;
}

/*h#f*/ void doAftermathTagOff()
/*h# The Aftermath tag is a small box in the lower left corner
  h# of a plot page summarizing the version number and date.
  h# This command turns it off.                                */
  
{ ifAftermathTag = 0;
}

/*h#f*/ void doAftermathTagOn()
/*h# The Aftermath tag is a small box in the lower left corner
  h# of a plot page summarizing the version number and date.
  h# This command turns it on.                                 */
  
{ ifAftermathTag = 1;
}

/*h#f*/ void doEpsilon()
/*h# This command is waiting for documentation.*/
{ if (storing){

    /*     if (AssertStack(1,doreal,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL)) StackError("root","epsilon"); */
    if (AssertStack(1,doreal)) StackError("root","epsilon");

     get(&epsilon); pop(); /*h#iA1(real,eps)*/

     storing=0;
  }
  else Resultpr(doreal,&epsilon); /*h#ob1(real,eps)*/
}

/*h#f*/ void doclosesquare()
/*h# This command is waiting for documentation.*/
{ groupobj(); /*h#i(mark:m)*/
              /*h#i(any:a1 ... an)*/
              /*h#o(list:L)*/
}

/*h#f*/ void docmp()
/*h# This command is waiting for documentation.*/
{ Long c;
                        /*h#i(any:a2)*/
                        /*h#i(any:a1)*/

  c = cmp();
  if (c<0)      c = -1;
  else if (c>0) c =  1;
  Resultpi(doint,&c);   /*h#o(int:c) -1 if a1<a2, 0 if a1=a2, 1 if a1>a2*/
}

/*h#f*/ void docparen()
/*h# This command is waiting for further documentation.*/
{ visible();
  current = currentbase;
  cxpop();
}

/*h#f*/ void dodefault()
/*h# This command is waiting for documentation.*/
{ Resultps(doname,"default"); /*h#o(name:default)*/
}

/*h#f*/ void dofalse()
/*h# This command is waiting for documentation.*/
{ Long t;

  t = 0;
  Resultpi(doboolean,&t); /*h#o(boolean:false)*/
}

/*h#f*/ void dogasdev()
/*h# Return a random number following a standard normal distribution.
  h# The same sequence of random numbers can be achieved by setting the
  h# variable "randomseed". Otherwise, the random seed will be set by
  h# the time, and will be different each time Aftermath is run.*/
{ double r;

  r = gasdev(&randomseed);
  Resultpr(doreal,&r); /*h#o(real:r)*/
}

/*h#f*/ void dohere()
/*h# This command is waiting for further documentation.*/
{ Long n,*pn;

  pn = (Long *) (malloc(8));
  n  = (Long) pn;
  Resultpi(doint,&n); /*h#o(int:n)*/
  free(pn); 
}

/*h#f*/ void doeditson()
/*h# This command is waiting for further documentation.*/
{ EditsOff = 0; }

/*h#f*/ void doeditsoff()
/*h# This command is waiting for further documentation.*/
{ EditsOff     = 1;
  EditsWereOff = 1;
}

/*h#f*/ void donan()
/*h# Return a value of nan (not a number).*/
{ double r;

  r = NAN;

  Resultpr(doreal,&r); /*h#o(real:nan)*/
}
  
/*h#f*/ void doifnan()
/*h# Test if a value is nan (not a number).*/
{ double r;
  long   test;

  get(&r); pop(); /*h#i(real:r)*/

  if(isnan(r)) test = 1; else test = 0;

  Resultpi(doboolean,&test); /*h#o(boolean:test)result*/

}
  
/*h#f*/ void dorandomseed()
/*h# Set the value of the random seed. Normally, this will
  h# be different for each run. By setting the random seed,
  h# the same sequence of random numbers will be generated. */
{ long k;

  if (storing){

     if (AssertStack(1,doint,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL)) StackError("root","randomseed");

     get(&k); pop(); /*h#iA1(int:randomseed)*/
     randomseed = (int)(k&0x7fffffff);

     storing=0;
  }
  else{
     k = (long)randomseed;
     Resultpi(doint,&k); /*h#ob1(int:randomseed)*/
  }
}

/*h#f*/ void doreadcheckon()
/*h# This command is waiting for further documentation.*/
{ Readcheck = 1; }

/*h#f*/ void doreadcheckoff()
/*h# This command is waiting for further documentation.*/
{ Readcheck = 0;
}

/*h#f*/ void dolocaledits()
/*h# This command is waiting for further documentation.*/
{ LocalEdits = 1; }

/*h#f*/ void doinstallededits()
/*h# This command is waiting for further documentation.*/
{ LocalEdits = 0; }

/*h#f*/ void dooparen()
/*h# This command is waiting for further documentation.*/
{ Long tst;

  current = ctx(0,&tst); pop(); /*h#i(any:a)*/
  cxpush(ctx(0,&tst));
}

/*h#f*/ void doopenparen()
/*h# This command is waiting for documentation.*/
{ Resultps(domark,""); }

/*h#f*/ void doopensquare()
/*h# This command is waiting for documentation.*/
{ Resultps(domark,""); /*h#o(mark,m)*/
}

/*h#f*/ void dopi()
/*h# Return the value of pi.*/
{ double p;

  p = 3.14159265358979323846;
  Resultpr(doreal,&p); /*h#o(real:pi)*/
}

/*h#f*/ void docd()
/*h# Change the current working directory.*/
{ char s[KSTR];

  get(s); pop(); /*h#i(string:Scd) The new current working directory.*/

  chdir(s);

}

/*h#f*/ void dopwd()
/*h# Return the current working directory.*/
{ char Spwd[KSTR];

  strcpy(Spwd,getcwd(Spwd,KSTR));

  Resultps(dostr,Spwd); /*h#o(string:Spwd)Current working directory.*/
}

/*h#f*/ void doran1()
/*h# This command is waiting for further documentation.*/
{ static double r;

  r = ran1(&randomseed);
  Resultpr(doreal,&r);  /*h#o(real:r)*/
}

/*h#f*/ void doran2()
/*h# Produce a random number uniformly distributed on the interval [0,1].
  h# The same sequence of random numbers can be achieved by setting the
  h# variable "randomseed". Otherwise, the random seed will be set by
  h# the time, and will be different each time Aftermath is run.*/
{ static double r;

  r = ran2(&randomseed);
  Resultpr(doreal,&r);  /*h#o(real:r)The random number*/
}

/*h#f*/ void doreturn()
/*h# This command is waiting for further documentation.*/
{ ifreturn = 3; }

/*h#f*/ void dotrue()
/*h# This command is waiting for further documentation.*/
{ Long t;

  t = 1;
  Resultpi(doboolean,&t); /*h#o(boolean:true)*/
}

/*h#f*/ void drop()
/*h# This command is waiting for further documentation.*/
{ /*h#i(any:a[1],...,a[n])*/
  /*h#o(any:a[1],...a[n-1])*/
  sp = spi(1,sp);
}

/*h#f*/ void Dup()
/*h# Make a copy of the top item on the stack, and add it to the stack.*/
{ spointer spx,spt;
  Long      sizex; 

  /*h#i(any:a[1]...a[n])*/
  if (stksize()<1) StackError("root","Dup");

  spx = spr(sp);
  spt = (spointer)(stk+sp+1);
  sizex = spt-spx;
  memcpy(spt,spx,sizex*sizeof(spx));
  sp = sp+(spt-spx);
  /*h#o(any:a[1]...a[n],a[n])*/
}

/*h#f*/ void testinclosed()
/*h# Test if the input text file is currently closed.*/
{ Long t=1;
  Long f=0;

  if(ifinclosed) push(doboolean,&t);
  else           push(doboolean,&f);
}

/*h#f*/ void eq()
/*h# This command is waiting for further documentation.*/
{ Long c;
              /*h#i(any:a2)*/
              /*h#i(any:a1)*/
  c = cmp();
  c = (c==0);
  Resultpi(doboolean,&c); /*h#o(boolean:b)*/
}

/*h#f*/ void funcexec()
/*h# This command is waiting for further documentation.*/
{ struct message *c;
  ppointer d;
  Long tst;
  struct dict *dd,*thisobj;

  if (AssertItem(0,2,doname,doxary,NULL,NULL,NULL)) StackError("root","exec");

  if (test(0,doxary)){
     c = (struct message *)(*spc(sp));   /*h#ia1(xlist:func)*/
     d = spd(sp);
     pop();
     cxpush(ctx(1,&tst));
     (c->exc)(c,d,NULL);
     cxpop();
  }
  else if (test(0,doname)){
     c = (struct message *)(*spc(sp));   /*h#ib1(name:n)*/
     d = spd(sp);
     pop();
     exci(d,NULL);
     storing=0;
  }
}

/*h#f*/ void exitfile()
/*h# This command is waiting for further documentation.*/
{ *line = '\0';
  FileStack(0,NULL);
  if (datfil == NULL) newline = knewline;
}

/*h#f*/ void ge()
/*h# This command is waiting for further documentation.*/
{ Long c;

  c = cmp();               /*h#i(any:a2)*/
                           /*h#i(any:a1)*/
  c = (c>=0)&&(c<2);
  Resultpi(doboolean,&c);  /*h#o(boolean:b)*/
}

/*h#f*/ void dowithin()
/*h# This command is waiting for further documentation.*/
{ Long c,c1,c2;

  over();
  swap();
  c2 = cmp();              /*h#i(any:a3)*/
                           /*h#i(any:a2)*/
                           /*h#i(any:a1)*/
  c1 = cmp();
  c  = (c1<=0)&&(c2<=0);
  Resultpi(doboolean,&c);  /*h#o(boolean:b)*/
}

/*h#f*/ void datasizes()
/*h# Display the sizes of the basic data types (int, float, double, etc.)
  h# on this computer.*/
{ Long   ptr;
  short  i;
  char  *bp;
  char   Order[KSTR];

  bp = (char*)(&i);
  i  = 1;
  if(*bp) strcpy(Order,"Little-endian");
  else    strcpy(Order,"Big-endian");

  printf("sizeof( char           ) = %ld\n",sizeof(char           ));
  printf("sizeof( short          ) = %ld\n",sizeof(short          ));
  printf("sizeof( int            ) = %ld\n",sizeof(int            ));
  printf("sizeof( long           ) = %ld\n",sizeof(long           ));
  printf("sizeof( float          ) = %ld\n",sizeof(float          ));
  printf("sizeof( double         ) = %ld\n",sizeof(double         ));
  printf("sizeof( Int            ) = %ld\n",sizeof(Int            ));
  printf("sizeof( Long           ) = %ld\n",sizeof(Long           ));
  printf("sizeof( pointer        ) = %ld\n",sizeof(&ptr           ));
  printf("sizeof( struct list    ) = %ld\n",sizeof(struct list    ));
  printf("byte order               = %s\n" ,Order                  );
}

/*h#f*/ void getDate()
/*h# This command is waiting for further documentation.*/
{ Long n;
  static char ts[40];
  char *s;
  char tsmonth[KSTR],tsampm[3],tdow[4],tmonth[10];
  Long tday,thr,tmin,tsec,tyear;

  n = time(0);
  s = (char *)(ctime(&n));


  sscanf(s,"%s %s %ld %ld:%ld:%ld %ld" 
     ,tdow,tsmonth,&tday,&thr,&tmin,&tsec,&tyear);

  if (!strcmp(tsmonth,"Jan")) strcpy(tmonth,"January"  );
  if (!strcmp(tsmonth,"Feb")) strcpy(tmonth,"February" );
  if (!strcmp(tsmonth,"Mar")) strcpy(tmonth,"March"    );
  if (!strcmp(tsmonth,"Apr")) strcpy(tmonth,"April"    );
  if (!strcmp(tsmonth,"May")) strcpy(tmonth,"May"      );
  if (!strcmp(tsmonth,"Jun")) strcpy(tmonth,"June"     );
  if (!strcmp(tsmonth,"Jul")) strcpy(tmonth,"July"     );
  if (!strcmp(tsmonth,"Aug")) strcpy(tmonth,"August"   );
  if (!strcmp(tsmonth,"Sep")) strcpy(tmonth,"September");
  if (!strcmp(tsmonth,"Oct")) strcpy(tmonth,"October"  );
  if (!strcmp(tsmonth,"Nov")) strcpy(tmonth,"November" );
  if (!strcmp(tsmonth,"Dec")) strcpy(tmonth,"December" );

  if (thr<12) strcpy(tsampm,"am"); 
  else{
     strcpy(tsampm,"pm");
     thr-=12;
  }
  if (thr==0) thr=12;

  sprintf(ts,"%s %ld, %ld"
     ,tmonth,tday,tyear);

  Resultps(dostr,ts); /*h#o(string:ts)*/
}

/*h#f*/ void getcutime()
/*h# This command is waiting for documentation.*/
{ clock_t n;
  double  t,cps;
  long    ncps;

  ncps = CLOCKS_PER_SEC;
  cps  = (double)ncps;
  n    = clock();
  t    = ((double)n)/cps;

  Resultpr(doreal,&t); /*h#o(real:time)*/
}

/*h#f*/ void getid()
/*h# This command is waiting for further documentation.*/
{ char st[KSTR];
                              /*h#i(any:a)*/
  if(stksize()==0){
     Resultps(dostr,"any");
     return;
  }
  else{
     strcpy(st,id());
     pop();
     Resultps(dostr,st);
  }
}

/*h#f*/ void getioerror()
/*h# This command is waiting for further documentation.*/
{ Resultpi(doboolean,&ioerror);  /*h#o(boolean:ioerror)*/
  if(ioerror) ifinclosed=1;
  ioerror=0;
}

/*h#f*/ void getkeycodes()
/*h# Wait for an entry from the keyboard ending with the <return>
  h# key, and return the ascii codes.*/
{ char c;
  Long i;

  while((c=getc(stdin))!='\n'){
     i = (long)c;
     push(doint,&i);
  }
  Result(doint,&i); /*h#o(int:final keycode)*/
}

/*h#f*/ void getkeystring()
/*h# Wait for an entry from the keyboard ending with the <return>
  h# key, and return the string.*/
{ char    S1[KSTR],S2[KSTR];
  char    *cp1,*cp2;
  int     i,n;

  cp1 = S1;
  cp2 = S2;

  fgets(S1,KSTR,stdin);
  n = strlen(S1);

  while(*cp1){ if(isprint(*cp1)) *cp2++ = *cp1; cp1++; }
  *cp2 = 0;

  Resultps(dostr,S2); /*h#o(string:S)The entered string*/
}

/*h#f*/ void getlastc()
/*h# This command is waiting for further documentation.*/
{ Resultpi(doint,&lastc); /*h#o(int:lastc)*/
}

/*h#f*/ void getnfix()
/*h# This command is waiting for further documentation.*/
{ Resultpi(doint,&nfix); /*h#o(int:n)*/
}

/*h#f*/ void getstksize()
/*h# This command is waiting for further documentation.*/
{ Long n;
  printf("getstksize-1\n");
  n = stksize();
  printf("getstksize-2\n");
  Resultpi(doint,&n); /*h#o(int:n)*/
  printf("getstksize-3\n");
}

/*h#f*/ void gettime()
/*h# This command is waiting for further documentation.*/
{ Long n;
  char s1[KSTR],*s2;

  n  = time(0);
  s2 = (char *)(ctime(&n));
  strcpy(s1,s2);
  s1[24] = '\0';
  Resultps(dostr,s1); /*h#o(string:t)*/
}

/*h#f*/ void gettime2()
/*h# This command is waiting for further documentation.*/
{ Long n;
  static char ts[40];
  char *s;
  char tsmonth[4],tsampm[3],tdow[4],tmonth[10];
  Long tday,thr,tmin,tsec,tyear;

  n = time(0);
  s = (char *)(ctime(&n));

  sscanf(s,"%s %s %ld %ld:%ld:%ld %ld" 
     ,tdow,tsmonth,&tday,&thr,&tmin,&tsec,&tyear);

  if (!strcmp(tsmonth,"Jan")) strcpy(tmonth,"January"  );
  if (!strcmp(tsmonth,"Feb")) strcpy(tmonth,"February" );
  if (!strcmp(tsmonth,"Mar")) strcpy(tmonth,"March"    );
  if (!strcmp(tsmonth,"Apr")) strcpy(tmonth,"April"    );
  if (!strcmp(tsmonth,"May")) strcpy(tmonth,"May"      );
  if (!strcmp(tsmonth,"Jun")) strcpy(tmonth,"June"     );
  if (!strcmp(tsmonth,"Jul")) strcpy(tmonth,"July"     );
  if (!strcmp(tsmonth,"Aug")) strcpy(tmonth,"August"   );
  if (!strcmp(tsmonth,"Sep")) strcpy(tmonth,"September");
  if (!strcmp(tsmonth,"Oct")) strcpy(tmonth,"October"  );
  if (!strcmp(tsmonth,"Nov")) strcpy(tmonth,"November" );
  if (!strcmp(tsmonth,"Dec")) strcpy(tmonth,"December" );

  if (thr<12) strcpy(tsampm,"am"); 
  else{
     strcpy(tsampm,"pm");
     thr-=12;
  }
  if (thr==0) thr=12;

  sprintf(ts,"%s %ld, %ld  %ld:%02ld %s"
     ,tmonth,tday,tyear,thr,tmin,tsampm);

  Resultps(dostr,ts); /*h#o(string:t)*/
}

/*h#f*/ void gt()
/*h# This command is waiting for further documentation.*/
{ Long c;

  c = cmp();  /*h#i(any:a2)*/
              /*h#i(any:a1)*/
  c = (c==1);
  Resultpi(doboolean,&c); /*h#o(boolean:b)*/
}

/*h#f*/ void ifrwriting()
/*h# This command is waiting for further documentation.*/
{ Long t;

  if(wasrstoring) t=1; else t=0;

  Resultpi(doboolean,&t); /*h#o(boolean:b)*/
}

/*h#f*/ void ifwriting()
/*h# This command is waiting for further documentation.*/
{ Long t;

  if(wasstoring) t=1; else t=0;

  Resultpi(doboolean,&t); /*h#o(boolean:b)*/
}

/*h#f*/ void ifvisible()
/*h# Check if the next definition will be private or public.*/
{ Long t;
  if(visibility==0) t=1; else t=0;
  Resultpi(doboolean,&t); /*h#o(boolean:b)true if private, false if public.*/
}

/*h#f*/ void invisible()
/*h# This command is waiting for further documentation.*/
{ visibility = 0; }

/*h#f*/ void isclass()
/*h# This command is waiting for documentation.*/
{ Long t;

  if (AssertItem(0,1,doclass,NULL,NULL,NULL,NULL)) t=0; else t=1;
  pop();                    /*h#i(any:a)*/
  Resultpi(doboolean,&t);   /*h#o(boolean:b)*/
}

/*h#f*/ void isint()
/*h# This command is waiting for documentation.*/
{ Long t;

  if (AssertItem(0,1,doint,NULL,NULL,NULL,NULL)) t=0; else t=1;
  pop();                   /*h#i(any:a)*/
  Resultpi(doboolean,&t);  /*h#o(boolean:b)*/
}

/*h#f*/ void ismatrix()
/*h# This command is waiting for further documentation.*/
{ Long t;

  if (AssertItem(0,1,domatrix,NULL,NULL,NULL,NULL)) t=0; else t=1;
  pop();                  /*h#i(any:a)*/
  Resultpi(doboolean,&t); /*h#o(boolean:b)*/
}

/*h#f*/ void isomatrix()
/*h# This command is waiting for further documentation.*/
{ Long t;

  if (AssertItem(0,1,doomatrix,NULL,NULL,NULL,NULL)) t=0; else t=1;
  pop();                  /*h#i(any:a)*/
  Resultpi(doboolean,&t); /*h#o(boolean:b)*/
}

/*h#f*/ void isname()
/*h# This command is waiting for further documentation.*/
{ Long t;

  if (AssertItem(0,1,doname,NULL,NULL,NULL,NULL)) t=0; else t=1;
  pop();                  /*h#i(any:a)*/
  Resultpi(doboolean,&t); /*h#o(boolean:b)*/
}

/*h#f*/ void isoary()
/*h# This command is waiting for documentation.*/
{ Long t;

  if (AssertItem(0,1,dooary,NULL,NULL,NULL,NULL)) t=0; else t=1;
  pop();                  /*h#i(any:a)*/
  Resultpi(doboolean,&t); /*h#o(boolean:b)*/
}

/*h#f*/ void isobj()
/*h# This command is waiting for further documentation.*/
{ Long t;

  t=0;
  pop();                  /*h#i(any:a)*/
  Resultpi(doboolean,&t); /*h#o(boolean:b)*/
}

/*h#f*/ void isreal()
/*h# This command is waiting for documentation.*/
{ Long t;

  if (AssertItem(0,1,doreal,NULL,NULL,NULL,NULL)) t=0; else t=1;
  pop();                  /*h#i(any:a2)*/
                          /*h#i(any:a1)*/
  Resultpi(doboolean,&t); /*h#o(boolean:b)*/
}

/*h#f*/ void issignal()
/*h# This command is waiting for further documentation.*/
{ Long t;

  if (AssertItem(0,1,dosignal,NULL,NULL,NULL,NULL)) t=0; else t=1;
  pop();                  /*h#i(any:a)*/
  Resultpi(doboolean,&t); /*h#o(boolean:b)*/
}

/*h#f*/ void isstr()
/*h# This command is waiting for further documentation.*/
{ Long t;

  if (AssertItem(0,1,dostr,NULL,NULL,NULL,NULL)) t=0; else t=1;
  pop();                  /*h#i(any:a)*/
  Resultpi(doboolean,&t); /*h#o(boolean:b)*/
}

/*h#f*/ void isvector()
/*h# This command is waiting for further documentation.*/
{ Long t;

  if (AssertItem(0,1,dovector,NULL,NULL,NULL,NULL)) t=0; else t=1;
  pop();                  /*h#i(any:a)*/
  Resultpi(doboolean,&t); /*h#o(boolean:b)*/
}

/*h#f*/ void isxary()
/*h# This command is waiting for further documentation.*/
{ Long t;

  if (AssertItem(0,1,doxary,NULL,NULL,NULL,NULL)) t=0; else t=1;
  pop();                  /*h#i(any:a)*/
  Resultpi(doboolean,&t); /*h#o(boolean:b)*/
}

/*h#f*/ void lastdefinition()
/*h# This command is waiting for further documentation.*/
{ Resultps(dostr,S_lastdefinition);
}

/*h#f*/ void le()
/*h# This command is waiting for further documentation.*/
{ Long c;

  c = cmp();              /*h#i(any:a2)*/
                          /*h#i(any:a1)*/
  c = (c<=0)&&(c>-2);
  Resultpi(doboolean,&c); /*h#o(boolean:b)*/
}

/*h#f*/ void lt()
/*h# This command is waiting for further documentation.*/
{ Long c;

  c = cmp();              /*h#i(any:a2)*/
                          /*h#i(any:a1)*/
  c = (c==(-1));
  Resultpi(doboolean,&c); /*h#o(boolean:b)*/
}

/*h#f*/ void ne()
/*h# This command is waiting for further documentation.*/
{ Long c;

  c = cmp();              /*h#i(any:a2)*/
                          /*h#i(any:a1)*/
  c = (c!=0);
  Resultpi(doboolean,&c); /*h#o(boolean:b)*/
}

/*h#f*/ void over()
/*h# This command is waiting for documentation.*/
{ spointer spx,spy,spt;
  Long      sizey,n;

  /*h#i(any:a2)*/
  /*h#i(any:a1)*/
  /*h#o(any:a1)*/
  /*h#o(any:a2)*/
  /*h#o(any:a1)*/

  if (stksize()<2) StackError("root","over");

  spx   = spr(spi(0,sp));
  spy   = spr(spi(1,sp));
  spt   = (spointer)(stk+sp+1);
  sizey = spx-spy;
  memcpy(spt,spy,sizey*sizeof(spx));
  sp    = sp + sizey;
}

/*h#f*/ void parsetxt()
/*h# This command is waiting for further documentation.*/
{ char sd[KSTR],s[KSTR],w[KSTR],*sp,*wp;
  static Long  n;
  char tab='	';
  
  if (AssertStack(1,dostr,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL)) StackError("string","parse");

  get(sd); pop(); /*h#i(string:delimiter)*/
  get(s);  pop(); /*h#i(string:text)*/

  sp = s;
  wp = w;
  n  = 0;

  while(*sp){
     while((*sp) &&  strchr(sd,*sp)) sp++;
     while((*sp) && !strchr(sd,*sp)) if(isprint(*sp)) *wp++ = *sp++; else sp++;
     *wp = 0;
     wp  = w;
     if(*wp){ n++; push(dostr,w); }
  }

//  if((strlen(s)>0)&&(n==0)) n=1;

  Result(doint,&n);
} 

/*h#f*/ void parse1txt()
/*h# This command is waiting for further documentation.*/
{ char sd[KSTR],s[KSTR],w[KSTR],*sp,*wp;
  static Long  n;
  char tab='	';
  
  if (AssertStack(1,dostr,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL)) StackError("string","parse");

  get(sd); pop(); /*h#i(string:delimiter)*/
  get(s);  pop(); /*h#i(string:text)*/

  sp = s;
  wp = w;
  n  = 0;
  while(*sp){
     if   ((*sp) &&  strchr(sd,*sp)) sp++;
     while((*sp) && !strchr(sd,*sp)) if(isprint(*sp)) *wp++ = *sp++; else sp++;
     *wp = 0;
     wp  = w;
     if((*sp)||(*wp)){
       n++;
       push(dostr,w);
       stringstrip();
     }
  }

  if((strlen(s)>0)&&(n==0)) n=1;
  Result(doint,&n);
} 

/*h#f*/ void inparsetxt() /*h# This command is waiting for further documentation.*/
{ char sd[KSTR],s[8192],w[KSTR],*sp,*wp;
  static Long n;
  
  if (AssertStack(1,dostr,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL)) StackError("string","inparse");

  get(sd); pop();            /*h#i(string:delimiter)*/

  if (txtin==NULL) sp=fgets(s,8192,stdin);
  else { sp=fgets(s,8192,txtin);
         s[strlen(s)-1]='\0';
         n = strlen(s);
         while((n>=0)&&(s[n]<32)){
            s[n] = '\0';
            n--;
         }
       }

  n = 0;
  if(sp==NULL){ioerror=1; ifinclosed=1; } /*h#o(string:s)*/
  else{
     sp = s;
     wp = w;
     while(*sp){
        while((*sp) &&  strchr(sd,*sp)) sp++;
        while((*sp) && !strchr(sd,*sp)) if(isprint(*sp)) *wp++ = *sp++; else sp++;
        *wp = 0;
        wp  = w;
        if(*wp){n++; push(dostr,w); }
     }

  }
  if((strlen(s)>0)&&(n==0)) n=1;
  Result(doint,&n);
} 

/*h#f*/ void inparse1txt() /*h# This command is waiting for further documentation.*/
{ char sd[KSTR],s[8192],w[KSTR],*sp,*wp;
  static Long n;
  int ifdelim;
  
  if (AssertStack(1,dostr,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL)) StackError("string","inparse");

  get(sd); pop();            /*h#i(string:delimiter)*/

  if (txtin==NULL) sp=fgets(s,8192,stdin);
  else { sp=fgets(s,8192,txtin);
         s[strlen(s)-1]='\0';
         n = strlen(s);
         while((n>=0)&&(s[n]<32)){
            s[n] = '\0';
            n--;
         }
       }

  n = 0;
  if(sp==NULL){ioerror=1; ifinclosed=1; } /*h#o(string:s)*/
  else{
     sp = s;
     wp = w;
     *wp = 0;

     if(strchr(sd,*sp)){
          push(dostr,w);
          n++;
     }

     while(*sp){
        if   ((*sp) &&  strchr(sd,*sp)) { ifdelim=1; sp++; }
        while((*sp) && !strchr(sd,*sp)) {
           ifdelim=0;
           if(isprint(*sp)) *wp++ = *sp++; else sp++;
        }
        *wp = 0;
        wp  = w;
        if((*sp)||(*wp)||(ifdelim)){
          n++;
          push(dostr,w);
          stringstrip();
        }
     }
  }
  if((strlen(s)>0)&&(n==0)) n=1;
  Result(doint,&n);
}

char* fgetscr(int* eof, char* str, int size, FILE* stream)
{ int c;
  int cr = 0x0d;
  int lf = 0x0a;
  char *sp;

  sp = str;
  c=getc(stream);
  while((c!=cr)&&(c!=EOF)){ *sp++ = c; c=getc(stream); }
  if(*sp != ',') *sp++ = ',';
  *sp = '\0';
  if(c==EOF) *eof = 1;
  c = getc(stream);
  if(c!=lf) ungetc(c,stream);
  return(str);
}

/*h#f*/ void inparsecsv() /*h# This command is waiting for further documentation.*/
{ static char s[8192],w[8192],*sp,*wp;
  static Long n;
  char comma = ',';
  char quote = '"';
  char delim = ' ';
  char done  =  0 ;
  int  eof;
  int  k;

  eof = 0;
  sp  = s;
  *sp = '\0';
  if (txtin==NULL) sp=fgetscr(&eof,s,8192,stdin);
  else{
     sp=fgetscr(&eof,s,8192,txtin);
     n = strlen(s);
     while((n>=0)&&(s[n]<32)){
        s[n] = '\0';
        n--;
     }
  }

  n = 0;
  if(sp==NULL){ioerror=1; ifinclosed=1; } /*h#o(string:s)*/
  else{
     delim = done = comma;
     sp  = s;
     wp  = w;
     *wp = 0;
     while(*sp){
        while((*sp) && (*sp != done)){
                if((delim==comma)&&(*sp==quote)){ delim = quote; done = 0;     }
	   else if((delim==quote)&&(*sp==quote)){ delim = comma; done = comma; }
           else                                   *wp++ = *sp;
	   sp++;
	}
  	sp++;
        *wp = 0;
        wp  = w;
  	*(wp+KSTR-2) = '\0';
        n++;
	push(dostr,w);
	*wp = 0;
     }
  }
  if(eof) n = -1;
  if((strlen(s)>0)&&(n==0)) n=1;
  Result(doint,&n);
} 

/*h#f*/ void readingoff()
/*h# This command is waiting for further documentation.*/
{ reading=2; }

/*h#f*/ void readtxt()
/*h# This command is waiting for further documentation.*/
{ char s[KSTR],*sp;
  int  n;
  
  if (txtin==NULL) sp=fgets(s,KSTR,stdin);
  else { sp=fgets(s,KSTR,txtin);
         s[strlen(s)-1]='\0';
         n = strlen(s);
         while((n>=0)&&(s[n]<32)){
            s[n] = '\0';
            n--;
         }
       }
  if (sp!=NULL){ Resultps(dostr,s); ioerror=0; ifinclosed=0; }
  else         { ioerror=1; ifinclosed=1;                    } /*h#o(string:s)*/
} 

/*h#f*/ void rot()
/*h# This command is waiting for documentation.*/
{ spointer spx,spy,spt;
  Long      sizex,sizey,n;

  /*h#i(any:a3)*/
  /*h#i(any:a2)*/
  /*h#i(any:a1)*/
  /*h#o(any:a2)*/
  /*h#o(any:a3)*/
  /*h#o(any:a1)*/

  if (stksize()<3) StackError("root","rot");

  spx   = spr(spi(1,sp));
  spy   = spr(spi(2,sp));
  spt   = (spointer)(stk+sp+1);
  sizex = spt-spx;
  sizey = spx-spy;
  memcpy(spt,spy,sizey*sizeof(spx));
  memcpy(spy,spx,sizex*sizeof(spx));
  memcpy(spy+sizex,spt,sizey*sizeof(spx));
}

/*h#f*/ void doequal()
/*h# This command is waiting for further documentation.*/
{
  if((Lastc!=NULL)&&(Lastd!=NULL)) push(Lastc,Lastd);  /*h#o(any:a)*/
}

/*h#f*/ void setrstoring()
/*h# Write to a variable and return the result on the stack. */
{ storing    = 1;
  rstoring   = 1;
  addstoring = 0;
  substoring = 0;
  mulstoring = 0;
  divstoring = 0;
}

/*h#f*/ void setstoring()
/*h# Write to a variable. */
{ storing    = 1; 
  rstoring   = 0;
  addstoring = 0;
  substoring = 0;
  mulstoring = 0;
  divstoring = 0;
}

/*h#f*/ void setaddstoring()
/*h# Add to the contents of a variable.
  h#
  h# Examples:
  h#    2. +> r  \ Real variable
  h#    2  +> i  \ Integer
  h#    2. +> x  \ Signal
  h#    2. +> v  \ Vector
  h#    2. +> m  \ Matrix
  h#   "x" +> s  \ String (concatenation) */
{ storing    = 1; 
  rstoring   = 0;
  addstoring = 1;
  substoring = 0;
  mulstoring = 0;
  divstoring = 0;
}

/*h#f*/ void setaddrstoring()
/*h# Add to the contents of a variable and return the contents on the stack.
  h#
  h# Examples:
  h#    2. +>> r  \ Real variable
  h#    2  +>> i  \ Integer
  h#    2. +>> x  \ Signal
  h#    2. +>> v  \ Vector
  h#    2. +>> m  \ Matrix
  h#   "x" +>> s  \ String (concatenation) */
{ storing    = 1; 
  rstoring   = 1;
  addstoring = 1;
  substoring = 0;
  mulstoring = 0;
  divstoring = 0;
}

/*h#f*/ void setsubstoring()
/*h# Subtract from the contents of a variable.
  h#
  h# Examples:
  h#    2. -> r  \ Real variable
  h#    2  -> i  \ Integer
  h#    2. -> x  \ Signal
  h#    2. -> v  \ Vector
  h#    2. -> m  \ Matrix */
{ storing    = 1; 
  rstoring   = 0;
  addstoring = 0;
  substoring = 1;
  mulstoring = 0;
  divstoring = 0;
}

/*h#f*/ void setsubrstoring()
/*h# Subtract from the contents of a variable and return the contents on the stack.
  h#
  h# Examples:
  h#    2. ->> r  \ Real variable
  h#    2  ->> i  \ Integer
  h#    2. ->> x  \ Signal
  h#    2. ->> v  \ Vector
  h#    2. ->> m  \ Matrix */
{ storing    = 1; 
  rstoring   = 1;
  addstoring = 0;
  substoring = 1;
  mulstoring = 0;
  divstoring = 0;
}

/*h#f*/ void setmulstoring()
/*h# Multiply the contents of a variable.
  h#
  h# Examples:
  h#    2. *> r  \ Real variable
  h#    2  *> i  \ Integer
  h#    2. *> x  \ Signal
  h#    2. *> v  \ Vector
  h#    2. *> m  \ Matrix            */
{ storing    = 1; 
  rstoring   = 0;
  addstoring = 0;
  substoring = 0;
  mulstoring = 1;
  divstoring = 0;
}

/*h#f*/ void setmulrstoring()
/*h# Multiply the contents of a variable and return the contents on the stack.
  h#
  h# Examples:
  h#    2. *>> r  \ Real variable
  h#    2  *>> i  \ Integer
  h#    2. *>> x  \ Signal
  h#    2. *>> v  \ Vector
  h#    2. *>> m  \ Matrix */
{ storing    = 1; 
  rstoring   = 1;
  addstoring = 0;
  substoring = 0;
  mulstoring = 1;
  divstoring = 0;
}

/*h#f*/ void setdivstoring()
/*h# Divide the contents of a variable.
  h#
  h# Examples:
  h#    2. /> r  \ Real variable
  h#    2  /> i  \ Integer
  h#    2. /> x  \ Signal
  h#    2. /> v  \ Vector
  h#    2. /> m  \ Matrix            */
{ storing    = 1; 
  rstoring   = 0;
  addstoring = 0;
  substoring = 0;
  mulstoring = 0;
  divstoring = 1;
}

/*h#f*/ void setdivrstoring()
/*h# Divide the contents of a variable and return the contents on the stack.
  h#
  h# Examples:
  h#    2. />> r  \ Real variable
  h#    2  />> i  \ Integer
  h#    2. />> x  \ Signal
  h#    2. />> v  \ Vector
  h#    2. />> m  \ Matrix */
{ storing    = 1; 
  rstoring   = 1;
  addstoring = 0;
  substoring = 0;
  mulstoring = 0;
  divstoring = 1;
}

/*h#f*/ void showcxstk()
/*h# This command is waiting for further documentation.*/
{ Long i;
  char st[KSTR];

  for (i=cxsp-1; i>=0; i--){
    sprintf(st,"Context stack (%ld):  %ld\n",i,(Long)(*(cxstk+i)));
     printa(st);
  }
}

int wordcompare(a,b)
char *a,*b;
{ return(strcmp(a,b)); }

/*h#f*/ void getwords()
/*h# Display the list of words available in the current context defined
  h# by the top element on the stack. Class words and parent class words
  h# are also displayed if available. */
{ char st[KSTR],dashes[KSTR],Card[KSTR];
  struct dict *t,*t1;
  Long del,tst,i,j,ij,k;
  Long nrows,ncols;
  char *spaces = "                                                                     ";
  char *dash = "-";

  del       = 0;
  t         = t1 = ctx(del,&tst);
  pop();                         /*h#i(any:a)*/

  maxword = nwords = 0;
  while((t!=NULL)&&(t!=dictclass)){
     gettree1(t->right);
     t = (DictP)t->name;
     if(t==dictexec) t = NULL;
  }
  t = t1;
  maxword1 = maxword;

  wordbuff  = (char* )malloc((maxword+1)*nwords); 
  pwordbuff = (char**)malloc(nwords*sizeof(char*));

  for(i=0; i<nwords; i++) pwordbuff[i] = wordbuff + i*(maxword+1);

  ncols = (COLS-2)/(maxword1+1);

  dashes[0]=0; for(i=0; i< ((maxword1+1)*ncols); i++) strcat(dashes,dash);

  k = 0;

  if(printm(dashes)) return;

  while((t!=NULL)&&(t!=dictclass)){
     maxword = nwords = 0;
     gettree2(t->right);
     t = (DictP)t->name;
     if(t==dictexec) t = NULL;

     qsort(pwordbuff[0],nwords,maxword1+1,wordcompare);

     nrows = (nwords + (ncols-1))/ncols;

     for(i=0; i<nrows; i++){
        *treeline = 0;
        for(j=0; j<ncols; j++){
           ij = (j*nrows)+i;
           if(ij<nwords){
              strcat(treeline,pwordbuff[ij]);
              strncat(treeline,spaces,(maxword1+1-strlen(pwordbuff[ij])));
           }
        }
        if(printm(treeline)) return;
     }

          if((t==NULL)||(k>0))        { printm(dashes);      }
     else if( t->right->name == NULL) { printm(dashes);      }
     else{                              printm(dashes); k=1; }
  }
  free(pwordbuff);
  free(wordbuff);

}

/*h#f*/ void getwordsx(thisobj)
/*h# This command is waiting for further documentation.*/
struct dict *thisobj;
{ char st[KSTR];
  struct dict *t;
  Long del,tst,i,j,ij;
  Long nrows,ncols;
  char *spaces = "                                                                     ";

  del       = 0;
  t         = ctx(del,&tst);
  pop();                         /*h#i(any:a)*/

  maxword = nwords = 0;
  gettree1(t->right);

  wordbuff  = (char* )malloc((maxword+1)*nwords); 
  pwordbuff = (char**)malloc(nwords*sizeof(char*));

  for(i=0; i<nwords; i++) pwordbuff[i] = wordbuff + i*(maxword+1);

  maxword   = nwords = 0;
  gettree2(t->right);

  qsort(pwordbuff[0],nwords,maxword+1,wordcompare);

  ncols = (COLS-2)/(maxword+1);
  nrows = (nwords + (ncols-1))/ncols;

  for(i=0; i<nrows; i++){
     *treeline = 0;
     for(j=0; j<ncols; j++){
        ij = (j*nrows)+i;
        if(ij<nwords){
           strcat(treeline,pwordbuff[ij]);
           strncat(treeline,spaces,(maxword+1-strlen(pwordbuff[ij])));
        }
     }
     printm(treeline);
  }
  free(pwordbuff);
  free(wordbuff);
}

/*h#f*/ void showwords(thisobj)
/*h# This command is waiting for further documentation.*/
struct dict *thisobj;
{ char st[KSTR];
  struct dict *t;
  Long del,tst;

  del=0;
  t = ctx(del,&tst);
  pop();                         /*h#i(any:a)*/
  showtree(t->right); 
  sprintf(st,"%s\n",treeline);
  printm(st);
  *treeline = '\0';
}

/*h#f*/ void splinv()
/*h# Calculate the RMS level for a given sound pressure level in dB by the
  h# following formula:
  h#
  h#                  rms = (2.9e-9)*exp10(s/20.)*/

{ double rms,s;

  get(&s); pop();                /*h#i(real:spl)*/

  rms = (2.9e-9)*exp10(s/20.);
  Resultpr(doreal,&rms);             /*h#o(real:rms)*/
}

/*h#f*/ void superroot()
/*h# This command is waiting for further documentation.*/
{ Resultp(doclass,dictexec); /*h#o(class:d)*/
}

/*h#f*/ void superuser()
/*h# This command is waiting for further documentation.*/
{ Resultp(doclass,dictuser); /*h#o(class:d)*/
}

/*h#f*/ void setroot()
/*h# This command is waiting for further documentation.*/
{ currentbase  = dictexec;
  current      = currentbase;
  *cxstk       = currentbase;
}

/*h#f*/ void setuser()
/*h# This command is waiting for further documentation.*/
{ currentbase = dictuser;
  current     = currentbase;
  *cxstk      = currentbase;
}

/*h#f*/ void varswab()
/*h# This command is waiting for documentation.*/
{ if (storing){

     if (AssertStack(1,doboolean,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL)) StackError("root","swab?");

     get(&ifswab); pop();  /*h#iA1(boolean:ifswab)*/

     storing=0;
  }
  else Resultpi(doboolean,&ifswab); /*h#ob1(boolean:ifswab)*/
}

/*h#f*/ void swap()
/*h# This command is waiting for further documentation.*/
{ spointer spx,spy,spt;
  Long      sizex,sizey;

  /*h#i(any:a2)*/
  /*h#i(any:a1)*/
  /*h#o(any:a2)*/
  /*h#o(any:a1)*/

  if (stksize()<2) StackError("root","swap");

  spx   = (spr(sp));
  spy   = (spr(spi(1,sp)));
  spt   = (spointer)(stk+sp+1);
  sizex = spt-spx;
  sizey = spx-spy;
  memcpy(spt,spy,sizey*sizeof(spx));
  memcpy(spy,spx,sizex*sizeof(spx));
  memcpy(spy+sizex,spt,sizey*sizeof(spx));
}

/*h#f*/ void vardpi()
/*h# This command is waiting for documentation.*/
{ if (storing){

     if (AssertStack(1,doreal,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL)) StackError("root","dpi");

     get(&dpi); pop();  /*h#iA1(real:d)*/

     storing=0;
  }
  else Resultpr(doreal,&dpi); /*h#ob1(real:d)*/
}

/*h#f*/ void vareditsfull()
/*h# This command is waiting for further documentation.*/
{ if (storing){

     if (AssertStack(1,doboolean,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL)) StackError("root","editsfullrange?");

     get(&ifeditsfull); pop(); /*h#iA1(boolean:ifeditsfull)*/

     storing=0;
  }
  else Resultpi(doboolean,&ifeditsfull); /*h#ob1(boolean:ifeditsfull*/
}

/*h#f*/ void varnbands()
/*h# This command is waiting for further documentation.*/
{ if (storing){

     if (AssertStack(1,doint,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL)) StackError("root","bpo");

     get(&nbands); pop(); /*h#A1(int:nbands)*/

     storing=0;
  }
  else Resultpi(doint,&nbands); /*h#b1(int:nbands)*/
}

/*h#f*/ void varnmax()
/*h# This command is waiting for further documentation.*/
{ if (storing){

     if (AssertStack(1,doint,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL)) StackError("root","amoeba_nmax");

     get(&amoeba_nmax); pop(); /*h#A1(int:nmax)*/

     storing=0;
  }
  else Resultpi(doint,&amoeba_nmax); /*h#b1(int:nmax)*/
}

/*h#f*/ void varndisplay()
/*h# This command is waiting for documentation.*/
{ if (storing){

     if (AssertStack(1,doint,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL)) StackError("root","ndisplay");

     get(&ndisplay); pop(); /*h#iA1(int:n)*/

     if((maxdisplay!=0)&&(ndisplay>maxdisplay)) ndisplay = maxdisplay;

     storing=0;
  }
  else Resultpi(doint,&ndisplay); /*h#ob1(int:n)*/
}

/*h#f*/ void version()
/*h# This command is waiting for further documentation.*/
{ char s[KSTR];

  if ((version1<0)||(version2<0)||(version3<0)) {
     sprintf(s,"%d.%d%dx",version1,version2,-version3);
  }
  else{
     sprintf(s,"%d.%d%d",version1,version2,version3);
  }
  Resultps(dostr,s); /*h#o(string:ver)*/
}

/*h#f*/ void visible()
/*h# This command is waiting for further documentation.*/
{ visibility = 1; }

/*??????????????????*/

/* -------------------------------------------------- */

/*###*/ void dostksize(i,sp1)
Long *i,sp1;
{ if (sp1>spbot) dostksize(i,sp1-(Long)(*(stk+sp1)));
  (*i)++;
} 

/*###*/ Long stksize()
{ Long n,stktemp;
  n = -1;
  stktemp = sp;
  dostksize(&n,stktemp);
  return(n);
}

/*###*/ void Stack(n)
int n;
{ Long k,sp1;

  nsc = 0;
  sp1 = sp;

  while((sp1>5)&&(nsc<n)){
     stackclasses[nsc] = *(struct message **)(stk+sp1-1);
     sp1 -= (Long)(*(stk+sp1));
     nsc++;
  }
  if(nsc<n) stkerror=1; else stkerror=0;
}  

/*###*/ void AssertS(f0,f1,f2,f3,f4,f5,f6,f7,f8,f9,f10,f11,f12,f13,f14,f15,f16)
struct message *f0,*f1,*f2,*f3,*f4,*f5,*f6,*f7,*f8,*f9,*f10;
struct message *f11,*f12,*f13,*f14,*f15,*f16;
{ struct message **args,*Args[17];
  Long t;
  Long i,j,N;

  Args[0]  = f0;  Args[1]  = f1;
  Args[2]  = f2;  Args[3]  = f3;
  Args[4]  = f4;  Args[5]  = f5;
  Args[6]  = f6;  Args[7]  = f7;
  Args[8]  = f8;  Args[9]  = f9;
  Args[10] = f10; Args[11] = f11;
  Args[12] = f12; Args[13] = f13;
  Args[14] = f14; Args[15] = f15;
  Args[16] = f16;

  args = Args;

  for (i=0; i<nsc; i++){
     j = nsc-i-1;
     if(stackclasses[j] != Args[i]){
        stkerror=1;
        return;
     }
  }
}

/*###*/ void AssertI(stacki,n,f0,f1,f2,f3,f4,f5)
Long stacki,n;
struct message *f0,*f1,*f2,*f3,*f4,*f5;
{ struct message **args,*Args[6];
  Long t;
  int i,N;

  Args[0]  = f0;  Args[1]  = f1;
  Args[2]  = f2;  Args[3]  = f3;
  Args[4]  = f4;  Args[5]  = f5;

  args = Args;

  if(stacki>nsc){
     stkerror = 2;
     return;
  }

  for (i=0; i<n; i++){
     if(stackclasses[stacki] == Args[i]) return;
  }
  stkerror=1;
}

/*###*/ Long spi(Long i, Long sp1)
{ if (sp1<=0) return(spbot);
  if (i>0) return(spi(i-1,sp1-(Long)(*(stk+sp1))));
  return(sp1);
} 

/*###*/ struct message **spc(sp1)
Long sp1;
{ if (sp1>0) return((struct message **)(stk+sp1-1));
  else      return(NULL);
}

/*###*/ ppointer spd(sp1)
Long sp1;
{ if (sp1>0) {
     if (*(stk+sp1-2)==NULL) return((ppointer)(spr(sp1)));
     else                   return((ppointer)(*(stk+sp1-2)));
  }
  else return(NULL); 
}

/*###*/ spointer spr(sp1)
Long sp1;
{ if (sp1>0) return((spointer)(stk+sp1-(Long)(*(stk+sp1))+1));
  else      return(NULL); 
}

/*###*/ Long spsize(sp1)
Long sp1;
{ if (sp1>0) return((Long)(*(stk+sp1)));
  else      return(0);
}

/*###*/ spointer sp0()
{ if (sp>0) return((spointer)(stk+sp));
  else      return(NULL); }

/*###*/ void puti(d)
Long d;
{ memcpy(sp0(),&d,sizeof(d));}

/*###*/ Long geti(d)
Long *d;
{ return(*d); }

/*###*/ void Result(struct message *class,Long *data) 
{ Lastc = class;
  Lastd = data;         
}

/*
/ *###* / void Result(class,data) 
struct message *class;
Long *data;
{ Lastc = class;
  Lastd = data;         
}
*/

/*###*/ void Resultp(struct message *class, Long *data) 
{ Lastc = class;
  Lastd = data;
  push(class,data);    
}

/*###*/ void Resulti(struct message *class, Long *data)
{ Lastc  = class;
  Lastd  = &Lastdi;
  Lastdi = *data;
}

/*###*/ void Resultpi(struct message *class, Long *data)
{ Lastc  = class;
  Lastd  = &Lastdi;
  Lastdi = *data;
  push(class,data);    
}

/*###*/ void Resultpb(struct message *class, Long *data)
{ Lastc  = class;
  Lastd  = &Lastdi;
  Lastdi = *data;
  push(class,data);    
}

/*###*/ void Resultpr(struct message *class, double *data)
{ Lastc  = class;
  Lastd  = &Lastdr;
  Lastdr = *data;
  push(class,data);    
}

/*###*/ void Resultps(struct message *class, char *data)
{ Lastc  = class;
  Lastd  = Lastds;
  strcpy(Lastds,data);
  push(class,data);    
}

/*###*/ void push(struct message *class, void *data) 
{ Long spold,k;             
  spold = sp; 
  (class->put)(&data);
  sp++; *(stk+sp) = (spointer)data;
  sp++; *(stk+sp) = (spointer)class;
  sp++; k = sp-spold;
  puti(k); 
}

/*###*/ void cxpush(struct dict *d)
{ if (cxsp<cxmax){
     *(cxstk+cxsp) = d;
     cxsp++; 
  }
  else{
     printa("The context stack is full!\n");
     dostop(); return;
  }
}

/*###*/ struct dict *cxpop()
{ struct dict *d;
  if (cxsp>0) cxsp--;
  d = *(cxstk+cxsp);
  if(cxsp==0) cxsp=1;
  if((d==dictexec)||(d==dictuser)) d = currentbase;
  return(d);
}

/*h#f*/ void docolon()
/*h# This command is waiting for documentation.*/
{           /*h#i(name:n)*/
            /*h#i(any:a)*/
  swap();
  DEFINE();
}

/*###*/ Long exci(char *n, struct dict *thisobjin)
{ struct dict *d,*thisobj;
  struct message *t;
  char *oldname,*ap,ampath[80];
  Long r,s,*i1,*i2,*data;
  char st[KSTR],w1[KSTR],w2[KSTR];

  oldname = n;
  thisobj = thisobjin;
  t = doobj;

  r = 2;
  s = cxsp;
  while ((s>=0)&&notstopped){
     if ((d=find(n,&thisobj))!=NULL){
        ((d->family)->exc)(d->family,d->data,thisobj);
        s=0;
        r=0;
     }
     s--;
     thisobj = *(cxstk+s);
  }

  if (d==NULL) { confused(oldname); }
  if(reading) reading--;
  return(r);
}

/*###*/ Long excc(char *n,struct dict *thisobj)
{ Long t;
   if (reading!=0) { push(doexname,lookup("readingoff",names)); reading=0; }
   if ((t=(n!=NULL))) push(doexname,n); 
  return(!t);
}

Long fence()
{ Long val;

  fenceset();
  if(fencelevel>0) val = fencestk[fencelevel]; else val = spbot;
  return(val);
}

void fenceclear()
{ fencelevel = 0;
}

/*h#f*/ void fenceget()
/*h# This command is waiting for further documentation.*/
{ Resultpi(doint,&fencecount); /*h#o(int:fencecount)*/
}

Long fencepop()
{ Long val;

  fenceset();
  if(fencelevel>0) val = fencestk[fencelevel--]; else val = spbot;
  fenceset();
  return(val);
}

/*###*/ void fencepush()
{ if(fencelevel>=MAXFENCE){
     printf("Error:  Fence stack is full.\n");
     dostop(); return;
  }
  fenceset();
  fencestk[++fencelevel] = sp;
}

/*###*/ void get(void *d)
{ struct message *p;
  p = (pmsg) *spc(sp);
  (p->get)(d); 
}

/*###*/ Long  cmp()
{ struct message *c0,*c1;
  Long c;

  c0 = (pmsg) *spc(sp);
  c1 = (pmsg) *spc(spi(1,sp));
  if (c0!=c1){
     pop();
     pop();

     if(c0==doboolean)      return(-1);
     else if(c1==doboolean) return(1);
     else                   return(-2);

  }
  else{
     c = (c0->cmp)();
     if (c>0)     return(1);
     else if(c<0) return(-1);
     else         return(0);
  }
  return(0);
}

/*h#f*/ void pop()
/*h# Remove the top item from the stack.*/
{ /*h#i(any:a[1]...a[n])*/

  if (sp>spbot){
     sp = sp - spsize(sp);
     fenceset();
  }
  /*h#o(any:a[1]...a[n-1])*/
}

/*###*/ char *prn() 
{ struct message *p;
  p = (pmsg) *spc(sp); 
  return((p->prn)());
}

/*###*/ char *id() 
{ struct message *p;
  if(stksize()==0) return("any");
  else{
     p = (pmsg) *spc(sp); 
     return((p->id)());
  }
}

/*###*/ struct dict *ctx(Long del,void *test1)
{ struct message *p;
  struct dict *d;
  p = *spc(sp);
  d = (p->ctx)(del,test1); 
  return(d);
}

/*###*/ void MakeObject(cc,dd,n)
ppointer *cc,*dd;
int      n;
{ ppointer data,mem;
  Long size;

  *dd = (ppointer) spd(spi(n,sp)); 
  *cc = (ppointer)*spc(spi(n,sp));

  data = (ppointer)(*(stk+spi(n,sp)-2));
  if (data==NULL){
     size = spsize(spi(n,sp))-3;
     if ((MessageP)(*cc) == dostr) size = 64;
     mem  = (ppointer)(malloc(size*sizeof(*stk)));
     memcpy(mem,*dd,size*sizeof(*stk));
     *dd = mem;
  }
}

/*###*/ struct list *grouplist()
{ Long m,n,i,s,t;
  ppointer c,d;
  struct list *L,*Lold,*Lfirst;
	
  m = stksize();

  n=0;
  while(((t=test(n,domark))==0)&&(n<m)) n++;
  if (t==0) {
     printa("Unmatched \"]\"\n");
     dostop(); return(NULL);
  }
  if (t==1){
     Lold = Lfirst = L = (struct list *)(malloc(sizeof(*L)));
     L->c = NULL;
     L->d = NULL;
     L->n = NULL;
     for (i=n-1; i>=0; i--){
        if (i<(n-1)){
           L = (struct list *)(malloc(sizeof(*L)));
           Lold->n = L;
           Lold = L;
        }
        L->c = NULL;
        L->d = NULL;
        L->n = NULL;
        MakeObject(&c,&d,i);
        L->c    = (MessageP)c;
        L->d    = (ppointer*)d;
     }
     sp = spi(n+1,sp);
     return(Lfirst);
  }
  return(0);
}

/*###*/ void groupobj()
{ push(dooary,grouplist()); }

/*###*/ void group()
{ push(doxary,grouplist()); }

