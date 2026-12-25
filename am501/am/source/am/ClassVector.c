/***************************************
 Copyright 2015, by Greg Lobser as an
 unpublished work. All rights reserved.
 ***************************************/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
// #include <malloc.h>
#include <memory.h>
#include <math.h>
#include <fcntl.h>
#include <ctype.h>
#include "errormsg.h"
#include "global.h"
#include "ClassVectorP.h"
#include "ClassSignal.h"
#include "ClassOMatrix.h"
#include "ClassRoot.h"
#include "fitexy.h"

extern void omtrxeread();
extern void omtrxereadi();
extern void omtrxewrited();
extern void omtrxewritef();

FILE   *vfilp;
char   vfname[KSTR];
int    vectorid=0;

DictP    dictvector;
MessageP dovector;

void ClassVectorInit()
{ dovector    = (MessageP)malloc(sizeof(*dovector));

  dovector->get    = getvector;
  dovector->put    = putvector;
  dovector->prn    = prnvector;
  dovector->id     = idvector;
  dovector->exc    = excvector;
  dovector->ctx    = ctxvector;
  dovector->cmp    = cmpvector;

  dictvector = dcobj1(NULL,NULL,NULL);

  dcinstall("*"           ,doexec,vctormul         ,dictvector); /*HELP*/
  dcinstall("+"           ,doexec,vctoradd         ,dictvector); /*HELP*/
  dcinstall("-"           ,doexec,vctorsub         ,dictvector); /*HELP*/
  dcinstall("/"           ,doexec,vctordiv         ,dictvector); /*HELP*/
  dcinstall("accum_length",doexec,vctoracclength   ,dictvector); /*HELP*/
  dcinstall("amax"        ,doexec,vctoramax        ,dictvector);
  dcinstall("amin"        ,doexec,vctoramin        ,dictvector); /*HELP*/
  dcinstall("angles"      ,doexec,vctorangles      ,dictvector);
  dcinstall("anglesinv"   ,doexec,vctoranglesinv   ,dictvector);
  dcinstall("append"      ,doexec,vctorappend      ,dictvector); /*HELP*/
  dcinstall("area"        ,doexec,vctorarea        ,dictvector); /*HELP*/
  dcinstall("aread"       ,doexec,avread           ,dictvector);
  dcinstall("awrite"      ,doexec,avwrite          ,dictvector);
  dcinstall("backwall"    ,doexec,pltbackwall3d    ,dictvector);
  dcinstall("bands"       ,doexec,vctorbands       ,dictvector); /*HELP*/
  dcinstall("clear"       ,doexec,vctorclear       ,dictvector); /*HELP*/
  dcinstall("cleartag"    ,doexec,vctorcleartag    ,dictvector); /*HELP*/
  dcinstall("copy"        ,doexec,vctorcpy         ,dictvector); /*HELP*/
  dcinstall("copycx"      ,doexec,omtrxVcopycx     ,dictvector);
  dcinstall("copycxy"     ,doexec,omtrxVcopycxy    ,dictvector);
  dcinstall("copycy"      ,doexec,omtrxVcopycy     ,dictvector);
  dcinstall("copyrx"      ,doexec,omtrxVcopyrx     ,dictvector);
  dcinstall("copyrxy"     ,doexec,omtrxVcopyrxy    ,dictvector);
  dcinstall("copyry"      ,doexec,omtrxVcopyry     ,dictvector);
  dcinstall("copyx"       ,doexec,vctorcopyx       ,dictvector); /*HELP*/
  dcinstall("copyy"       ,doexec,vctorcopyy       ,dictvector); /*HELP*/
  dcinstall("cwpbands"    ,doexec,vctorcwpsdbands  ,dictvector); /*HELP*/
  dcinstall("directions"  ,doexec,vctordirections  ,dictvector);
  dcinstall("edit"        ,doexec,vctoredit        ,dictvector); /*HELP*/
  dcinstall("envelope"    ,doexec,vctorenvelope    ,dictvector); /*HELP*/
  dcinstall("eread"       ,doexec,omtrxeread       ,dictvector);
  dcinstall("ereadi"      ,doexec,omtrxereadi      ,dictvector);
  dcinstall("ewrited"     ,doexec,omtrxewrited     ,dictvector);
  dcinstall("ewritef"     ,doexec,omtrxewritef     ,dictvector);
  dcinstall("extremes1"   ,doexec,vctorextremes1   ,dictvector);
  dcinstall("extremes2"   ,doexec,vctorextremes2   ,dictvector);
  dcinstall("fetch"       ,doexec,vctorfetch       ,dictvector); /*HELP*/
  dcinstall("fitxy"       ,doexec,vctorfitxy       ,dictvector); /*HELP*/
  dcinstall("functionx"   ,doexec,vfunctionx       ,dictvector); /*HELP*/
  dcinstall("functionxy"  ,doexec,vfunctionxy      ,dictvector); /*HELP*/
  dcinstall("functiony"   ,doexec,vfunctiony       ,dictvector); /*HELP*/
  dcinstall("gnuwrite"    ,doexec,vgnuwrite        ,dictvector); /*HELP*/
  dcinstall("histogram"   ,doexec,vctorhistogram   ,dictvector); /*HELP*/
  dcinstall("imax"        ,doexec,vctorimax        ,dictvector); /*HELP*/
  dcinstall("imin"        ,doexec,vctorimin        ,dictvector); /*HELP*/
  dcinstall("index"       ,doexec,vctorindex       ,dictvector); /*HELP*/
  dcinstall("insert"      ,doexec,vctorinsert      ,dictvector); /*HELP*/
  dcinstall("interpxy"    ,doexec,vctorinterpxy    ,dictvector);
  dcinstall("interpxY"    ,doexec,vctorinterpxY    ,dictvector);
  dcinstall("interpXy"    ,doexec,vctorinterpXy    ,dictvector);
  dcinstall("interpXY"    ,doexec,vctorinterpXY    ,dictvector);
  dcinstall("intersect1"  ,doexec,vctorintersect1  ,dictvector);
  dcinstall("intersect2"  ,doexec,vctorintersect2  ,dictvector);
  dcinstall("lookup"      ,doexec,vctorlookup      ,dictvector); /*HELP*/
  dcinstall("max"         ,doexec,vctormax         ,dictvector); /*HELP*/
  dcinstall("min"         ,doexec,vctormin         ,dictvector); /*HELP*/
  dcinstall("mp"          ,doexec,vctorgetmp       ,dictvector); /*HELP*/
  dcinstall("norm"        ,doexec,vctornorm        ,dictvector); /*HELP*/
  dcinstall("np"          ,doexec,vctorgetnp       ,dictvector); /*HELP*/
  dcinstall("ntagfields"  ,doexec,nvtagfields      ,dictvector);
  dcinstall("pltspline"   ,doexec,pltspline        ,dictvector);
  dcinstall("pack"        ,doexec,vpack            ,dictvector); /*HELP*/
  dcinstall("pbands"      ,doexec,vctorpsdbands    ,dictvector); /*HELP*/
  dcinstall("put"         ,doexec,vctorput         ,dictvector); /*HELP*/
  dcinstall("rainflow"    ,doexec,vctorrainflow    ,dictvector);
  dcinstall("rangemax"    ,doexec,rangemax         ,dictvector);
  dcinstall("rangemin"    ,doexec,rangemin         ,dictvector);
  dcinstall("remove"      ,doexec,vctorremove      ,dictvector);
  dcinstall("reservoir"   ,doexec,vctorreservoir   ,dictvector);
  dcinstall("resolve"     ,doexec,vctorresolve     ,dictvector); /*HELP*/
  dcinstall("reverse"     ,doexec,vctorreverse     ,dictvector); /*HELP*/
  dcinstall("rightwall"   ,doexec,pltrightwall3d   ,dictvector);
  dcinstall("rotate"      ,doexec,vctorrotate      ,dictvector);
  dcinstall("shock"       ,doexec,shock            ,dictvector);
  dcinstall("shock1"      ,doexec,shock1           ,dictvector); /*HELP*/
  dcinstall("shock2"      ,doexec,shock2           ,dictvector);
  dcinstall("show"        ,doexec,vctorshow        ,dictvector);
  dcinstall("spl"         ,doexec,vctorspl         ,dictvector); /*HELP*/
  dcinstall("sort"        ,doexec,vctorsort        ,dictvector); /*HELP*/
  dcinstall("spline"      ,doexec,vctorspline      ,dictvector); /*HELP*/
  dcinstall("splinexy"    ,doexec,vctorsplinexy    ,dictsignal); /*HELP*/
  dcinstall("splint"      ,doexec,vctorsplint      ,dictvector); /*HELP*/
  dcinstall("splint_mono" ,doexec,vctorsplint_mono ,dictvector); /*HELP*/
  dcinstall("splinv"      ,doexec,vctorispl        ,dictvector); /*HELP*/
  dcinstall("sqrt"        ,doexec,vctorsqrt        ,dictvector); /*HELP*/
  dcinstall("sum"         ,doexec,vctorsum         ,dictvector); /*HELP*/
  dcinstall("swapxy"      ,doexec,vctorswapxy      ,dictvector); /*HELP*/
  dcinstall("tag"         ,doexec,getvtag          ,dictvector);
  dcinstall("tagfield"    ,doexec,getvtagfield     ,dictvector);
  dcinstall("tmax"        ,doexec,vctortmax        ,dictvector); /*HELP*/
  dcinstall("tmin"        ,doexec,vctortmin        ,dictvector); /*HELP*/
  dcinstall("truncate"    ,doexec,vctortruncate    ,dictvector); /*HELP*/
  dcinstall("vdraw"       ,doexec,pltvdraw         ,dictvector);
  dcinstall("xmax"        ,doexec,vctorxmax        ,dictvector); /*HELP*/
  dcinstall("xmin"        ,doexec,vctorxmin        ,dictvector); /*HELP*/

}

