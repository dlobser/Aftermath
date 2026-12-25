/***************************************
 Copyright 2015, by Greg Lobser as an
 unpublished work. All rights reserved.
 ***************************************/

#ifndef global
#define global
#include <stdio.h>
#include "amtypes.h"

#define NL        NULL
#define KSTR      512
#define BIG       1.0E21
#define Exp2(x)   (exp((x)*log(2.)))
#define IA1       7141
#define IA2       8121
#define IA3       4561
#define IC1       54773
#define IC2       28411
#define IC3       51349
#define M1        259200
#define M2        134456
#define M3        243000
#define RM1       (1.0/M1)
#define RM2       (1./M2)
#define SMALL     0.00000000000000000001
#define SWAP(a,b) tempr=(a); (a)=(b); (b)=tempr
#define cp        char *
#define eol       '\n'
#define exp10(x)  (exp((x)*log(10.)))
#define exp2(n)   (1<<n)
#define fc(i)     (bandfref*Exp2((i-bandbref)/nbands))
#define fh(i)     (bandfref*Exp2((i-bandbref+0.5)/nbands))
#define fl(i)     (bandfref*Exp2((i-bandbref-0.5)/nbands))
#define Log2(x)   (log(x)/log(2.))
#define max(x,y)  ((x)>(y) ? (x) : (y))
#define min(x,y)  ((x)<(y) ? (x) : (y))
#define nint(x)   floor(x+0.5)
#define nul       '\0'
#define pi        3.141592653589793
#define pi2       6.28318530717959
#define pmsg      struct message *
#define pow2(n)   (1<<n)
#define rabs(x)   if(x<0.0) x= -x;
#define spl(x)    (20.*log10((x)/0.0000000029))
#define spli(x)   ((2.9e-9)*exp10(x/20.))
#define sq(a)     ((a)*(a))
#define cmultr(r1,c1,r2,c2) (r1*r2-c1*c2)
#define cmulti(r1,c1,r2,c2) (r1*c2+r2*c1)
#define za(i)     (floor(log10(d/(i*rn1))))
#define zb(i)     (floor(log10(d/(i*rn2))))

#define  wrongtype(t) \
 { sprintf(tag,"Error: Attempt to write an incompatible value into a %s variable!\n",t);           \
   printa(tag);    \
   dostop(); }

// #define Debug (!strcmp(CommandString,"debug"))

#define Dashes(n) for(_i=0; _i<n; _i++) printf("-")

struct message { 
  void  (*get)();
  void  (*put)();
  CharP (*prn)(); 
  CharP (*id)(); 
  void  (*exc)(); 
  DictP (*ctx)(); 
  Long  (*cmp)(); 
} ;

struct btab {
  CharP name;
  Long  red;
  BtabP left;
  BtabP right;
};

struct dict {
  CharP     name;
  int       red;
  int       visible;
  MessageP  family;
  ppointer *data; 
  DictP     left;   
  DictP     right;
};

extern FILE *filp;
extern FILE *fedit;
extern FILE *datfil;
extern FILE *txtin;
extern FILE *txtout;
extern FILE *pltf;
extern FILE *logfile;

extern int               Debug;
extern int               _i;
extern void              get(void*);
extern void              printa(CharP);
extern char              S_lastdefinition[];
extern char              line[],units[],STR[];
extern char             *STRP;
extern int               dbargc,dberrval,COLS,ifeditsfull;
extern Long              ndisplay,maxdisplay,nbands;
extern int               version1,version2,version3;
extern int               ifparen;
extern CharP		 dbargv[];
extern char              CommandString[];
extern char              tag[],datfilname[];
extern double            epsilon,dpi;
extern int               dbnfld,visibility;
extern long              randomseed;
extern Long              starttime,linecount,amoeba_nmax;
extern Long              sp,spsave,cxsp,cxmax,npush,spbot,nfix,ifinclosed,lastc;
extern Long              storing,rstoring,logging;
extern Long              addstoring,substoring,mulstoring,divstoring;
extern Long              wasstoring,wasrstoring;
extern Long              k11count,zeroread;
extern int               reading,LocalEdits,EditsOff,EditsWereOff,Readcheck;
extern int               ifAftermathTag;
extern FILE             *fscratch;
extern ppointer          stk;  
extern MessageP		*spc();
extern DictP            *cxstk;
extern ppointer          spd();
extern spointer          spr();
extern spointer          sp0();
extern BtabP             names;
extern struct message   *stackclasses[];
extern Long              nsc,stkerror;
extern Long              ifreturn;

extern struct message   *Lastc;
extern void             *Lastd;

extern Long            (*exc)(char *, struct dict*);
extern Long            exci(char *, struct dict*);
extern Long            excc(char *, struct dict*);

extern DictP           current;
extern DictP           dictobj;

extern MessageP        doobj;
extern MessageP        doexname;
extern MessageP        domark;
extern MessageP        doexec;

extern CharP (*newline)();
extern CharP knewline();
extern CharP fnewline();
extern CharP install(CharP, BtabP*);
extern DictP ctx(Long,void*);

extern int amargc,amargi;
extern CharP amargv[];
extern char  msgtitle_buf[];

/****************************************/

extern BtabP     tabobject(CharP);
extern CharP     lookup(CharP, BtabP);
extern CharP     parse(CharP*,CharP);
extern DictP     find();
extern DictP     simpleFind();
extern Int       number(CharP w);
extern MessageP *spc();
extern int       printm(char[]);
extern void      AssertI();
extern void      AssertS();
extern void      DEFINE();
extern void      Dup();
extern void      Result();
extern void      Resulti();
extern void      Resultp();
extern void      Resultpb();
extern void      Resultpc();
extern void      Resultpi();
extern void      Resultpr();
extern void      Resultps();
extern void      Stack();
extern void      dostop();
extern void      globalinit();
extern void      plt();
extern void      pltfile();
extern void      plttitle();
extern void      pltxname();
extern void      pltyname();
extern void      pop();
extern void      sapinit();
extern void      sgnl();
extern void      swap();
extern void      vctor();

/****************************************/

#endif