/********** Class Methods **********/

void getvector(v)
VectorP *v;
{ *v = (VectorP)(spd(sp)); }

void putvector()
{ }

CharP prnvector()
{ static char s[40];
  VectorP v;
  v = (VectorP)(spd(sp));
  sprintf(s,"<V%u:%ld/%ld>>",v->id,v->np,v->mp);
  return(s);
}

CharP idvector()
{ return("vector"); }

void excvector(c,d)
MessageP  c;
VectorP   *d;
{ VectorP  v;
  OMatrixP m;
  Long     i,n;
  double  *dp;

  push(c,d);
  if (storing){
     if(     test(1,dosignal)) vctorcpy();
     else if(test(1,doreal  )) vctorput();
     else if(test(1,dovector)) vctorcpy();
     else if(test(1,doomatrix)){
        get(&v); pop();
        get(&m); pop();
        n = m->nr;
        if(n>v->mp) n = v->mp;
        v->np = n;
        if((m->nc)<2){
           dp = v->x;
           memcpy(v->y,m->data,n*sizeof(double));
           for(i=0; i<n; i++) *dp++ = i;
        }
        else{
           memcpy(v->x,m->data      ,n*sizeof(double));
           memcpy(v->y,m->data+m->nr,n*sizeof(double));
        }
        Result(dosignal,v);
      }
     if(rstoring) push(c,d);
  }
  storing  = 0;
  rstoring = 0;
}

DictP ctxvector()
{ return(dictvector); }

Long  cmpvector()
{ } 

/********** Local Functions **********/

#define response(x,yp,yn)					\
  r  = (p0*x)+(p1*xo)+(q1*r1)+(q2*r2);				\
  a1 = a2;							\
  a2 = a3;							\
  a3 = r ;							\
  r2 = r1;							\
  r1 = r ;							\
  if (flagRel!=0) a3=r-x;                                       \
  if (j>0){							\
     if ((a2>a1)&&(a2>a3)){					\
        a123 = a1 - (2.0*a2) + a3;				\
        if (a123!=0.0){						\
           peak = (a2-(sq(a1-a3)/(8.0*a123)));			\
           if (peak>yp) yp=peak;       				\
           found_p = 1;						\
        }							\
     }								\
     else if ((a2<a1)&&(a2<a3)){				\
        a123 = a1 - (2.0*a2) + a3;				\
        if (a123!=0.0){						\
           peak = (a2-(sq(a1-a3)/(8.0*a123)));			\
           if (peak<yn) yn=peak;				\
           found_n = 1;						\
        }							\
     }								\
  }								\
  xo = x;							\


/*###*/ double avg(n,x1,s)
Long n;
double x1;
SignalP s;
{ DoubleP t;
  double  sum;
  Long    i,np;

  np = s->np;

  if(n == 0) return(0.0);
  if(n == 1) return(*(s->data + np - 1) - x1);

  if(n>np) n = np; 

  t = (s->data)+np-n;
  sum = *t++;
  for(i=1; i<n; i++) sum += *t++;
  sum /= (double)n;
  return(sum-x1);
}  

/*###*/ double getlog(x)
double x;
{ if (x>0.0) return(log(x)); else return(-BIG); }

/*###*/ double nop(x)
double x;
{ return(x); }

/*###*/ Long getvi1i2(v,i1,np,mp)
  LongP i1,np;
  VectorP v;
  Long  mp;
{ DoubleP xp;
  double  t1,t2;
  Long    i,i2,npsave;

  if (AssertItem(0,2,doreal,doint,NL,NL,NL)||AssertItem(1,2,doreal,doint,NL,NL,NL)) StackErrori("vector","range");

  xp     = v->x;
  npsave = *np;
  *np    = 0;
  i2     = 0;
  if (test(0,doint)) {
     get(np);
     pop();
  }
  else { 
     if (cnvreal(0,&t2)){
        pop();
        i=-1;
        while((*(xp+i+1)<t2)&&((i+1)<npsave)) i++; 
        i2=i;
     }
     else return(0);
  }

  if (test(0,doint)) {
     get(i1);
     pop();
  }
  else {
     if (cnvreal(0,&t1)){
        pop();
        i=0;
        while((*(xp+i)<t1)&&(i<(i2+1))) i++; 
        *i1 = i;
     }
     else return(0);
  }

  if (*i1<0)            *i1 = 0;
  if (*i1>mp)           *i1 = mp;
/*if (i2<*i1)            i2 = *i1;*/
  if ((i2+1)>npsave)     i2 = npsave-1;
  if (*np==0)           *np = i2-*i1+1;
  if (*np<0)            *np = 0;
  if ((*np+*i1)>mp)     *np = (mp-*i1);
  if ((*np+*i1)>npsave) *np = (npsave-*i1);

  return(1);
}

/*###*/ void spline(y,y2,n)
DoubleP y,y2;
Long n;
{ DoubleP u;
  Long i,k;
  double p,qn,sig,un;

  u = (DoubleP)malloc(n*sizeof(double));

  y2[0] = u[0] = 0.0;

  for(i=1; i<(n-1); i++){
     p     = (y2[i-1]/2)+2;
     y2[i] = -0.5/p;
     u[ i] = y[i+1] - (2.0*y[i]) + y[i-1];
     u[ i] = ((3.0*u[i])-(0.5*u[i-1]))/p;
  }

  qn = un = 0.0;

  y2[n-1] = (un - (qn*u[n-2]))/(qn*y2[n-2]+1.0);

  for(k=(n-2); k>=0; k--){
     y2[k] = y2[k] * y2[k+1] + u[k];
  }

  free(u);
}

/*###*/ VectorP vctrobject(mp)
  Long mp;
{ VectorP v;
  DoubleP dx,dy;
  double  r;
  if(
    ((v =(VectorP)(malloc(   sizeof(*v ))))!=NULL)
  &&((dx=(double        *)(malloc((mp+1)*sizeof(r  ))))!=NULL)
  &&((dy=(double        *)(malloc((mp+1)*sizeof(r  ))))!=NULL)
  ){
     v->np = v->np_r = 0;
     v->mp = v->mp_r = mp;
     v->x  = v->x_r  = dx;
     v->y  = v->y_r  = dy;
     v->id = (++vectorid);
     strcpy(v->tag,"");
     return(v);}
  else {
     printa("Unable to allocate memory for this vector.\n");
     dostop(); return(NULL); }
}

/********** Installed Functions **********/

/*h#f*/ void avread()
/*h# Read in a vector from an ascii file.*/
{ VectorP v;
  DoubleP xp,yp;
  CharP   sp,sp2;
  double  t1,t2;
  char    line[512],kkey[20];
  int     keyword,ntag;
  Long    i,np;
  Long    i1;
  char    st[512];

  if (AssertStack(2,dostr,dovector,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL)) StackError("vector","aread");

  get(&v);     pop(); /*h#i(vector:v)*/
  get(vfname); pop(); /*h#i(string:fname)*/

  t1 = t2 = BIG;
  i1 = -1;
  np = 0;

  if ((vfilp=fopen(vfname,"rb"))==NULL) {
     sprintf(st,"Unable to open \"%s\"\n",vfname);
     printa(st);
     dostop(); return;
  }
  else{
     ntag = 0;
     xp   = v->x;
     yp   = v->y;
     do {
        *line = getc(vfilp);
        keyword = (*line=='#');
        if (keyword){
           fgets(line,512,vfilp);
           sscanf(line,"%s",kkey);
           if (!strcmp(kkey,"np")){
              sscanf(line,"%s %ld",kkey,&(v->np));
              if((v->np)==0){
                 drop();
                 drop();
                 return;
	      }
              if((v->np)>(v->mp)) v->np = v->mp;
           }
           else if (!strcmp(kkey,"tag")){
              sp  = line;
              sp2 = sp + strlen(sp);
              while((*sp!=' ')&&(*sp!='\0'))    sp++;
              while((*sp==' ')&&(*sp!='\0'))    sp++;
              while((!isgraph(*sp2))&&(sp2>sp)) sp2--;
              *(sp2+1) = '\0';
              strncpy(tagfield[ntag],sp,KSTR);
              ntag++;
           }
        }
        if (ntag>0){
           strcpy(v->tag,"\\");
           for(i=0; i<ntag; i++){
              strncat(v->tag,tagfield[i],255-strlen(v->tag));
              strcat(v->tag,"\\");
           }
        }
     } while(keyword);
     ungetc(*line,vfilp);
       
                                  /*h#i(real|int:t1|i1)Starting time -or- index*/
                                  /*h#i(real|int:t2|i2)Ending time -or- length*/
     if (test(0,doint)){
        get(&np); pop();
     }
     else { cnvreal(0,&t2); pop(); }

     if (test(0,doint)){
        get(&i1); pop();
     }
     else { cnvreal(0,&t1); pop(); }
     
     i= -1;   
     if (i1>=0){
        fseek(vfilp,(Long)(2*i1*15),1);
        fscanf(vfilp,"%lf %lf",xp,yp);
     }
     else do {
        fscanf(vfilp,"%lf %lf",xp,yp); 
        i++;
     } while(*xp<t1);

     if (i>-1) i1=i;
     if (i1+np > v->np) np = (v->np)-i1;

     i=1;
     if (np>0) for (i=1; i<np; i++) 
          fscanf(vfilp,"%lf %lf",xp+i,yp+i);
     else do {
        fscanf(vfilp,"%lf %lf",xp+i,yp+i);
        i++;
     } while(*(xp+i)<t2);

     if (np>i) v->np = np; else v->np = i;
     if ((v->np)>(v->mp)) v->np = v->mp;
     fclose(vfilp); vfilp=NULL;
  }
  Result(dovector,v); /*h#=(vector:v)*/
}

/*h#f*/ void avwrite()
/*h# Write a vector to an ascii file.*/
{ VectorP v;
  DoubleP xp,yp;
  CharP   tp;
  int     ntag;
  Long    i;
  char form[KSTR];

  if (AssertStack(2,dostr,dovector,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL)) StackError("vector","awrite");

  get(&v);     pop(); /*h#i(vector:v)*/
  get(vfname); pop(); /*h#i(string:fname)*/

  if ((vfilp=fopen(vfname,"wb"))==NULL) 
     printa("Unable to open file\n");
  else{
     if (nfix>=0) sprintf(form,"%%.%ldlf %%.%ldlf\n", nfix, nfix);
     else         sprintf(form,"%%.%ldle %%.%ldle\n",-nfix,-nfix);
     xp = v->x;
     yp = v->y;
     strcpy(tagparse,v->tag);
     ntag = 0;
     tp = tagparse;
     tp = (CharP)strtok(tagparse,"\\");
     if (tp!=NULL){
        strcpy(tagfield[0],tp);
        ntag++;
        while ((tp=(CharP)strtok(NULL,"\\"))!=NULL){
           strcpy(tagfield[ntag],tp);
           ntag++;
        }
     }
     fprintf(vfilp,"#np  %-14ld\n",v->np);
     for (i=0; i<ntag;    i++) fprintf(vfilp,"#tag %s\n",tagfield[i]);
     for (i=0; i<(v->np); i++) fprintf(vfilp,form,*(xp+i),*(yp+i));

     fclose(vfilp); vfilp=NULL;
  }
  Result(dovector,v); /*h#=(vector:v)*/
}

/*h#f*/ void getvtag()
/*h# Access (read or write) the current tag string. The tag is a string up
  h# to 255 characters that can be written with the vector to an ascii
  h# file. Separate fields are written to separate lines. In the tag string
  h# the fields are separated by a "\" character.*/
{ VectorP s;
  CharP sp;

  get(&s); pop(); /*h#iA2b1(vector:v)*/

  sp = s->tag;
  if (storing){
     get(tag); pop(); /*h#iA1(string:tag)*/
     if (*tag=='\\')
        strncpy(s->tag,tag,KSTR);
     else{
        strncat(s->tag,tag,255-strlen(sp));
        strcat(s->tag,"\\");
     }
     storing=0;
  }
  else Resultps(dostr,sp); /*h#ib1(string:tag)*/
}

/*h#f*/ void getvtagfield()
/*h# Access (read or write) a single field within the vector tag string.*/
{ VectorP s;
  CharP sp,tp,dl;
  int i,nf,ntag;

  if (AssertStack(2,doint,dovector,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL)) StackError("vector","tagfield");

  get(&s);  pop(); /*h#iA3b2(vector:v)*/
  get(&nf); pop(); /*h#iA2b1(int:nf)*/

  sp = s->tag;

  dl = "\\";
  
  strcpy(tagparse,s->tag);
  ntag = 0;
  tp = tagparse;
  tp = (CharP)strtok(tagparse,dl);
  if (tp!=NULL){
     strcpy(tagfield[0],tp);
     ntag++;
     while ((tp=(CharP)strtok(NULL,dl))!=NULL){
        strcpy(tagfield[ntag],tp);
        ntag++;
     }
  }
  if (storing){
     get(tag); pop();                   /*h#iA1(string:tag)*/
     if (nf>ntag){ nf=ntag; ntag++; }
     strcpy(tagfield[nf],tag);
     strcpy(s->tag,dl);
     for(i=0; i<ntag; i++){
        strcat(s->tag,tagfield[i]);
        strcat(s->tag,dl);
     }
     storing=0;
  }
  else{
     sp = tagfield[nf];
     if (sp!=NULL) Resultps(dostr,sp); else Resultps(dostr,""); /*h#ib1(string:tag)*/
  }
}

/*h#f*/ void nvtagfields()
/*h# Return the number of fields in a vector's tag string.*/
{ VectorP s;
  CharP sp;
  char  c[2],ss[KSTR];
  Long i;

  get(&s); pop(); /*h#i(vector:v)*/

  sp = s->tag;
  strncpy(ss,sp,KSTR);
  sp = ss;
  c[0] = *sp; c[1] = '\0';
  sp++;
  sp = (CharP)strtok(sp,c);
  i=1;
  while(sp!=NULL){
     sp = (CharP)strtok(NULL,c);
     i++;
  }
  i--;
  Resultpi(doint,&i); /*h#o(int:n)*/
}
  
/*h#f*/ void vctorrotate()
/*h# Rotate a vector. Data values are shifted to the right by n
  h# positions. Values that would be shifted off the end of the vector are
  h# then moved to the start of the vector.*/
{ VectorP v;
  DoubleP a,b,t;
  Long   i,n,n2,np;

  if (AssertStack(2,doint,dovector,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL))
     StackError("vector","rotate");

  get(&v); pop(); /*h#i(vector:v)*/
  get(&n); pop(); /*h#i(int:n)Number of positions to shift*/

  np = v->np;

  if((t=(DoubleP)malloc(np*sizeof(double)))==NULL){
     printf("Unable to allocate memory in <rotate>.\n");
     dostop(); return;
  }

  if(n<0) n += np;

  a  = v->x;
  b  = t+n;
  n2 = np-n;
  i  = 0;
  while((i++)<n2) *b++ = *a++;  b=t; i--;
  while((i++)<np) *b++ = *a++;  b=t; a = v->x; i=0;
  while((i++)<np) *a++ = *b++;

  a  = v->y;
  b  = t+n;
  n2 = np-n;
  i  = 0;
  while((i++)<n2) *b++ = *a++;  b=t; i--;
  while((i++)<np) *b++ = *a++;  b=t; a = v->y; i=0;
  while((i++)<np) *a++ = *b++;

  free(t);
  Result(dovector,v); /*h#=(vector:v)*/
}

/*h#f*/ void shock()
/*h# Calculate an acceleration shock response spectrum to an acceleration input.*/
{ VectorP v,vp,vn;
  SignalP s;
  double  Q,w,a,b,df,dt,f1,f2,xi,xo,freq;
  double  primary_p,primary_n,primary;
  double  residual_p,residual_n,residual;
  double  maxr_p,maxr_n,maxr;
  double  r,p0,p1,q1,q2,a1,a2,a3,r1,r2,peak,a123,xlast;
  DoubleP t;
  double  x1;
  int     j,found_p,found_n,linfreq;
  int     i,nf,np,flagRel,flagPRM;

  if (AssertStack(11,doint,doint,doreal,doreal,doreal,doreal,doint,
		  dosignal,dovector,dovector,dovector,NL,NL,NL,NL,NL,NL)) StackError("vector","shock");

  get(&v);       pop(); /*h#i(vector:v)Receive the maxi-max spectrum*/
  get(&vn);      pop(); /*h#i(vector:vn)Receive the negative spectrum*/
  get(&vp);      pop(); /*h#i(vector:vp)Receive the positive spectrum*/
  get(&s);       pop(); /*h#i(signal:s)The input time history*/
  get(&nf);      pop(); /*h#i(int:nf)Number of frequencies in the shock spectra*/
  get(&f2);      pop(); /*h#i(real:f2)Upper frequency*/
  get(&f1);      pop(); /*h#i(real:f1)Lower frequency. Negative: space frequencies logarithmically.*/
  get(&Q);       pop(); /*h#i(real:Q)Damping: Q = 1/2*zeta*/
  get(&xlast);   pop(); /*h#i(real:xlast)*/
  get(&flagPRM); pop(); /*h#i(int:flagPRM)-1:primary, 0:max, 1:residual response*/
  get(&flagRel); pop(); /*h#i(int:flagRel)0:absolute, 1:relative response*/

  linfreq = 0;
    
  dt     = s->dt;
  t      = s->data; 
  np     = s->np;
  v->np  = 0;
  vp->np = 0;
  vn->np = 0;

  if (f1<0.0) { linfreq=1; f1 = -f1; }

  if (linfreq) df = (f2-f1)/nf;
  else         df = log(f2/f1)/(nf-1);
  for (i=0; i<nf; i++){
     t = s->data; 
     if (linfreq) w = (df*i+f1)*pi2;
     else         w = exp(df*i+log(f1))*pi2;
     if (Q>0.){
        a  = sqrt(4.*Q*Q-1.);
        p0 = w*dt/Q;
        b  = a*p0/2.;
        p1 = p0*exp(-p0/2.)*(((2.*Q*Q-1.)*sin(b)/a)-cos(b));
        q1 = 2.*exp(-p0/2.)*cos(b);
        q2 = -exp(-p0);
     }
     else{
        p0 = 0.0;
        p1 = sin(w*dt)*w*dt;
        q1 = cos(w*dt)*2.;
        q2 = -1.0;
     }

     a2 = a3 = r1 = r2 = 0.0;
     xo = x1 = *t;
     primary = primary_p = primary_n = 0.0;
     for (j=0; j<np; j++) {
        xi = *(t++)-x1;
        response(xi,primary_p,primary_n)
     }
     if (xlast==(-1.)) xlast = xi;
     peak=a3;
     if (peak>primary_p) primary_p=peak;
     if (peak<primary_n) primary_n=peak;
     rabs(primary_p)
     rabs(primary_n)
     primary=max(primary_p,primary_n);
     
     if (flagPRM>=0){
        j        = 1;
        found_p  = 0;
        found_n  = 0;
        residual_p = residual_n = 0.0;
        xi       = xlast;
        while (!(found_p||found_n)) { 
           response(xi,residual_p,residual_n) 
        }
        if (peak>primary_p) residual_p=peak;
        if (peak<primary_n) residual_n=peak;
        rabs(residual_p)
        rabs(residual_n)
        residual=max(residual_p,residual_n);
     }

     if (flagPRM<0){
        maxr   = primary;
        maxr_p = primary_p;
        maxr_n = primary_n;
     }
     else if (flagPRM>0){
        maxr   = residual;
        maxr_p = residual_p;
        maxr_n = residual_n;
     }
     else {
        maxr   = max(primary  ,residual);
        maxr_p = max(primary_p,residual_p);
        maxr_n = max(primary_n,residual_n);
     }
     if (linfreq) freq = df*i+f1;
     else         freq = exp(df*i+log(f1));
     vctoraddone(v,freq,maxr);
     vctoraddone(vp,freq,maxr_p);
     vctoraddone(vn,freq,maxr_n);
  }
  push   (dovector,vp);  /*h#o(vector:vp)*/
  push   (dovector,vn);  /*h#o(vector:vn)*/
  Resultp(dovector,v);   /*h#o(vector:v)*/
}

/*h#f*/ void shock1()
/*h# This command is waiting for further documentation.*/
{ VectorP v,vp,vn;
  SignalP s;
  double  Q,w,a,b,df,dt,DT,f1,f2,fn,xi,xj,xk,freq,xo;
  double  primary_p,primary_n,primary;
  double  residual_p,residual_n,residual;
  double  maxr_p,maxr_n,maxr;
  double  r,p0,p1,q1,q2,a1,a2,a3,r1,r2,peak,a123;
  DoubleP t;
  double  x1,npsw,ri;
  Long    nri;
  int     i,j,k,found_p,found_n,linfreq;
  int     nf,np,flagRel,flagPRM;
  

  if (AssertStack(12,doint,doint,doreal,doreal,doreal,doreal,doint,doint,
		  dosignal,dovector,dovector,dovector,NL,NL,NL,NL,NL)) StackError("vector","shock1");

  get(&v);       pop(); /*h#i(vector:v)*/
  get(&vn);      pop(); /*h#i(vector:vn)*/
  get(&vp);      pop(); /*h#i(vector:vp)*/
  get(&s);       pop(); /*h#i(signal:s)*/
  get(&nri);     pop(); /*h#i(int:nri)*/
  get(&nf);      pop(); /*h#i(int:nf)*/
  get(&f2);      pop(); /*h#i(real:f2)*/
  get(&f1);      pop(); /*h#i(real:f1)*/
  get(&Q);       pop(); /*h#i(real:Q)*/
  get(&npsw);    pop(); /*h#i(real:npsw)*/
  get(&flagPRM); pop(); /*h#i(int:flagPRM)*/
  get(&flagRel); pop(); /*h#i(int:flagRel)*/

  linfreq = 0;
    
  DT     = s->dt;
  t      = s->data; 
  np     = s->np;
  v->np  = 0;
  vp->np = 0;
  vn->np = 0;

  if (f1==0.0) f1 = -1.0;
  if (f1<0.0) { linfreq=1; f1 = (-1.)*f1; }

  if (linfreq) df = (f2-f1)/(nf-1);
  else         df = log(f2/f1)/(nf-1);
  for (i=0; i<nf; i++){
     t = s->data; 
     if (linfreq) fn = (df*i+f1);
     else         fn = exp(df*i+log(f1));
     w     = fn*pi2;
     if (Q>0.){
        a  = sqrt(4.*Q*Q-1.);
        p0 = w*dt/Q;
        b  = a*p0/2.;
        p1 = p0*exp(-p0/2.)*(((2.*Q*Q-1.)*sin(b)/a)-cos(b));
        q1 = 2.*exp(-p0/2.)*cos(b);
        q2 = -exp(-p0);
     }
     else{
        p0 = 0.0;
        p1 = sin(w*dt)*w*dt;
        q1 = cos(w*dt)*2.;
        q2 = -1.0;
     }

     a2 = a3 = r1 = r2 = 0.0;
     x1 = *t;
     xo = 0.0;
     primary   =  BIG;
     primary_p = -BIG;
     primary_n =  BIG;

     for (j=0; j<np; j++) {
        xi = *(t++)-x1;
        response(xi,primary_p,primary_n)
     }

     peak=a3;
     if (peak>primary_p) primary_p=peak;
     if (peak<primary_n) primary_n=peak;
/*
     rabs(primary_p)
     rabs(primary_n)
*/

     primary=max(fabs(primary_p),fabs(primary_n));
     
     residual   =  BIG;
     residual_p = -BIG;
     residual_n =  BIG;
     if (flagPRM>=0){
        xi = avg(nri,x1,s);
        j        = 1;
        found_p  = 0;
        found_n  = 0;
        while (!(found_p&&found_n)) { 
           response(xi,residual_p,residual_n) 
        }
/*
        rabs(residual_p)
        rabs(residual_n)
*/
        residual=max(fabs(residual_p),fabs(residual_n));
     }
     if (flagPRM<0){
        maxr   = primary;
        maxr_p = primary_p;
        maxr_n = primary_n;
     }
     else if (flagPRM>0){
        maxr   = residual;
        maxr_p = residual_p;
        maxr_n = residual_n;
     }
     else {
        maxr   = max(primary  ,residual);
        maxr_p = max(primary_p,residual_p);
        maxr_n = min(primary_n,residual_n);
     }
     if (linfreq) freq = df*i+f1;
     else         freq = exp(df*i+log(f1));
     vctoraddone(v,freq,maxr);
     vctoraddone(vp,freq,maxr_p);
     vctoraddone(vn,freq,maxr_n);
  }
  push   (dovector,vp); /*h#o(vector:vp)*/
  push   (dovector,vn); /*h#o(vector:vn)*/
  Resultp(dovector,v);  /*h#o(vector:v)*/
}

/*h#f*/ void shock2()
/*h# Calculate an acceleration shock response spectrum to an acceleration input.*/
{ VectorP v,vp,vn;
  SignalP s;
  double  Q,w,a,b,df,dt,DT,f1,f2,fn,xi,xj,xk,freq,xo;
  double  primary_p,primary_n,primary;
  double  residual_p,residual_n,residual;
  double  maxr_p,maxr_n,maxr;
  double  r,p0,p1,q1,q2,a1,a2,a3,r1,r2,peak,a123;
  DoubleP t;
  double  x1,npsw,ri;
  Long    nri;
  Long     i,j,k,found_p,found_n,linfreq;
  Long     nf,np,flagRel,flagPRM,nstep;

  Long     lastfp,lastfn;
  

  if (AssertStack(12,doint,doint,doreal,doreal,doreal,doreal,doint,doint,
		  dosignal,dovector,dovector,dovector,NL,NL,NL,NL,NL)) StackError("vector","shock");

  get(&v);       pop(); /*h#i(vector:v)Receive the maxi-max spectrum*/
  get(&vn);      pop(); /*h#i(vector:vn)Receive the negative spectrum*/
  get(&vp);      pop(); /*h#i(vector:vp)Receive the positive spectrum*/
  get(&s);       pop(); /*h#i(signal:s)The input time history*/
  get(&nri);     pop(); /*h#i(int:nri)0: start with 0.0, >0: start with average of nri points*/
  get(&nf);      pop(); /*h#i(int:nf)Number of frequencies in the shock spectra*/
  get(&f2);      pop(); /*h#i(real:f2)Upper frequency*/
  get(&f1);      pop(); /*h#i(real:f1)Lower frequency. Negative: space frequencies logarithmically.*/
  get(&Q);       pop(); /*h#i(real:Q)Damping: Q = 1/2*zeta*/
  get(&npsw);    pop(); /*h#i(real:npsw)# desired pts per sine wave. Input will be interpolated if necessary.*/
  get(&flagPRM); pop(); /*h#i(int:flagPRM)-1:primary, 0:max, 1:residual response*/
  get(&flagRel); pop(); /*h#i(int:flagRel)0:absolute, 1:relative response*/

  /*
  if ((npsw<3.)&&(npsw!=0.)) npsw=20.;
  */

  linfreq = 0;
    
  DT     = s->dt;
  t      = s->data; 
  np     = s->np;
  v->np  = 0;
  vp->np = 0;
  vn->np = 0;

  if (f1==0.0) f1 = -1.0;
  if (f1<0.0) { linfreq=1; f1 = (-1.)*f1; }

  nstep = 1./(f2*DT); 
  if(nstep<1.0) nstep = 1.0;
  if(nstep<2.0){
     printf("Warning in shock2: Requesting shock spectra over the Nyquist frequency");
     printf(" = %.2f hz.\n",.5/DT);
  }
  nstep = npsw/nstep;
  dt    = DT/(nstep+1);
  if (linfreq) df = (f2-f1)/(nf-1);
  else         df = log(f2/f1)/(nf-1);
  for (i=0; i<nf; i++){
     t = s->data; 
     if (linfreq) fn = (df*i+f1);
     else         fn = exp(df*i+log(f1));
     w     = fn*pi2;
     if (Q>0.){
        a  = sqrt(4.*Q*Q-1.);
        p0 = w*dt/Q;
        b  = a*p0/2.;
        p1 = p0*exp(-p0/2.)*(((2.*Q*Q-1.)*sin(b)/a)-cos(b));
        q1 = 2.*exp(-p0/2.)*cos(b);
        q2 = -exp(-p0);
     }
     else{
        p0 = 0.0;
        p1 = sin(w*dt)*w*dt;
        q1 = cos(w*dt)*2.;
        q2 = -1.0;
     }

     a2 = a3 = r1 = r2 = 0.0;
     x1 = *t;
     xo = 0.0;
     primary   =  BIG;
     primary_p = -BIG;
     primary_n =  BIG;
     primary   =  0.0;
     primary_p =  0.0;
     primary_n =  0.0;
     if (nstep>0){
        xj = *(t++)-x1;
        for (j=1; j<np; j++) {
           xi = xj;
           xj = *(t++)-x1;
           response(xi,primary_p,primary_n)
           for(k=0; k<nstep; k++){
              xk = xi+((xj-xi)*(k+1.)/(nstep+1.));
              response(xk,primary_p,primary_n);
           }
        }
        xi = xj;
        response(xi,primary_p,primary_n);
     }
     else{
        for (j=0; j<np; j++) {
           xi = *(t++)-x1;
           response(xi,primary_p,primary_n)
        }
     }
     peak=a3;
     if (peak>primary_p) primary_p=peak;
     if (peak<primary_n) primary_n=peak;

     primary=max(fabs(primary_p),fabs(primary_n));
     
     residual   =  BIG;
     residual_p = -BIG;
     residual_n =  BIG;
     residual   =  peak;
     residual_p =  peak;
     residual_n =  peak;
     if (flagPRM>=0){
        xi = avg(nri,x1,s);
        j        = 1;
        found_p  = 0;
        found_n  = 0;
        while (!(found_p&&found_n)) { 
           response(xi,residual_p,residual_n) 
        }
        residual=max(fabs(residual_p),fabs(residual_n));
     }
     if (flagPRM<0){
        maxr   = primary;
        maxr_p = primary_p;
        maxr_n = primary_n;
     }
     else if (flagPRM>0){
        maxr   = residual;
        maxr_p = residual_p;
        maxr_n = residual_n;
     }
     else {
        maxr   = max(primary  ,residual);
        maxr_p = max(primary_p,residual_p);
        maxr_n = min(primary_n,residual_n);
     }
     if (linfreq) freq = df*i+f1;
     else         freq = exp(df*i+log(f1));
     vctoraddone(v,freq,maxr);
     vctoraddone(vp,freq,maxr_p);
     vctoraddone(vn,freq,maxr_n);
  }
  push   (dovector,vp); /*h#o(vector:vp)*/
  push   (dovector,vn); /*h#o(vector:vn)*/
  Resultp(dovector,v);  /*h#o(vector:v)*/
}

/*h#f*/ void vctor()
/*h# This command is waiting for further documentation.*/
{ VectorP v;
  Long mp;

  get(&mp);   pop(); /*h#i(int:mp)*/

  v = vctrobject(mp);
  Resultp(dovector,v); /*h#o(vector:v)*/
}

/*###*/ void vctorCompatible(a,b,n)
VectorP a,b;
Long n;
{ Long i;
  DoubleP ax,bx;

  ax = a->x;
  bx = b->x;

  i=0;
  while((fabs((*ax++)-(*bx++))<epsilon)&&(i<n)) i++;
  if (i<n){
     push(dovector,a);
     Resultp(dovector,b);
     printm("These vectors have incompatible x-values.");
     dostop(); return;
  }
}

/*h#f*/ void vctoradd()
/*h# This command is waiting for further documentation.*/
{ VectorP a,b;
  DoubleP ayp,byp;
  Long    i,anp,bnp,np;
  double  r;

  if (AssertItem(1,2,doreal,dovector,NL,NL,NL)) StackError("vector","+");

  get(&a); pop(); /*h#ia2b2(vector:a)*/

  anp = a->np;
  ayp = a->y;
  if (test(0,dovector)){
     get(&b); pop(); /*h#ia1(vector:b)*/
     bnp = b->np;
     byp = b->y;
     if (anp>bnp) np=bnp; else np=anp;
     vctorCompatible(b,a,np);
     for (i=0; i<np; i++) *ayp++ += *byp++;
     a->np = np;
     Result(dovector,a); /*h#=a1(vector:a)*/
  }
  else if (cnvreal(0,&r)){ /*h#ib1(real:r)*/
     pop();
     for (i=0; i<anp; i++)  *ayp++ += r;
     Result(dovector,a);   /*h#=b1(vector:a)*/
  }
}

/*###*/ void vctoraddone(v,x,y)
  VectorP v;
  double x,y;
{ DoubleP xp,yp;
  if ((v->np)<(v->mp)){
     xp  = (v->x) + (v->np);
     yp  = (v->y) + (v->np);
     *xp = x;
     *yp = y;
     (v->np) += 1;
  }
}

/*h#f*/ void vctoramax()
/*h# Return the y-value with the maximum absolute value.*/
{ VectorP v;
  DoubleP yp;
  double  ymax;
  Long    np,i;

  get(&v); pop(); /*h#i(vector:v)*/

  np   = v->np;
  yp   = v->y;
  ymax = -BIG;
  for (i=0; i<np; i++){
     if (fabs(*yp)>fabs(ymax)) ymax = *yp;
     yp++;
  }
  Resultpr(doreal,&ymax); /*h#o(real:ymax)*/
}

/*h#f*/ void vctoramin()
/*h# This command is waiting for further documentation.*/
{ VectorP v;
  DoubleP yp;
  double  ymin;
  Long    np,i;

  get(&v); pop(); /*h#i(vector:v)*/

  np   = v->np;
  yp   = v->y;
  ymin = BIG;
  for (i=0; i<np; i++){
     if (fabs(*yp)<fabs(ymin)) ymin = *yp;
     yp++;
  }
  Resultpr(doreal,&ymin); /*h#o(real:ymin)*/
}

#define square(x) ((x)*(x))
#define rss(x,y) sqrt(square(x)+square(y))

double ang(double x1,double y1,double x2,double y2,double x3,double y3,double *d)
{ static double r;
  double da,db,dc,r1;
  da = rss(y3-y2,x3-x2);
  db = rss(y3-y1,x3-x1);
  dc = rss(y2-y1,x2-x1);
  r  = (square(da)+square(dc)-square(db))/(2.*da*dc);
  r  = max(-1.,r);
  r  = min( 1.,r);
  r  = pi-acos(r);
  r1 = (y1*(x3-x2))+(y2*(x1-x3))+(y3*(x2-x1));
  if(r1<0) r*= -1 ;
  *d = dc;
  return(r);
}

/*h#f*/ void vctordirections()
/*h# Calculate the direction at each point. Return this in the y, and
  h# return the accumulated distance in the x. */
{ VectorP v1,v2;
  DoubleP xp,yp,xp2,yp2;
  double  x1,y1,x2,y2;
  double  dx,dy;
  double  a,alast,d;
  Long    i,n,npi;
  
  get(&v2); pop(); /*h#i(vector:v2)*/
  get(&v1); pop(); /*h#i(vector:v1)*/
  
  n = v1->np;

  push(doint,&n);
  push(dovector,v2);
  storing=1;
  vctorgetmp();

  xp  = v1->x;
  yp  = v1->y;
  xp2 = v2->x;
  yp2 = v2->y;

  x1     = xp[n-1]; y1 = yp[n-1];
  x2     = xp[0  ]; y2 = yp[0  ];
  dx     = x2-x1;
  dy     = y2-y1;
  d      = rss(dx,dy);
  a      = acos(dx/d); if(dy<0.0) a *= -1.0;
  npi    =  nint((a-alast)/(2.0*pi));
  yp2[0] = a;
  xp2[0] = d;

  alast = a;
  for(i=1; i<n; i++){
    x1=x2;    y1=y2;
    x2=xp[i]; y2=yp[i];
    dx     = x2-x1;
    dy     = y2-y1;
    d      = rss(dx,dy);
    a      = acos(dx/d); if(dy<0.0) a *= -1.0;
    npi    = nint((a-alast)/(2.0*pi));
    alast  = a-(npi*pi*2.0);
    yp2[i] = alast;
    xp2[i] = d;
  }

  v2->np = n;

  Result(dovector,v2); /*h#=(vector:v2)*/
}

/*h#f*/ void vctorangles()
/*h# Calculate the header angle at each point. Return this in the y, and
  h# return the accumulated distance in the x. */
{ VectorP v1,v2;
  DoubleP xp,yp,xp2,yp2;
  double  x1,y1,x2,y2,x3,y3;
  double  d,dist;
  Long    i,n;
  
  get(&v2); pop(); /*h#i(vector:v2)*/
  get(&v1); pop(); /*h#i(vector:v1)*/
  
  n = v1->np;

  push(doint,&n);
  push(dovector,v2);
  storing=1;
  vctorgetmp();

  xp  = v1->x;
  yp  = v1->y;
  xp2 = v2->x;
  yp2 = v2->y;

  dist = 0.0;

  x1 = xp[n-1]; y1 = yp[n-1];
  x2 = xp[0  ]; y2 = yp[0  ];
  x3 = xp[1  ]; y3 = yp[1  ];

  yp2[0] = ang(x1,y1,x2,y2,x3,y3,&d);
  dist += d; xp2[0] = d;
  for(i=1; i<(n-1); i++){
    x1=x2;      y1=y2;
    x2=x3;      y2=y3;
    x3=xp[i+1]; y3=yp[i+1];

    yp2[i] = ang(x1,y1,x2,y2,x3,y3,&d);
    dist += d; xp2[i] = d;
  }
  x1=x2;    y1=y2;
  x2=x3;    y2=y3;
  x3=xp[0]; y3=yp[0];

  yp2[i] = ang(x1,y1,x2,y2,x3,y3,&d);
  dist += d; xp2[i] = d;

  v2->np = n;

  Result(dovector,v2); /*h#=(vector:v2)*/
}

/*h#f*/ void vctoranglesinv()
/*h# Calculate the x & y coordinates given the angles and distances 
  h# calculated by angles. This will not necessarily be an exact match.
  h# the first point will be assumed at 0,0 and the first edge will fall
  h# on the x-axis. */
{ VectorP v1,v2;
  DoubleP xp,yp,xp2,yp2;
  double  x1,y1,x2,y2,x3,y3;
  double  d,dist,bearing;
  double  rx,ry;
  Long    i,n;
  
  get(&v2); pop(); /*h#i(vector:v2)*/
  get(&v1); pop(); /*h#i(vector:v1)*/
  
  n = v1->np;

  push(doint,&n);
  push(dovector,v2);
  storing=1;
  vctorgetmp();

  xp  = v1->x;
  yp  = v1->y;
  xp2 = v2->x;
  yp2 = v2->y;

  bearing = 0.0; x1 = 0.0; y1 = 0.0;
  dist    = xp[1]-xp[0];
  xp2[0]  = x1;
  yp2[0]  = y1;

  for(i=1; i<n; i++){
    dist     = xp[i];
    x1      += dist*cos(bearing);
    y1      += dist*sin(bearing);
    bearing += yp[i];
    xp2[i]   = x1;
    yp2[i]   = y1;
  }
  v2->np = n;

  Result(dovector,v2); /*h#=(vector:v1)*/
}

/*h#f*/ void vctorappend()
/*h# This command is waiting for further documentation.*/
{ VectorP v1,v2;
  SignalP s1;
  DoubleP t1xp,t1yp,t2xp,t2yp,t;
  Long i,imag,n1,n2,typ;
  double  dt,t1;

  if (AssertStack(2,dovector,dovector,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL)) StackError("vector","append");

  get(&v2); pop(); /*h#i(vector:v2)*/
  get(&v1); pop(); /*h#i(vector:v1)*/

  n1 = v1->np;
  n2 = v2->np;
  if ((n1+n2)>(v1->mp)) n2 = (v1->mp)-n1;
  v1->np     = n1+n2;
  t1xp = v1->x + n1;
  t1yp = v1->y + n1;
  t2xp = v2->x;
  t2yp = v2->y;
  for (i=0; i<n2; i++){
     *t1xp++ = *t2xp++;
     *t1yp++ = *t2yp++;
  }
 Result(dovector,v1); /*h#=(vector:v1)*/
}

/*h#f*/ void vctorarea()
/*h# This command is waiting for further documentation.*/
{ VectorP v;
  DoubleP xp,yp;
  Long i,np;
  double sum;

  get(&v); pop(); /*h#i(vector:v)*/

  np = v->np;
  xp = v->x;
  yp = v->y;
  sum  = 0.0;
  for (i=0; i<(np-1); i++) {
     sum += (*(yp+i+1)+*(yp+i))*(*(xp+i+1)-*(xp+i))/2.;
  }
  Resultpr(doreal,&sum); /*h#o(real:sum)*/
}

/*h#f*/ void vctorbands()
/*h# This command is waiting for further documentation.*/
{ SignalP s;
  VectorP v;
  DoubleP sptr;
  double  fmax;
  Long    b1,b2,i,i1,i2,k,np;
  int     done;
  double  bandlvl,df,df1,df2,eps,f1,f2,freq,psd1,psd2;
 
  if (AssertStack(4,doint,doint,dosignal,dovector,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL)) StackError("vector","bands");

  get(&v);  pop(); /*h#i(vector:v)*/
  get(&s);  pop(); /*h#i(signal:s)*/
  get(&b2); pop(); /*h#i(int:b2)*/
  get(&b1); pop(); /*h#i(int:b1)*/
 
  eps = 0.0000000001;

  v->np = 0;
  df    = s->dt;
  np    = s->np;
  sptr  = s->data;
  fmax  = df*(np-1);
  for (i=b1; i<=b2; i++){
     bandlvl = 0.0;
     f2   = fl(i);
     done = 0;
     if (f2<fmax){
        while ((f2<fh(i))&&(f2<fmax)&&(!done)){
           f1=f2;
           k = (f1+eps)/df;
           f2 = df*(k+1);
           if (f2>fh(i)){ f2=fh(i); done=1; }
           if (f2>fmax) { f2=fmax;  done=1; }
 
           k    = (f1+eps)/df;
           df1  = f1 - (df*k);
           i1   = floor(f1/df);
           psd1 = (df1/df)
                * (*(sptr+i1+1)- *(sptr+i1))+ *(sptr+i1);

           k    = (f2+eps)/df;                                  
           df2  = f2 - (df*k);
           i2   = floor(f2/df);
           psd2 = (df2/df)
                * (*(sptr+i2+1)- *(sptr+i2))+ *(sptr+i2);
 
           bandlvl = bandlvl + (.5 * (psd1+psd2)*(f2-f1));
           freq = fc(i);
        }
        bandlvl = sqrt(bandlvl);
        if (bandlvl>0.) bandlvl = spl(bandlvl);
        vctoraddone(v,freq,bandlvl);
     }
  }
  Result(dovector,v); /*h#=(vector:v)*/
}

/*h#f*/ void vctorclear()
/*h# This command is waiting for further documentation.*/
{ VectorP v;

  get(&v);  pop(); /*h#i(vector:v)*/

  v->np   = 0;

  Result(dovector,v); /*h#=(vector:v)*/
}

/*h#f*/ void vctorcleartag()
/*h# This command is waiting for further documentation.*/
{ VectorP v;
  
  get(&v); pop(); /*h#i(vector:v)*/
  
  strcpy(v->tag,"");
}

/*h#f*/ void vctorcopyx()
/*h# This command is waiting for further documentation.*/
{ VectorP v;
  SignalP x;

  Long    i,nv,nx,n;
  DoubleP vdata,xdata;

  if (AssertStack(2,dosignal,dovector,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL)) 
     StackError("vector","copyx");

  get(&v); pop(); /*h#i(vector:v)*/
  get(&x); pop(); /*h#i(signal:x)*/

  nv  = v->np;
  nx  = x->np;

  xdata = x->data;
  vdata = v->x;

  if(nx>nv){
     if(nx > v->mp) nx = v->mp;
  }
  n = nx;

  for(i=0; i<n; i++) *vdata++ = *xdata++;

  v->np = n;

  Result(dovector,v); /*h#=(vector:v)*/

}

/*h#f*/ void vctorcopyy()
/*h# This command is waiting for further documentation.*/
{ VectorP v;
  SignalP x;

  Long    i,nv,nx,n;
  DoubleP vdata,xdata;

  if (AssertStack(2,dosignal,dovector,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL)) 
     StackError("vector","copyy");

  get(&v); pop(); /*h#i(vector:v)*/
  get(&x); pop(); /*h#i(signal:x)*/

  nv  = v->np;
  nx  = x->np;

  xdata = x->data;
  vdata = v->y;

  if(nx>nv){
     if(nx > v->mp) nx = v->mp;
  }
  n = nx;

  for(i=0; i<n; i++) *vdata++ = *xdata++;

  v->np = n;

  Result(dovector,v); /*h#=(vector:v)*/

}

/*h#f*/ void vctorcpy()
/*h# This command is waiting for further documentation.*/
{ VectorP v1,v2;
  SignalP s1;
  Long i,imag,n,typ;
  DoubleP t1xp,t1yp,t2xp,t2yp,t;
  double dt,t1;

  if (AssertItem(1,2,dosignal,dovector,NL,NL,NL)) StackError("vector","copy");

  if (test(1,dovector)){
     get(&v2); pop();           /*h#ia2(vector:v2)*/
     get(&v1); pop();           /*h#ia1(vector:v1)*/
     n = v1->np;
     if (n>v2->mp) n = v2->mp;
     v2->np     = n;
     t1xp = v1->x;
     t1yp = v1->y;
     t2xp = v2->x;
     t2yp = v2->y;
     for (i=0; i<n; i++){
        *(t2xp+i) = *(t1xp+i);
        *(t2yp+i) = *(t1yp+i);
     }
  }
  else if (test(1,dosignal)){
     get(&v2); pop();           /*h#ib2(vector:v2)*/
     get(&s1); pop();           /*h#ib1(signal:s1)*/
     n   = s1->np;
     typ = (s1->type)&1;
     t    = s1->data;
     dt   = s1->dt;
     t1   = s1->t1;
     t2xp = v2->x;
     t2yp = v2->y;
     if (n>v2->mp) n=v2->mp;
     v2->np = n;
     if (typ==0) for (i=0; i<n; i++){
        *(t2xp+i) = (i*dt)+t1;
        *(t2yp+i) = *(t+i);
     }
     else {
        if (test(0,doint)) {
           get(&imag); pop();
        }
        else imag=0;
        if (imag!=0) imag=1;
        n /= 2;
        if (n>(v2->mp)/2) n=(v2->mp)/2;
        v2->np = n;
        for (i=0; i<n; i++){
           *(t2xp+i) = (i*dt)+t1;
           *(t2yp+i) = *(t+2*i+imag);
        }
     }
  }
  Result(dovector,v2); /*h#=(vector:v2)*/
}

/*h#f*/ void vctorextremes1()
/*h# Locate the extreme points in a vector.*/
{ VectorP v1,v2;
  DoubleP xp1,yp1,xp2,yp2;
  double  rx1,rx2,rx3,ry1,ry2,ry3;
  long    i,n,nv;

  if (AssertStack(2,dovector,dovector,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL)) StackError("vector","extremes1");

  get(&v2); pop(); /*h#i(vector:v2)*/
  get(&v1); pop(); /*h#i(vector:v1)*/

  xp1 = v1->x;
  yp1 = v1->y;
  xp2 = v2->x;
  yp2 = v2->y;
  nv  = v2->np;
  n   = 0;

  for(i=1; i<(nv-1); i++){
     rx1 = xp2[i-1]; ry1 = yp2[i-1];
     rx2 = xp2[i  ]; ry2 = yp2[i  ];
     rx3 = xp2[i+1]; ry3 = yp2[i+1];
     if((ry2>ry1)&&(ry2>ry3)){
        *xp1++ = rx2;
        *yp1++ = ry2;
        n++;
     }
     else if((ry2<ry1)&&(ry2<ry3)){
        *xp1++ = rx2;
        *yp1++ = ry2;
        n++;
     }
  }
  v1->np = n;

  Result(dovector,&v1);  /*h#o(vector:v1)*/
}

/*h#f*/ void vctorextremes2()
/*h# Locate the extreme points in a vector.*/
{ VectorP v1,v2;
  DoubleP xp1,yp1,xp2,yp2;
  double  rx1,rx2,rx3,ry1,ry2,ry3,ry123,peak;
  long    i,n,nv;

  if (AssertStack(2,dovector,dovector,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL)) StackError("vector","extremes2");

  get(&v2); pop(); /*h#i(vector:v2)*/
  get(&v1); pop(); /*h#i(vector:v1)*/

  xp1 = v1->x;
  yp1 = v1->y;
  xp2 = v2->x;
  yp2 = v2->y;
  nv  = v2->np;
  n   = 0;

  for(i=1; i<(nv-1); i++){
     rx1 = xp2[i-1]; ry1 = yp2[i-1];
     rx2 = xp2[i  ]; ry2 = yp2[i  ];
     rx3 = xp2[i+1]; ry3 = yp2[i+1];
     if((ry2>ry1)&&(ry2>ry3)){
        ry123 = ry1 - (2.0*ry2) + ry3;
        peak  = (ry2-(sq(ry1-ry3)/(8.0*ry123)));
        *xp1++ = rx2;
        *yp1++ = peak;
        n++;
     }
     else if((ry2<ry1)&&(ry2<ry3)){
        ry123 = ry1 - (2.0*ry2) + ry3;
        peak  = (ry2-(sq(ry1-ry3)/(8.0*ry123)));
        *xp1++ = rx2;
        *yp1++ = peak;
        n++;
     }
  }
  v1->np = n;

  Result(dovector,&v1);  /*h#o(vector:v1)*/
}

/*h#f*/ void vctorfitxy()
/*h# This command is waiting for further documentation.*/
{ VectorP v;
  double  siga,sigb,sigx,sigy,a,b,chi2,q;

  if (AssertStack(3,doreal,doreal,dovector,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL)) StackError("vector","fitxy");

  get(&v);    pop(); /*h#i(vector:v)*/
  get(&sigy); pop(); /*h#i(real:sigy)*/
  get(&sigx); pop(); /*h#i(real:sigx)*/

  fitexy(v->x-1,v->y-1,v->np,sigx,sigy,&a,&b,&siga,&sigb,&chi2,&q);

  push   (doreal,&a   );  /*h#o(real:a)*/
  push   (doreal,&b   );  /*h#o(real:b)*/
  push   (doreal,&siga);  /*h#o(real:siga)*/
  push   (doreal,&sigb);  /*h#o(real:sigb)*/
  push   (doreal,&chi2);  /*h#o(real:chi2)*/
  Resultpr(doreal,&q   ); /*h#o(real:q)*/
}

