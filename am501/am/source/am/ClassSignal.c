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
#include "must.h"
#include "global.h"
#include "ClassInt.h"
#include "ClassList.h"
#include "ClassOMatrix.h"
#include "ClassMatrix.h"
#include "ClassSignalP.h"
#include "ClassVector.h"
#include "ClassString.h"
#include "ClassRootP.h"
#include "ClassRoot.h"
#include "abheader.h"
#include "wavelet.h"
#include "amtypes.h"

extern void    omtrxeread();
extern void    omtrxereadi();
extern void    omtrxewrited();
extern void    omtrxewritef();

DictP    dictsignal;
MessageP dosignal;

void           (*window)();
char             windowname[KSTR];
double           windowfactor;
FILE            *filp,*fedit;
char             card[KSTR],fname[KSTR];
int              signalid=0;

void ClassSignalInit()
{ 
  dosignal    = (MessageP)malloc(sizeof(*dosignal));

  dosignal->get    = getsignal;
  dosignal->put    = putsignal;
  dosignal->prn    = prnsignal;
  dosignal->id     = idsignal;
  dosignal->exc    = excsignal;
  dosignal->ctx    = ctxsignal;
  dosignal->cmp    = cmpsignal;

  dictsignal = dcobj1(NULL,NULL,NULL);

  dcinstall("*"              ,doexec,sgnlmul          ,dictsignal);
  dcinstall("+"              ,doexec,sgnladd          ,dictsignal);
  dcinstall("-"              ,doexec,sgnlsub          ,dictsignal);
  dcinstall("/"              ,doexec,sgnldiv          ,dictsignal);
  dcinstall("accumulate"     ,doexec,sgnlaccumulate   ,dictsignal);
  dcinstall("addtrend"       ,doexec,omtrxaddtrend    ,dictsignal);
  dcinstall("afft"           ,doexec,sgnlafft         ,dictsignal); /*HELP*/
  dcinstall("amax"           ,doexec,sgnlamax         ,dictsignal);
  dcinstall("amin"           ,doexec,sgnlamin         ,dictsignal);
  dcinstall("append"         ,doexec,sgnlappend       ,dictsignal);
  dcinstall("applyfilter"    ,doexec,sgnlapplyfilter  ,dictsignal);
  dcinstall("applywindow"    ,doexec,ApplyWindow      ,dictsignal);
  dcinstall("apsd"           ,doexec,sgnlapsd         ,dictsignal);
  dcinstall("aread"          ,doexec,afread           ,dictsignal); /*HELP*/
  dcinstall("arma"           ,doexec,sgnlarma         ,dictsignal);
  dcinstall("ar_edit"        ,doexec,sgnlaredit       ,dictsignal);
  dcinstall("ar_edit_model"  ,doexec,sgnlareditmodel  ,dictsignal);
  dcinstall("ar_forecast"    ,doexec,sgnlarforecast   ,dictsignal);
  dcinstall("arma_forecast"  ,doexec,sgnlarmaforecast ,dictsignal);
  dcinstall("atrigger"       ,doexec,sgnlatrigger     ,dictsignal);
  dcinstall("awrite"         ,doexec,afwrite          ,dictsignal); /*==HELP*/
  dcinstall("bicoherence"    ,doexec,sgnlbicoherence  ,dictsignal);
  dcinstall("binaryread"     ,doexec,binaryread       ,dictsignal); /*==HELP*/
  dcinstall("binarywrite"    ,doexec,binarywrite      ,dictsignal); /*==HELP*/
  dcinstall("binarylistread" ,doexec,binarylistread   ,dictoary  ); /*==HELP*/
  dcinstall("bootstrap"      ,doexec,bootstrap        ,dictsignal);
  dcinstall("buildcdf"       ,doexec,sgnlbuildcdf     ,dictsignal);
  dcinstall("butterworthlp"  ,doexec,sgnlbutterworthlp,dictsignal);
  dcinstall("narrowbands"    ,doexec,sgnlbands        ,dictsignal);
  dcinstall("bowtie"         ,doexec,sgnlbowtie       ,dictsignal);
  dcinstall("ccor"           ,doexec,sgnlccor         ,dictsignal);
  dcinstall("ccov"           ,doexec,sgnlccov         ,dictsignal);
  dcinstall("clear"          ,doexec,sgnlclear        ,dictsignal);
  dcinstall("cleartag"       ,doexec,cleartag         ,dictsignal);
  dcinstall("conjg"          ,doexec,sgnlconjg        ,dictsignal);
  dcinstall("continuousphase",doexec,sgnlContPhase    ,dictsignal);
  dcinstall("convolve"       ,doexec,sgnlconvolve     ,dictsignal);
  dcinstall("convolvecirc"   ,doexec,sgnlconvolvecirc ,dictsignal); /*HELP*/
  dcinstall("copy"           ,doexec,sgnlcpy          ,dictsignal);
  dcinstall("copyc"          ,doexec,omtrxScopyc      ,dictsignal); /*HELP*/
  dcinstall("copyr"          ,doexec,omtrxScopyr      ,dictsignal); /*HELP*/
  dcinstall("copyx"          ,doexec,sgnlcopyx        ,dictsignal);
  dcinstall("copyy"          ,doexec,sgnlcopyy        ,dictsignal);
  dcinstall("correlate"      ,doexec,sgnlcorrelate    ,dictsignal); /*HELP*/
  dcinstall("correlatecirc"  ,doexec,sgnlcorrelatecirc,dictsignal); /*HELP*/
  dcinstall("cor"            ,doexec,sgnlcor          ,dictsignal);
  dcinstall("cosine_taper"   ,doexec,sgnlcostaper     ,dictsignal);
  dcinstall("cov"            ,doexec,sgnlcov          ,dictsignal);
  dcinstall("decimate"       ,doexec,sgnldecimate     ,dictsignal);
  dcinstall("derive"         ,doexec,sgnlderiv        ,dictsignal);
  dcinstall("destroy"        ,doexec,sgnldestroy      ,dictsignal);
  dcinstall("dft"            ,doexec,slowdft          ,dictsignal);
  dcinstall("difference"     ,doexec,sgnldifference   ,dictsignal);
  dcinstall("dot"            ,doexec,sgnldot          ,dictsignal);
  dcinstall("dt"             ,doexec,getdt            ,dictsignal);
  dcinstall("dwt"            ,doexec,sgnldwt          ,dictsignal);
  dcinstall("editblock"      ,doexec,editchop         ,dictsignal);
  dcinstall("edit"           ,doexec,editdice         ,dictsignal);
  dcinstall("eread"          ,doexec,omtrxeread       ,dictsignal);
  dcinstall("ereadi"         ,doexec,omtrxereadi      ,dictsignal);
  dcinstall("ewrited"        ,doexec,omtrxewrited     ,dictsignal);
  dcinstall("ewritef"        ,doexec,omtrxewritef     ,dictsignal);
  dcinstall("fetch"          ,doexec,sgnlfetch        ,dictsignal); /*HELP*/
  dcinstall("fft"            ,doexec,sgnlfft          ,dictsignal);
  dcinstall("fft2"           ,doexec,sgnlfft2         ,dictsignal); /*HELP*/
  dcinstall("filter"         ,doexec,sgnlfilter       ,dictsignal);
  dcinstall("functionwin"    ,doexec,sfunctionwin     ,dictsignal);
  dcinstall("functionx"      ,doexec,sfunctionx       ,dictsignal);
  dcinstall("functionxy"     ,doexec,sfunctionxy      ,dictsignal);
  dcinstall("functiony"      ,doexec,sfunctiony       ,dictsignal);
  dcinstall("fuzz"           ,doexec,sgnlfuzz         ,dictsignal);
  dcinstall("getcals"        ,doexec,getcals          ,dictsignal);
  dcinstall("geth"           ,doexec,getheader        ,dictsignal);
  dcinstall("idft"           ,doexec,slowidft         ,dictsignal);
  dcinstall("idwt"           ,doexec,sgnlidwt         ,dictsignal);
  dcinstall("ifft"           ,doexec,sgnlifft         ,dictsignal);
  dcinstall("ifft2"          ,doexec,sgnlifft2        ,dictsignal); /*HELP*/
  dcinstall("imax"           ,doexec,sgnlimax         ,dictsignal);
  dcinstall("imin"           ,doexec,sgnlimin         ,dictsignal);
  dcinstall("index"          ,doexec,sgnlindex        ,dictsignal);
  dcinstall("init"           ,doexec,sgnlinit_n       ,dictsignal);
  dcinstall("initn"          ,doexec,sgnlinit_n       ,dictsignal);
  dcinstall("initt"          ,doexec,sgnlinit_time    ,dictsignal);
  dcinstall("insert"         ,doexec,sgnlinsert       ,dictsignal);
  dcinstall("integrate"      ,doexec,sgnlintg         ,dictsignal);
  dcinstall("interp"         ,doexec,sgnlinterp       ,dictsignal);
  dcinstall("interpxy"       ,doexec,sgnlinterpxy     ,dictsignal);
  dcinstall("interpXY"       ,doexec,sgnlinterpXY     ,dictsignal);
  dcinstall("interpxY"       ,doexec,sgnlinterpxY     ,dictsignal);
  dcinstall("interpXy"       ,doexec,sgnlinterpXy     ,dictsignal);
  dcinstall("inv"            ,doexec,sgnlinv          ,dictsignal);
  dcinstall("irf"            ,doexec,sgnlirf          ,dictsignal); /*==HELP*/
  dcinstall("line"           ,doexec,doline           ,dictsignal);
  dcinstall("linear_taper"   ,doexec,sgnllintaper     ,dictsignal);
  dcinstall("lookup"         ,doexec,sgnllookup       ,dictsignal);
  dcinstall("mavg"           ,doexec,sgnlmavg         ,dictsignal);
  dcinstall("max"            ,doexec,sgnlmax          ,dictsignal);
  dcinstall("mean"           ,doexec,sgnlmean         ,dictsignal);
  dcinstall("min"            ,doexec,sgnlmin          ,dictsignal);
  dcinstall("moments"        ,doexec,moment           ,dictsignal);
  dcinstall("mp"             ,doexec,getmp            ,dictsignal);
  dcinstall("mpad"           ,doexec,sgnlmpad         ,dictsignal);
  dcinstall("mustwrite"      ,doexec,mustwrite        ,dictsignal); /*HELP*/
  dcinstall("mustwritecal8u" ,doexec,mustwritecal8u   ,dictsignal);
  /*dcinstall("mustwritecal8s" ,doexec,mustwritecal8s   ,dictsignal);*/
  dcinstall("mustwritecal16u",doexec,mustwritecal16u  ,dictsignal);
  dcinstall("mustwritecal16s",doexec,mustwritecal16s  ,dictsignal);
  dcinstall("mustwritecal24u",doexec,mustwritecal24u  ,dictsignal);
  dcinstall("mustwritecal24s",doexec,mustwritecal24s  ,dictsignal);
  dcinstall("mustwritecal32u",doexec,mustwritecal32u  ,dictsignal);
  dcinstall("mustwritecal32s",doexec,mustwritecal32s  ,dictsignal);

  dcinstall("mustwrited"     ,doexec,mustwrited       ,dictsignal);
  dcinstall("mustwritef"     ,doexec,mustwritef       ,dictsignal);
  dcinstall("nan?"           ,doexec,sgnlifnan        ,dictsignal);
  dcinstall("nancount"       ,doexec,sgnlnancount     ,dictsignal);
  dcinstall("newedits"       ,doexec,newedits         ,dictsignal); /*HELP*/
  dcinstall("np"             ,doexec,getnp            ,dictsignal);
  dcinstall("ntagfields"     ,doexec,ntagfields       ,dictsignal);
  dcinstall("offset"         ,doexec,sgnloffset       ,dictsignal); /*HELP*/
  dcinstall("osc"            ,doexec,osc              ,dictsignal); /*HELP*/
  dcinstall("oscd"           ,doexec,oscd             ,dictsignal);
  dcinstall("oscf"           ,doexec,oscf             ,dictsignal);
  dcinstall("pad"            ,doexec,sgnlpad          ,dictsignal);
  dcinstall("phasederive"    ,doexec,sgnlphderiv      ,dictsignal); /*HELP*/
  dcinstall("polar"          ,doexec,sgnlpolar        ,dictsignal);
  dcinstall("probdist"       ,doexec,probdist         ,dictsignal);
  dcinstall("psdband"        ,doexec,sgnlpsdband      ,dictsignal);
  dcinstall("psdrms"         ,doexec,sgnlpsdrms       ,dictsignal);
  dcinstall("put"            ,doexec,sgnlput          ,dictsignal);
  dcinstall("puth"           ,doexec,putheader        ,dictsignal);
  dcinstall("putvalue"       ,doexec,sgnlputvalue     ,dictsignal);
  dcinstall("quant"          ,doexec,quant            ,dictsignal);
  dcinstall("quantile"       ,doexec,sgnlquantile     ,dictsignal);
  dcinstall("rangemax"       ,doexec,rangemax         ,dictsignal);
  dcinstall("rangemin"       ,doexec,rangemin         ,dictsignal);
  dcinstall("real"           ,doexec,sgnlreal         ,dictsignal);
  dcinstall("rect"           ,doexec,sgnlrect         ,dictsignal);
  dcinstall("remove"         ,doexec,sgnlremove       ,dictsignal);
  dcinstall("removetrend"    ,doexec,omtrxremovetrend ,dictsignal);
  dcinstall("reset"          ,doexec,sgnlreset        ,dictsignal);
  dcinstall("resolve"        ,doexec,sgnlresolve      ,dictsignal);
  dcinstall("reverse"        ,doexec,sgnlreverse      ,dictsignal);
  dcinstall("rms"            ,doexec,sgnlrms          ,dictsignal);
  dcinstall("rosc"           ,doexec,rosc             ,dictsignal);
  dcinstall("rotate"         ,doexec,sgnlrotate       ,dictsignal);
  dcinstall("sdev"           ,doexec,sgnlsdev         ,dictsignal);
  dcinstall("sdraw"          ,doexec,pltsdraw         ,dictsignal); /*HELP*/
  dcinstall("select"         ,doexec,sgnlselect       ,dictsignal);
  dcinstall("selectpdf"      ,doexec,sgnlselectpdf    ,dictsignal);
  dcinstall("setdwt"         ,doexec,setdwt           ,dictint   ); /*HELP*/
  dcinstall("show"           ,doexec,sgnlshow         ,dictsignal);
  dcinstall("shuffle"        ,doexec,sgnlshuffle      ,dictsignal);
  dcinstall("sin"            ,doexec,sgnlsin          ,dictsignal);
  dcinstall("sort"           ,doexec,sort             ,dictsignal);
  dcinstall("splice"         ,doexec,splice           ,dictsignal);
  dcinstall("strigger"       ,doexec,sgnlstrigger     ,dictsignal);
  dcinstall("subset"         ,doexec,sgnlsubset       ,dictsignal);
  dcinstall("sum"            ,doexec,sgnlsum          ,dictsignal);
  dcinstall("swrite"         ,doexec,swrite           ,dictsignal); /*HELP*/
  dcinstall("swapdata"       ,doexec,swapdata         ,dictsignal);
  dcinstall("tavg"           ,doexec,sgnltavg         ,dictsignal);
  dcinstall("tekwrite"       ,doexec,sgnltwrite       ,dictsignal); /*HELP*/
  dcinstall("t1"             ,doexec,gett1            ,dictsignal);
  dcinstall("t1skew"         ,doexec,t1skew           ,dictsignal); /*HELP*/
  dcinstall("tag"            ,doexec,gettag           ,dictsignal); /*HELP*/
  dcinstall("tagfield"       ,doexec,gettagfield      ,dictsignal); /*HELP*/
  dcinstall("tmax"           ,doexec,sgnltmax         ,dictsignal);
  dcinstall("tmin"           ,doexec,sgnltmin         ,dictsignal);
  dcinstall("truncate"       ,doexec,sgnltruncate     ,dictsignal);
  dcinstall("type"           ,doexec,gettype          ,dictsignal);
  dcinstall("xcorr"          ,doexec,sgnlxcorr        ,dictsignal); /*HELP*/
  dcinstall("xfer"           ,doexec,sgnlxfer         ,dictsignal);
  dcinstall("xfer2"          ,doexec,sgnlxfer2        ,dictsignal);
  dcinstall("xmax"           ,doexec,sgnlxmax         ,dictsignal);
  dcinstall("xmin"           ,doexec,sgnlxmin         ,dictsignal);
  dcinstall("xpsd"           ,doexec,sgnlxpsd         ,dictsignal); /*HELP*/
  dcinstall("zero"           ,doexec,sgnlzero         ,dictsignal);
  dcinstall("zeroes"         ,doexec,sgnlzeroes       ,dictsignal);
  dcinstall("zerocross"      ,doexec,zerocross        ,dictsignal);
  dcinstall("zeropad"        ,doexec,zeropad          ,dictsignal);

}

/********** Class Methods **********/

void getsignal(s)
SignalP *s;
{ *s = (SignalP)(spd(sp)); }

void putsignal()
{ }

CharP prnsignal()
{ static char st[40];
  SignalP s;
  s = (SignalP)(spd(sp));
  sprintf(st,"<S%u:%ld/%ld>",s->id,s->np,s->mp);
  return(st);
}

CharP idsignal()
{ return("signal"); }

void excsignal(c,d)
MessageP c;
SignalP *d;
{ OMatrixP m;
  MatrixP  mat;
  SignalP  s;
  Long     n;

  push(c,d);
  if (storing){
     if (test(1,dosignal)){
        sgnlcpyarrow();
     }
     else if(test(1,doreal)){
        sgnlputvalue();
     }
     else if(test(1,dovector)){
        sgnlcopyy();
     }
     else if(test(1,doomatrix)){
        get(&s); pop();
        get(&m); pop();

        n  = (m->nr)*(m->nc);

	/*
        n = m->nr;
        if(n<=1) n = m->nc;
        */
        if(n>s->mp) n = s->mp;
        s->np = n;
        s->t1 = 0.0;
        s->dt = 1.0;
        memcpy(s->data,m->data,n*sizeof(double));

        Result(dosignal,s);
      }
     else if(test(1,domatrix)){
        get(&s); pop();
        get(&mat); pop();

        n  = (mat->nr)*(mat->nc);

        if(n>s->mp) n = s->mp;
        s->np = n;
        s->t1 = 0.0;
        s->dt = 1.0;
        memcpy(s->data,mat->data,n*sizeof(double));

        Result(dosignal,s);
      }
     if(rstoring) Resultp(c,d); else Result(c,d);
  }
  storing  = 0;
  rstoring = 0;
}

DictP ctxsignal()
{ return(dictsignal); }

Long  cmpsignal()
{ } 

/********** Local Functions **********/

/*###*/ Long geti1i2(i1,np,st,dt,mp)
     LongP   i1,np;
     DoubleP st;
     Long    mp;
     double  dt;
{ double t1,t2;
  Long   j1,j2,n;
  Long   i2,npsave;
  Long   ifint1,ifint2;
  
  if (AssertItem(0,2,doreal,doint,NL,NL,NL)||AssertItem(1,2,doreal,doint,NL,NL,NL)) StackErrori("signal","range");

  npsave = *np;

  ifint2 = test(0,doint);
  if(ifint2) get(&n); else get(&t2); pop();

  ifint1 = test(0,doint);
  if(ifint1) get(&j1); else get(&t1); pop();

  if(npsave==1){
     if(!ifint1){ if(t1<= *st) j1=0; else j1=  1; }
     if(!ifint2){if(t2>= *st) j2=0; else j2= -1;} else j2 = j1+n-1;
     if(j1 <= j2) *np = 1; else *np = 0;
     *i1=0;
  }
  else{
     if(!ifint1) j1 = .999 + (t1-*st)/dt;
     if(!ifint2){j2 =        (t2-*st)/dt;} else j2 = j1+n-1;
     if(j1<0) j1=0;
     *i1 = j1;
     *np = j2-j1+1;
     if(j1>j2) *np=0; 
     if(*np > npsave) *np=npsave;
  }

  if(*i1>0) *st += *i1 * dt;
  return(1);
}

/*
/ *###* / Long geti1i2x(i1,np,st,dt,mp)
     LongP   i1,np;
     DoubleP st;
     Long    mp;
     double  dt;
{ double t1,t2;
  Long i2,npsave;
  
  if (AssertItem(0,2,doreal,doint,NL,NL,NL)||AssertItem(1,2,doreal,doint)) StackErrorx("signal","range");
  
  npsave = *np;
  *np    = 0;
  i2     = 0;
  if (dt==0.0) dt = 1.0;
  if (test(0,doint)) {
    get(np);
    pop();
  }
  else { 
    if (cnvreal(0,&t2)){
      i2 = (t2-*st)/dt;
      pop();
    }
    else return(0);
  }

  if (test(0,doint)) {
    get(i1);
    pop();
  }
  else {
    if (cnvreal(0,&t1)){
      *i1 = 0.999 + ((t1-(*st))/dt);
      pop();
    }
    else return(0);
  }

  if (*i1<0)            *i1 = 0;
  if (*i1>=npsave)      *i1 = npsave;
  if (i2<0)             {i2 = (*i1)+(*np)-1; (*np)=0; }
  if (i2<*i1)            i2 = *i1-1;
  if (i2>=npsave)        i2 = npsave-1;
  if (*np==0)           *np = i2-(*i1)+1;
  if (*np<0)            *np = 0;
  if (*np>mp)           *np = mp;
  t1 = ((*i1)*dt)+(*st);
  *st = t1;
  return(1);
}
*/

/*###*/ double magz(re,im)
     double re,im;
{ return(sqrt(re*re+im*im)); }

/*###*/ SignalP sgobject(mp)
     Long mp;
{ SignalP s;
  DoubleP d;
  double r;
  if(
     ((  s=(SignalP)(malloc(       sizeof(*s))))!=NULL)
     &&((d=(DoubleP)(malloc((mp+3)*sizeof(*d))))!=NULL)
     ){
    d += 2;
    s->type   = 0;
    s->subset = 0;
    s->dt     = s->dt_r     = 0.0;
    s->t1     = s->t1_r     = 0.0;
    s->np     = s->np_r     = 0;
    s->mp     = s->mp_r     = mp;
    s->data   = s->data_r   = d; 
    s->offset = s->offset_r = 0;
    s->quant  = 0.0;
    s->t1skew = 0.0;
    s->nbytes = 0;
    s->ncal   = 0;
    strcpy(s->tag,"");
    s->id = (++signalid);
    return(s);
  }
  else {
    printa("Unable to allocate memory for this signal.\n");
    dostop(); return(NULL);
  }
}

/*###*/ double thetaz(double re,double im)
{ double t;
  if (re==0.0) re = SMALL;
  t = atan(fabs(im)/fabs(re));
  if(im>0.0){
    if (re<0.0) t = pi-t;
  }
  else{ if (re>0.0) t = -t;
  else{
    t = t-pi;
  }
      }
  return(t);
}

/********** Installed Functions **********/

/*h#f*/ void sgnlapplyfilter()
/*h# Take a sequence x(k) of input points and produce a sequence y(n) of
  h# output points by the formula:
  h#
  h#    y(n) = sum_{k=0}^M (c(k) x(n-k) + sum_{j=1}^N d{j} y(n-j)
  h#
  h# The coefficients c(k) and d(j) are provided by the user.*/
{ SignalP sx,sy,sc,sd;
  Long     nx,ny,nc,nd,i,j,k;
  DoubleP px,py,pc,pd;
  double  sum,dt;

  if (AssertStack(4,dosignal,dosignal,dosignal,dosignal,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL)){
     StackError("signal","applyfilter");
  }

  get(&sy); pop(); /*h#i(signal:sy)Capture the output response*/
  get(&sx); pop(); /*h#i(signal:sx)Input time series*/
  get(&sd); pop(); /*h#i(signal:sd)The d coefficients to apply to the output.*/
  get(&sc); pop(); /*h#i(signal:sc)The c coefficients to apply to the input.*/

  nx = sx->np;
  ny = sy->np;
  nd = sd->np;
  nc = sc->np;

  px = sx->data;
  py = sy->data;
  pc = sc->data;
  pd = sd->data;
  dt = sx->dt;

  for(i=0; i<nd; i++) py[i]=0.0;

  for(i=nc; i<nx; i++){
     sum   = 0.;
     for(k=0; k<nc; k++){
        sum += pc[k]*px[i-k];
     }
     for(k=1; k<nd; k++){
        sum -= pd[k]*py[i-k];
     }
     py[i]=sum;
  }
  for(i=(nc-1); i<nx; i++){
     py[i-(nc-1)]=py[i];
  }
  sy->np = sx->np - (nc-1);
  sy->t1 = sx->t1 + (nc-1)*sx->dt;
  sy->dt = sx->dt;
  Result(dosignal,sy); /*h#=(signal:sy)*/
}

/*h#f*/ void ApplyWindow()
/*h# Apply the current data windowing function to a signal.*/
{ window(); } /*h#i(signal:x)Signal to be modified*/

/*###*/ void DoApplyWindow(data,n,nc,coef)
     DoubleP data,coef;
     Long   n;
     int    nc;
{ double dt,t,sum;
  int    i,j;
  dt = pi2/n;
  
  t  = pi;
  for (i=0; i<n; i++){
    sum = *coef;
    for(j=1; j<nc; j++){
      sum += 2.0*(*(coef+j))*cos(j*t);
    }
    *data++ *= sum;
    t       += dt;
  }
}

/*h#f*/ void HammingWindow()
/*h# This command is waiting for further documentation.*/
{ window=hamming;
  strcpy(windowname,"Hamming");
  windowfactor=sqrt(.5)/sqrt(0.683828277504);
}

/*h#f*/ void HanningWindow()
/*h# This command is waiting for further documentation.*/
{ window=hanning; 
  strcpy(windowname,"Hanning");
  windowfactor = sqrt(.5)/sqrt(.75);
}

/*###*/ void P300()
{ SignalP s;
  DoubleP data;
  Long n;
  static double coef[3] = { 1.0,
			      0.585956,
			      0.0922245,
			    };
  
  get(&s); pop();
  
  n    = s->np;
  data = s->data;
  
  DoApplyWindow(data,n,3,coef);
}

/*h#f*/ void P300Window()
/*h# This command is waiting for further documentation.*/
{ window=P300; 
  strcpy(windowname,"P300");
  windowfactor = sqrt(.5)/sqrt(0.851849792336283);
}

/*###*/ void P301()
{ SignalP s;
  DoubleP data;
  Long n;
  static double coef[3] = { 0.999028,
			      0.925752,
			      0.351960,
			    };
  
  get(&s); pop();
  
  n    = s->np;
  data = s->data;
  
  DoApplyWindow(data,n,3,coef);
}

/*h#f*/ void P301Window()
/*h# This command is waiting for further documentation.*/
{ window=P301; 
  strcpy(windowname,"P301");
  windowfactor = sqrt(.5)/sqrt(1.479921079496058);
}

/*###*/ void P310()
{ SignalP s;
  DoubleP data;
  Long n;
  static double coef[3] = { 1.0,
			      0.611290,
			      0.111290,
			    };
  
  get(&s); pop();
  
  n    = s->np;
  data = s->data;
  
  DoApplyWindow(data,n,3,coef);
}

/*h#f*/ void P310Window()
/*h# This command is waiting for further documentation.*/
{ window=P310; 
  strcpy(windowname,"P310");
  windowfactor = sqrt(.5)/sqrt(0.886060928200034);
}

/*###*/ void P320()
{ SignalP s;
  DoubleP data;
  Long n;
  static double coef[11] = {     1.0,
				   6.00524e-01,
				   1.02252e-01,
				   0.0,
				   -2.56803e-06,
				   2.47449e-04,
				   -3.14466e-04,
				   3.29447e-04,
				   -3.22230e-04,
				   2.92653e-04,
				   -2.19609e-04
				   };
  
  get(&s); pop();
  
  n    = s->np;
  data = s->data;
  
  DoApplyWindow(data,n,11,coef);
}

/*h#f*/ void P320Window()
/*h# This command is waiting for further documentation.*/
{ window=P320; 
  strcpy(windowname,"P320");
  windowfactor = sqrt(.5)/sqrt(0.871085052447891);
}

/*h#f*/ void RectangularWindow()
/*h# This command is waiting for further documentation.*/
{ window=rectangular; 
  windowfactor = 1.0;
  strcpy(windowname,"Rectangular");
}


/*###*/ void singleRead(ah,s,fname)
Aheader *ah;
SignalP   s;
CharP    fname;
{ Long   np,i1,npold,datai;
  double t1,dt,cal[6];
  int    i,j,nb,ncal,failure,readcheck;
  double *t,tr,rr;
  char   st[KSTR];
  Long   mask,bshift;
  Long   smask;


  np     = npold = ah->np;
  t1     = ah->t1;
  dt     = ah->dt;
  ncal   = ah->ncal;
  nb     = ah->nb;
  mask   = ah->mask;
  bshift = ah->bshift;
  cal[0] = pow(2.0,ah->cal[1]-23); ncal=1;

  if(mask==0) mask = 0xffffffff;

  s->quant  = fabs(cal[1]);
  s->t1skew = ah->t1skew;
  s->type   = ah->type;
  s->dt     = dt;
  s->np     =  0;
  s->t1     = t1;
  t         = s->data; 

  if(test(0,doreal)){
     get(&tr); pop();
     s->t1 = t1-tr;
     t1    = s->t1;
  }

  over(); over();
  if(geti1i2(&i1,&np,&(s->t1),dt,s->mp)){
     if(i1>=npold){
        sprintf(st,"Can not locate starting point in file %s\n",fname);
        printa(st);
        dostop();
        return;
     }
     if(i1+np > npold) np = npold - i1;
     s->offset = s->offset_r = i1;
     failure = fseek(filp,i1*nb,1);
     readcheck = 0;
     i=0;
     if(!failure){
        while((i<np)&&(!readcheck)){
           fread(&datai,nb,1,filp);
           readcheck = feof(filp);
           datai >>= 8;
           datai  &= mask;
           datai <<= bshift; 
           smask   = datai & 0x00800000;
           if(smask!=0) datai |= 0xff000000;
           if(!readcheck){
              rr = cal[0]*datai;
              *t++ = rr;
              i++;
           }
        }
     }   
     else{
        sprintf(st,"Can not locate starting point in file %s\n",fname);
        printa(st);
        dostop();
        return;
     }
     s->np = i; 
  }
}  

/*###*/ void doubleRead(ah,s,fname)
Aheader *ah;
SignalP   s;
CharP    fname;
{ Long   np,i1,npold,datau,datal;
  double t1,dt,cal[6];
  int    i,j,nb,ncal,failure,readcheck;
  double *t,tr,ru,rl;
  char   st[KSTR];
  Long   mask,bshift;
  Long   smask;

  np      = npold = ah->np;
  t1      = ah->t1;
  dt      = ah->dt;
  ncal    = ah->ncal;
  nb      = ah->nb;
  mask    = ah->mask;
  bshift  = ah->bshift;
  for(i=0; i<ncal; i++) cal[i] = pow(2.0,ah->cal[i]-23.0);

  if(mask==0) mask = 0x7fffffff;

  s->quant  = fabs(cal[1]);
  s->type   = ah->type;
  s->t1skew = ah->t1skew;
  s->dt     = dt;
  s->np     =  0;
  s->t1     = t1;
  t         = s->data; 

  if(test(0,doreal)){
     get(&tr); pop();
     s->t1 = t1-tr;
     t1    = s->t1;
  }

  over(); over();
  if(geti1i2(&i1,&np,&(s->t1),dt,s->mp)){
     if(i1>=npold){
        sprintf(st,"Can not locate starting point in file %s\n",fname);
        printa(st);
        dostop();
        return;
     }
     if(i1+np > npold) np = npold - i1;
     s->offset = s->offset_r = i1;
     failure = fseek(filp,i1*nb,1);
     readcheck = 0;
     i=0;
     if(!failure){
        while((i<np)&&(!readcheck)){
           fread(&datau,3,1,filp);
           fread(&datal,3,1,filp);
           readcheck = feof(filp);
           datau >>= 8;
           datal >>= 8;
           datal  &= mask;
           ru = datau * cal[0];
           rl = datal * cal[1]; 
          *t++ = ru+rl;
           i++;
        }
     }   
     else{
        sprintf(st,"Can not locate starting point in file %s\n",fname);
        printa(st);
        dostop();
        return;
     }
     s->np = i; 
  }
}  

/*###*/ void cwread(ah,s,fname)
Aheader *ah;
SignalP   s;
CharP    fname;
{

        if(ah->nb == 6) doubleRead(ah,s,fname);
   else if(ah->nb == 3) singleRead(ah,s,fname);
   else {
      if(Readcheck){
        printm("Unsuccessful read.\n");
        dostop();
      }
      return;
   }

   fclose(filp); filp=NULL;
   drop();
   drop();

   Result(dosignal,s);
   if(s->np == 0){
      if(Readcheck){
        printm("Unsuccessful read = the resulting signal is empty.\n");
        dostop();
      }
      return;
   }
}

/*h#f*/ void abread()
/*h# This command is waiting for further documentation.*/
{ SignalP s;
  VectorP rejects;
  DoubleP t,rejectsx,rejectsy;
  CharP cardp,hp;
  double dt,tr,t1;
  double r,rr,rtim,rte,tadj;
  char fname[KSTR],finame[KSTR],foname[KSTR],card[KSTR];
  char typ,nbytes,tag[KSTR],header[10000];
  char c,st[KSTR],units[KSTR];
  Long i,k,np,nb,ne,NU,data1,data2,i1,npold,mask;
  Long data,ncal,nte,tim,type,NP,OffsetOld;
  Long fetime;
  int  fenewcount,feoldcount;
  ULong sl,sf,si;
  unsigned char Signed,nshift;
  double cal[6];
  int  j,te,failure,readcheck,rejectsFound,Zero;
  short int datai;
  unsigned char datab;
  short         databs;
  char  fename[KSTR];
  Long  fpos;
  short ednew,edold;
  Aheader *ah;

  si = sizeof(j);
  sl = sizeof(np);
  sf = sizeof(dt);

  nte      = 0;
  Signed   = 0;
  zeroread = 0;
  
  if (AssertStack(2,dostr,dosignal,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL)) StackError("signal","abread");
  if (!notstopped) return;

  get(&s);    pop();  /*h#i(signal:s)*/
  get(fname);         /*h#i(string:fname)*/
  
  if ((filp=fopen(fname,"rb"))==NULL){
    sprintf(st,"Unable to open \"%s\"\n",fname);
    printa(st);  
    dostop(); return;
  }

  ah = (Aheader *)malloc(sizeof(Aheader));
  getAheader(ah,filp);

  if(!strcmp(ah->dtype,"cw")){
     pop();
     cwread(ah,s,fname);
     return;
  }

  np   = ah->np  ;
  t1   = ah->t1  ;
  nb   = ah->nb  ;
  dt   = ah->dt  ;
  ncal = ah->ncal;
  type = ah->type;

  Zero     = 0;
  zeroread = 0;
  if(np==0){ np = s->mp; Zero=1; if(s->np > zeroread)zeroread=s->np;}

  if(ncal==0){
     printm("Missing cal factors in an ascii file header.");
     dostop(); return;
  }
  if((nb==0)||(dt==0.0)||(t1>1.e9)){
     printm("Missing data in an ascii file header.");
     dostop(); return;
  }
  pop();

  NP        = s->np;
  OffsetOld = s->offset;

  s->quant  = fabs(ah->cal[1]);
  s->t1skew = ah->t1skew;
  s->type   = type;
  s->dt     = dt;
  s->np     = np;
  s->t1     = t1;
  nshift    = 32-(8*(nb));
  t         = s->data;

  s->ncal = ncal;    
  for(i=0; i<6; i++){
    cal[i]    = ah->cal[i];
    s->cal[i] = ah->cal[i];
  }
  s->nbytes = nb;
  
  npold = np;
  
  strcpy(s->tag,ah->tag);
  
  mask = 0;
  if (Signed){
    mask=255;
    for (i=1; i<nb; i++) mask = (mask<<8)|255;
  }   
  
  if (test(0,doreal)){
    get(&tr); pop(); /*h#i(real:tr)Optional*/
    s->t1 = t1 - tr;
  }   

  if(Zero&&(NP!=0)){
     swap();
     drop();
     k = (s->offset)+NP+1;
     push(doint,&k);
     swap();
     t = s->data + k - 1;
     s->np = np;
     npold = s->mp;
  }  
/*
  s->np     = np;
*/
  over(); over();
  if (geti1i2(&i1,&np,&(s->t1),s->dt,s->mp)){ /*h#i(real|int:t1|i1)Starting time -or- index*/
                                              /*h#i(real|int:t2|i2)Ending time -or- length*/
    rejectsFound = 0;
    if (!AssertItem(2,1,dovector,NL,NL,NL,NL)){
      rot(); get(&rejects); pop();
      rejects->np = 0;
      rejectsx = rejects->x;
      rejectsy = rejects->y;
      rejectsFound=1;
    }

    if (i1>=npold){
      sprintf(st,"Can not locate starting point in file %s\n",fname);
      printa(st);
      dostop(); return;
    }
    if(!Zero){
       if ((i1+np)>npold) np = npold-i1;
    }
    t1 = s->t1;
    if (nte>0){
      tadj = 0.0;
      for(i=0; i<nte; i++){
	fread(&tim,sl,1,filp);
	fread(&te ,si,1,filp);
	rtim = (tim/1000.0)-tr;
	rte  = te /1000.0;
	if (t1>rtim) tadj=rte;
      }
      i1 -= (tadj/dt);
      if (i1<0) i1=0;
    }
    if((!Zero)||(NP==0)) s->offset = s->offset_r = i1;
    failure = fseek(filp,i1*nb,1);
    readcheck = 0;
    i=0;

    if(!failure) StartEdits(fname);

    if (nb == 2){
       if(!failure) while((i<np)&&(!readcheck)){
          fread(&datai,2,1,filp);
          readcheck = feof(filp);
          if(!readcheck){ 
             ApplyEdits(fname,datai);
             j=ncal-1;
             rr = cal[j];
             while(j>0) rr = rr*datai + cal[--j];
             *t++ = rr;
             i++;
	  }
       }
    }
    else if (nb == 1){
       if(!failure){
          if(!strncmp(ah->dtype,"PCMWIS",3)){
             while((i<np)&&(!readcheck)){
                fread(&datab,1,1,filp);
                databs  = datab;
                if(databs&128) databs |= 0xff00;
                databs *= -1;
                if(databs == 128) databs = -128;
                readcheck = feof(filp);
                if(!readcheck){ 
                   ApplyEdits(fname,databs);
                   j=ncal-1;
                   rr = cal[j];
                   while(j>0) rr = rr*databs + cal[--j];
                   *t++ = rr;
                   i++;
                }
             }
          }
          else if(!strncmp(ah->dtype,"pcmwis",3)){
             while((i<np)&&(!readcheck)){
                fread(&datab,1,1,filp);
                databs  = datab;
                if(databs&128) databs |= 0xff00;
                readcheck = feof(filp);
                if(!readcheck){ 
                   ApplyEdits(fname,databs);
                   j=ncal-1;
                   rr = cal[j];
                   while(j>0) rr = rr*databs + cal[--j];
                   *t++ = rr;
                   i++;
                }
             }
          }
          else{
             while((i<np)&&(!readcheck)){
                fread(&datab,1,1,filp);
                readcheck = feof(filp);
                if(!readcheck){ 
/*                 ApplyEdits(fname,datab); */
                   j=ncal-1;
                   rr = cal[j];
                   while(j>0) rr = rr*datab + cal[--j];
                   *t++ = rr;
                   i++;
                }
             }
          }
       }
    }   
    else{
      sprintf(st,"Can Not locate starting point in file %s\n",fname);
      printa(st);
      dostop(); return;
    }
    if(Zero){
       s->np     = i + NP;
       s->offset = OffsetOld;
    }
    else     s->np = i;
  }
  free(ah);
  fclose(fedit); fedit=NULL;
  fclose(filp);  filp=NULL;
  drop(); drop();
  if ((rejectsFound)&&((rejects->np)>0)){
    rejectsx = rejects->x;
    rejectsy = rejects->y;
    for(k=0; k<(rejects->np); k++){
      j=ncal-1;
      rr=cal[j];
      while(j>0) rr = rr*(*rejectsy) + cal[--j];
      *rejectsy++ = rr; 
      *rejectsx = (((*rejectsx)-(s->offset))*(s->dt))+(s->t1);
      rejectsx++;
    } 
  }

  Result(dosignal,s); /*h#=(signal:s)*/
  if (s->np == 0){
    if(Readcheck){
      printm("Unsuccessful read - the resulting signal is empty.\n");
      dostop();
    }
    return;
  }
}

/*h#f*/ void binaryread()
/*h# This command is waiting for further documentation.*/
{ SignalP s;
  CharP   sp,sp2;
  DoubleP t;
  float   r,rb;
  char    line[257],key[20];
  int     keyword,ntag;
  Long    mp,np,i,i1,count;
  char    st[5000];
  
  if (AssertStack(2,dostr,dosignal,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL)) StackError("signal","binaryread");
  
  get(&s);    pop(); /*h#i(signal:s)*/
  get(fname); pop(); /*h#i(string:fname)*/

  if ((filp=fopen(fname,"rb"))==NULL){
    sprintf(st,"Unable to open \"%s\"\n",fname);
    printa(st);
    dostop(); return;
  }
  else{
    ntag  = 0;
    t     = s->data;
    mp    = s->mp;
    count = 0;
    s->t1 = 0.0;
    fread(&r,4,1,filp);
      s->dt = r;
    fread(&r,4,1,filp);
    while((count<mp)&&(!feof(filp))){
      count++;
      *t++ = (double)r;
      fread(&r,4,1,filp);
    }
    s->np = count;
    fclose(filp); filp=NULL;
    Result(dosignal,s); /*h#=(signal:s)*/
  }
}

/*h#f*/ void binarywrite()
/*h# This command is waiting for further documentation.*/
{ SignalP s;
  CharP   sp,sp2;
  DoubleP t;
  float   r,rb;
  char    line[257],key[20];
  int     keyword,ntag;
  Long    mp,np,i,i1,count;
  char    st[5000];
  
  if (AssertStack(2,dostr,dosignal,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL)) StackError("signal","binarywrite");
  
  get(&s);    pop(); /*h#i(signal:s)*/
  get(fname); pop(); /*h#i(string:fname)*/

  if ((filp=fopen(fname,"wb"))==NULL){
    sprintf(st,"Unable to open \"%s\"\n",fname);
    printa(st);
    dostop(); return;
  }
  else{
    ntag  = 0;
    t     = s->data;
    np    = s->np;
    s->t1 = 0.0;
    r = s->dt;
    fwrite(&r,4,1,filp);
    for(i=0; i<np; i++){
      r = (float)(*t++);
      fwrite(&r,4,1,filp);
    }
    fclose(filp); filp=NULL;
  }
}

/*h#f*/ void binarylistread()
/*h# This command is waiting for further documentation.*/
{ char     S[KSTR];
  ListP    L,Lbak;
  SignalP  s[50],sgnl;
  DoubleP  t[50];
  float    r;
  char     Tag[10],*tp;
  Long     size;
  Long     ns,np,fpos,minnp;

  DoubleP *a,*b,bb;
  ppointer c,d;
  Long i,j,k,nr,nc,nc1;
  double *m1p,*m2p,*m3p,sum;
  double t1,dt;

  if (AssertStack(2,dostr,dooary,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL)) StackError("list","binarylistread");

  get(&L);    pop(); /*h#i(list:L)*/
  get(fname); pop(); /*h#i(string:fname)*/

  if((filp=fopen(fname,"rb"))==NULL){
     sprintf(S,"Unable to open file: \"%s\"\n",fname);
     printa(S);
     dostop();
     return;
  }
  fseek(filp,0,2);
  fpos = ftell(filp);

  fseek(filp,0,0);
  fread(&ns,4,1,filp);

  np = (fpos-4-(ns*8))/(4*ns);

  Lbak  = L;
  size  = 0;
  minnp = 0;
  if(L->c!=NULL) while(L!=NULL) { 
     if (L->c != dosignal){
        printf("This list must consist entirely of signals!\n");
        dostop();
        return;
     }

     sgnl    = (SignalP)(L->d);
     s[size] = sgnl;
     t[size] = sgnl->data;
     if(sgnl->mp > minnp) minnp = sgnl->mp;

     L=L->n; 
     size++; 
  }

  L = Lbak;

  if(ns>size){
     printf("Not enough output signals in the list.\n");
     dostop(); return;
  }
  if(np>minnp){
     printf("Signals are not large enough!\n");
     printf("Space is required for at least %ld data points\n",np);
     printf("Smallest signal has space for %ld data points\n",minnp);
     dostop();
     return;
  }

  for(i=0; i<ns; i++){
     fread(Tag,8,1,filp);
     Tag[8] = ' ';
     tp = Tag+8;
     while((*tp == ' ')&&(tp>Tag)) tp--;
     *(tp+1) = '\0';
     strcat(Tag,"\\");
     strcpy(s[i]->tag,Tag);
     s[i]->np = np;
     s[i]->t1 = 0.0;
     s[i]->dt = 1.0;
  }

  for(i=0; i<np; i++){
     for(j=0; j<ns; j++){
        fread(&r,4,1,filp);
        *t[j]++ = r;
     }
  }
  Result(dooary,L); /*h#=(list:L)*/
}

/*h#f*/ void bootstrap()

/*h# Extract a bootstrap sample from s1 and place into s2. A bootstrap
  h# sample is one in which the points in s1 are selected at random and
  h# with replacement. The receiving signal s2 can be any size. Points are
  h# simply sampled from s1 until s2 is filled up.  */

{ SignalP s1,s2;
  DoubleP t1,t2;
  double  rnp;
  Long    mp1,mp2,np1,np2,i,j;
  
  if (AssertStack(2,dosignal,dosignal,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL)) StackError("signal","bootstrap");
  
  get(&s2); pop(); /*h#i(signal:s2)Signal to receive the bootstrap sample.*/
  get(&s1); pop(); /*h#i(signal:s1)Signal containing the data.*/

  np1 = s1->np;
  np2 = s2->np;
  
  t1 = s1->data;
  t2 = s2->data;
  rnp = (double)np1;

  for(i=0; i<np2; i++){
     j = rnp*ran1(&randomseed);
     *t2++ = t1[j];
  }
  Result(dosignal,s2); /*h#=(signal:s2)*/
}

/*h#f*/ void afread()
/*h# This command is waiting for further documentation.*/
{ SignalP s;
  CharP   sp,sp2;
  DoubleP t;
  char    line[257],key[20];
  int     keyword,ntag;
  Long    np,i,i1;
  char    st[5000];
  
  if (AssertStack(2,dostr,dosignal,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL)) StackError("signal","aread");
  
  get(&s);    pop();                             /*h#i(signal:s)*/
  get(fname); pop();                             /*h#i(string:fname)*/
  if ((filp=fopen(fname,"rb"))==NULL){
    sprintf(st,"Unable to open \"%s\"\n",fname);
    printa(st);
    dostop(); return;
  }
  else{
    ntag = 0;
    t = s->data;
    do {
      *line = getc(filp);
      keyword = ((*line)=='#');
      if (keyword){
	fgets(line,KSTR,filp);
        line[strlen(line)-1] = '\0';
	sscanf(line,"%s",key);
	if      (!strcmp(key,"type")) sscanf(line,"%s %ld",key,&(s->type));
	else if (!strcmp(key,"dt"  )) sscanf(line,"%s %lf",key,&(s->dt));
	else if (!strcmp(key,"t1"  )) sscanf(line,"%s %lf",key,&(s->t1));
	else if (!strcmp(key,"np"  )) sscanf(line,"%s %ld",key,&(s->np));
	else if (!strcmp(key,"tag" )){
	  sp  = line;
	  sp2 = sp + strlen(sp);
	  while((*sp!=' ')&&(*sp!='\0'))    sp++;
	  while((*sp==' ')&&(*sp!='\0'))    sp++;
	  while((!isgraph(*sp2))&&(sp2>sp)) sp2--;
	  *(sp2+1) = '\0';
	  strcpy(tagfield[ntag],sp);
	  ntag++;
	}
      }
    } while(keyword);
    ungetc(*line,filp);
    if (ntag>0){
       strcpy(st,"\\");
       for(i=0; i<ntag; i++){
          strcat(st,tagfield[i]);
	  strcat(st,"\\");
       }
       strncpy(s->tag,st,255);
    }
    np = s->np;
    if (geti1i2(&i1,&np,&(s->t1),s->dt,s->mp)){
      if (np>s->np) np = s->np;
      s->np = np;
      t  = (s->data);
      if (i1>0) for(i=0; i<i1; i++) fgets(line,KSTR,filp);
      for (i=0; i<np; i++) fscanf(filp,"%lf\n",t++);
    }
    fclose(filp); filp=NULL;
  }
  Result(dosignal,s); /*h#=(signal:s)*/
}

/*h#f*/ void afwrite()
/*h# This command is waiting for further documentation.*/
{ SignalP s;
  DoubleP t;
  CharP   tp;
  int     ntag;
  Long    i;
  char form[20];
  
  if (AssertStack(2,dostr,dosignal,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL)) StackError("signal","awrite");
  
  get(&s);    pop(); /*h#i(signal:s)*/
  get(fname); pop(); /*h#i(string:fname)*/
  if ((filp=fopen(fname,"wb"))==NULL) printa("Unable to open file\n");
  else{
    if (nfix>=0) sprintf(form,"%%.%ldlf\n", nfix);
    else         sprintf(form,"%%.%ldle\n",-nfix);
    t = s->data;
    strcpy(tagparse,s->tag);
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
/*
    fprintf(filp,"#type %-14d\n",  s->type);
*/
    fprintf(filp,"#dt   %-14.7e\n",s->dt);
    fprintf(filp,"#t1   %-14.7e\n",s->t1);
    fprintf(filp,"#np   %-14ld\n", s->np);
    for (i=0; i<ntag;    i++) fprintf(filp,"#tag  %s\n",tagfield[i]);
    for (i=0; i<(s->np); i++) fprintf(filp,form,*(t+i));
    fclose(filp); filp=NULL;
  }
  Result(dosignal,s); /*h#=(signal:s)*/
}

/*h#f*/ void cleartag()
/*h# Clear the tag fields of a signal.*/
{ SignalP s;
  
  get(&s); pop(); /*h#i(signal:s)Signal to be cleared*/
  
  strcpy(s->tag,"");
}

/*h#f*/ void doline()
/*h# Construct a signal with points interpolated along a straight line.*/
{ SignalP s;
  DoubleP t;
  double x1,x2,y1,y2,dx,slope;
  Long   i,np;
  
  if (AssertStack(6,doreal,doreal,doreal,doreal,doint,dosignal,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL)) StackError("signal","line");
  
  get(&s);  pop(); /*h#i(signal:s)Receiving signal*/
  get(&np); pop(); /*h#i(int:np)  Number of points*/
  get(&y2); pop(); /*h#i(real:y2) y-coordinate at the right end of the line*/
  get(&x2); pop(); /*h#i(real:x2) x-coordinate at the right end of the line*/
  get(&y1); pop(); /*h#i(real:y1) y-coordinate at the left end of the line*/
  get(&x1); pop(); /*h#i(real:x1) x-coordinate at the left end of the line*/
  
  dx = (x2-x1)/(np-1);
  
  t     = s->data;
  s->dt = dx;
  s->t1 = x1;
  s->np = np;
  slope = (y2-y1)/(x2-x1);
  for (i=0; i<np; i++) *(t+i) = y1 + (i*slope*dx);
  Result(dosignal,s); /*h#=(signal:s)*/
}

/*h#f*/ void editchop()
/*h# Edit a signal. A rectangle is defined with two intervals - one along the
  h# x-axis and the other along the y-axis.
  h#
  h# An entire segment of the signal is replaced, starting with the first
  h# point that falls outside the y-axis interval and ending with the last
  h# point to do so.  The new values are calculated by linear interpolation
  h# between the nearest adjacent points outside the segment.*/
{ SignalP s;
  DoubleP t;
  double cm,t1,t2,cutlo,cuthi;
  Long i,i1,i2,left,right;
  
  if (AssertStack(5,doreal,doreal,doreal,doreal,dosignal,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL)) StackError("signal","editblock");
  
  get(&s);     pop(); /*h#i(signal:s)Signal to be edited*/
  get(&cuthi); pop(); /*h#i(real:cuthi)Upper end of y-axis interval*/
  get(&cutlo); pop(); /*h#i(real:cutlo)Lower end of y-axis interval*/
  get(&t2);    pop(); /*h#i(real:t2)   Upper end of x-axis interval*/
  get(&t1);    pop(); /*h#i(real:t1)   Lower end of x-axis interval*/
  
  t = s->data;
  i1 = (t1-(s->t1))/(s->dt);
  i2 = (t2-(s->t1))/(s->dt);
  if (i1<0)   i1 = 0;
  if (i2<0)   i2 = 0;
  if (i1>=(s->np)) i1 = ((s->np)-1);
  if (i2>=(s->np)) i2 = ((s->np)-1);
  if (i1>i2)  i1 = i2;
  
  left = i1; right = i2;
  while(( left<i2)&&(((*(t+ left)<cuthi))&&(*(t+ left)>cutlo)))  left++;
  while((right>i1)&&(((*(t+right)<cuthi))&&(*(t+right)>cutlo))) right--;
  left--;
  right++;
  
  for(i=(left+1); i<right; i++)
    *(t+i) = (*(t+right)-(*(t+left)))
      * ((double)(i-left)/(right-left))
	+ *(t+left);
  
  Result(dosignal,s); /*h#=(signal:s)*/
}

/*h#f*/ void editdice()
/*h# Edit a signal. A rectangle is defined with two intervals - one along the
  h# x-axis and the other along the y-axis.
  h#
  h# Any points in the signal that lie within the x-axis interval but
  h# outside the y-axis interval are then identified as outliers. These
  h# outliers are then replaced by linear interpolation between the nearest
  h# adjacent non-outlier points.*/
{ SignalP s;
  DoubleP t;
  double cm,t1,t2,cutlo,cuthi;
  Long i,i1,i2,left,right;
  
  if (AssertStack(5,doreal,doreal,doreal,doreal,dosignal,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL)) StackError("signal","edit");
  
  get(&s);     pop(); /*h#i(signal:s)Signal to be edited*/
  get(&cuthi); pop(); /*h#i(real:cuthi) Upper end of y-axis interval*/
  get(&cutlo); pop(); /*h#i(real:cutlo) Lower end of y-axis interval*/
  get(&t2);    pop(); /*h#i(real:t2)    Upper end of x-axis interval*/
  get(&t1);    pop(); /*h#i(real:t1)    Lower end of x-axis interval*/
  
  t  = s->data;
  i1 = (t1-(s->t1))/(s->dt);
  i2 = (t2-(s->t1))/(s->dt);
  if (i1<0)   i1 = 0;
  if (i2<0)   i2 = 0;
  if (i1>=(s->np)) i1 = ((s->np)-1);
  if (i2>=(s->np)) i2 = ((s->np)-1);
  if (i1>i2)  i1 = i2;
  left = i1;
  
  do{
    while((left<i2)&&(((*(t+left)<cuthi))&&(*(t+left)>cutlo))) 
      left++;
    right=left;
    left--;
    while((right<i2)&&(((*(t+right)>cuthi))||(*(t+right)<cutlo))) right++;
    for(i=(left+1); i<right; i++)
      *(t+i) = (*(t+right)-(*(t+left)))
	* ((double)(i-left)/(right-left))
	  + *(t+left);
    left=right;
  } while(right<i2);
  Result(dosignal,s); /*h#=(signal:s)*/
}

/*###*/ void four1(DoubleP data,Long nn,Long isign)
{ Long n,mmax,m,j,istep,i;
  double wtemp,wr,wpr,wpi,wi,theta;
  double tempr,tempi;
  
  n = nn<<1;
  j = 1;
  for (i=1; i<n; i+=2) {
    if (j>i) {
      SWAP(*(data+j),*(data+i));
      SWAP(*(data+j+1),*(data+i+1));
    }
    m = n>>1;
    while ((m>=2)&&(j>m)) {
      j -= m;
      m >>= 1;
    }
    j += m;
  }
  mmax=2;
  while (n>mmax) {
    istep = 2*mmax;
    theta = pi2/(isign*mmax);
    wtemp = sin(0.5*theta);
    wpr   = -2.0*sq(wtemp);
    wpi   = sin(theta);
    wr    = 1.0;
    wi    = 0.0;
    for (m=1; m<mmax; m+=2) {
      for (i=m; i<=n; i+=istep) {
	j = i+mmax;
	tempr       =  wr* *(data+j)-wi* *(data+j+1);
	tempi       =  wr* *(data+j+1)+wi* *(data+j);
	*(data+j)   =  *(data+i)-tempr;
	*(data+j+1) =  *(data+i+1)-tempi;
	*(data+i)   += tempr;
	*(data+i+1) += tempi;
      }
      wr = (wtemp=wr)*wpr-wi*wpi+wr;
      wi = wi*wpr+wtemp*wpi+wi;
    }
    mmax = istep;
  }
}

/*h#f*/ void getcals()
/*h# If a signal has been read from a MUST file, this function 
  h# returns the cal factors used to build the signal.*/
{ SignalP s;
  int     i;
  double dt;
  
  get(&s); pop();                       /*h#i(signal:s)*/
  for(i=((s->ncal)-1); i>=0; i--){
     Resultpr(doreal,&(s->cal[i]));     /*h#o(real:cal)ncal cal factors*/
  }
  Resultpi(doint,&(s->ncal));           /*h#o(int:ncal)*/
}

/*h#f*/ void getdt()
/*h# A variable, this is the constant time step of a signal. Also,
  h# dt = 1/(sampling rate).*/

{ SignalP s;
  double dt;
  
  get(&s); pop();     /*h#iA2b1(signal:s)*/
  if (storing) {
    get(&dt); pop();  /*h#iA1(real:dt)*/
    s->dt = dt;
    storing = 0;
  }
  else {
    dt = s->dt;       /*h#ob1(real:dt)*/
    push(doreal,&dt);
  }
  Result(doreal,&dt);
}

/*h#f*/ void getheader()
/*h# Return the header information of a signal.*/
{ SignalP s;
  
  get    (&s); pop();           /*h#i(signal:s)*/
  push   (doint ,&(s->type));   /*h#o(int:type)0: time domain 1: frequency domain*/
  push   (doreal,&(s->dt));     /*h#o(real:dt) delta time = 1/sampling rate*/
  push   (doreal,&(s->t1));     /*h#o(real:t1) start time*/
  push   (doint ,&(s->np));     /*h#o(int:np)  signal length*/
  Resultpi(doint ,&(s->mp));    /*h#o(int:mp)  max signal length allocated*/
}

/*h#f*/ void getmp()
/*h# Access or change the maximum capacity of a signal.*/

{ SignalP s;
  DoubleP d;
  Long mp,np;
  double t;
  ULong nm;

  get(&s); pop(); /*h#iA2b1(signal:s)*/
  if (storing) {
    get(&np); pop();   /*h#iA1(int:m)New signal capacity*/
    s->np   = s->np_r = 0;
    if (np > s->mp_r){
      d       = s->data_r;
      nm      = (np+3)*sizeof(double);
      s->data = s->data_r = ((DoubleP)realloc(d-2,nm))+2;
      s->mp   = s->mp_r = np;
    }   
    storing = 0;
  }
  else {
    mp = s->mp;
    Resultpi(doint,&mp); /*h#ob1(int:m)Current signal capacity*/
  }
}

/*h#f*/ void getnp()
/*h# Get or set the current size of a signal. If the signal size is set to
  h# something smaller, the signal is simply truncated. If set to something
  h# larger, the additional points in the signal are set to zero.*/

{ SignalP s;
  Long mp,np,i;
  double *t;
  
  get(&s); pop(); /*h#iA2b1(signal:s)*/

  if (storing) {
    get(&np); pop(); /*h#iA1(int:np)New signal size*/
    mp = s->mp;
    t  = s->data;
    if (np>mp) np=mp;
    if(np > s->np) for(i = s->np; i<np; i++) *t++ = 0.0;
    s->np = np;
    storing = 0;
  }
  else {
    np = s->np;
    push(doint,&np); /*h#ob1(int:np)Current signal size*/
  }
  Result(doint,&np);
}

/*h#f*/ void gett1()
/*h Get or set the start time of a signal.*/
{ SignalP s;
  double t1;
  
  get(&s); pop();    /*h#iA2b2(signal:s)*/
  if (storing) {
    get(&t1); pop(); /*h#iA1(real:start)*/
    s->t1 = t1;
    storing = 0;
  }
  else {
    t1 = s->t1;
    push(doreal,&t1); /*h#ob1(real:start)*/
  }
  Result(doreal,&t1);
}

/*h#f*/ void gettag()
/*h# This command is waiting for further documentation.*/
{ static CharP sp;
  SignalP s;
  
  get(&s); pop(); /*h#iA2b1(signal:s)*/
  sp = s->tag;
  if (storing){
    get(tag); pop(); /*h#iA1(string:tag)*/
    if (strlen(tag)>254){
      printm("Tag space already full!");
/*
      dostop(); return;
*/
    }
    else{
       if (*tag=='\\')
         strncpy(s->tag,tag,255);
       else{
         strncat(s->tag,tag,254-strlen(s->tag));
         strcat(s->tag,"\\");
       }
       storing=0;
    }
  }
  else push(dostr,sp); /*h#o(string:tag)*/
  Result(dostr,sp);
}

/*h#f*/ void gettagfield()
/*h# This command is waiting for further documentation.*/
{ SignalP s;
  CharP sp,tp,dl;
  int i,nf,ntag;
  
  dl = "\\";
  
  if (AssertStack(2,doint,dosignal,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL)) StackError("signal","tagfield");
  
  get(&s);  pop(); /*h#iA3b2(signal:s)*/
  get(&nf); pop(); /*h#iA2b1(int:nf)*/
  
  sp = s->tag;
  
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
    get(tag); pop(); /*h#iA1(string:tag)*/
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
    if (nf<ntag){
      sp = tagfield[nf];
      if (sp!=NULL) Resultps(dostr,sp); else Resultps(dostr,""); /*h#ob1(string:sp)*/
    }
    else{
      printm("Attempting to access a nonexistent tag field.");
      push(doint,&nf);
      Resultps(dosignal,s);
    }
  }
}

/*h#f*/ void gettype() 
/*h# Get or set the type of a signal. One (1) indicates a
  h# complex-valued frequency domain signal.  Zero (0) indicates a
  h# real-valued time domain signal.*/
{ SignalP s;
  Long typ;
  
  get(&s); pop();          /*h#iA2b1(signal:s)*/
  if (storing) {
    get(&typ); pop();      /*h#iA1(int:type)*/
    s->type = typ;
    storing = 0;
  }
  else {
    typ = s->type;
    Resultpi(doint,&typ);  /*h#ob1(int:type)*/
  }
}

/*h#f*/ void getwindowfactor()
/*h# This command is waiting for further documentation.*/
{ Resultpr(doreal,&windowfactor); /*h#o(real:factor)*/
}

/*h#f*/ void getwindowname()
/*h# This command is waiting for further documentation.*/
{ Resultps(dostr,windowname); /*h#o(string:name)*/
}

/*###*/ void hamming()
{ SignalP s;
  DoubleP data;
  Long n;
  static double coef[2] = { 1.0,0.428752};
  
  get(&s); pop();
  
  n    = s->np;
  data = s->data;
  
  DoApplyWindow(data,n,2,coef);
}

/*###*/ void hanning()
{ SignalP s;
  DoubleP data;
  Long n;
  static double coef[2] = { 1.0,0.5};
  
  get(&s); pop();
  
  n    = s->np;
  data = s->data;
  
  DoApplyWindow(data,n,2,coef);
}

/*h#f*/ void moment()
/*h# Calculate the statistical moments of a signal.*/
{ SignalP s;
  DoubleP t;
  double  sum,p,ave,adev,sdev,svar,skew,curt;
  Long j,np;
  
  get(&s); pop(); /*h#i(signal:s)*/
  
  np = s->np;
  t  = s->data;
  
  sum = 0.0;
  for(j=0; j<np; j++) sum += *t++;
  ave = sum/np;
  t   = s->data;
  
  adev = svar = skew = curt = 0.0;
  for(j=0; j<np; j++){
    adev += fabs(sum=((*t++)-ave));
    svar += (p=sum*sum);
    skew += (p *= sum);
    curt += (p *= sum);
  }
  adev /= np;
  svar /= (np-1);
  sdev  = sqrt(svar);
  if (svar>0.0){
    skew /= (np*svar*sdev);
    curt /= (np*svar*svar); curt -= 3.0;
  }
  else{
    printm("Variance equals zero");
  }
  push   (doreal,&ave);   /*h#o(real:mean)Mean*/
  push   (doreal,&adev);  /*h#o(real:adev)Absolute deviation*/
  push   (doreal,&sdev);  /*h#o(real:sdev)Standard deviation*/
  push   (doreal,&skew);  /*h#o(real:skew)Skewness*/
  Resultpr(doreal,&curt); /*h#o(real:kurt)Kurtosis*/
}

/*###*/ void mpad(s,nu)
     SignalP s;
     Long nu;
{ DoubleP tfp;
  Long   np;
  Long i,j,np2,npp,npnew;
  
  tfp = s->data;
  npnew = pow2(nu);
  np2   = (s->np)/2;
  npp   = npnew-(s->np)+np2;
  for (i=np2; i<(s->np); i++){
    j = npnew-(s->np)+i;
    *(tfp+j) = *(tfp+i);
  }
  for (i=np2; i<npp; i++) *(tfp+i) = 0.0;
  s->np = npnew;
}

/*h#f*/ void mustwrite()
/*h# Write a signal to a file.
  h# format.  This format consists of an ascii header which defines timing,
  h# calibration factors, etc.  and a binary data portion. For the binary
  h# data portion, the data is converted into signed two byte integers. The
  h# calibration factors are determined so that the data will be
  h# approximately full range.*/

{ char           S[KSTR];
  SignalP        s;
  DoubleP        t;
  CharP          tp;
  double         r,rmax,rmin,kmax,kmin;
  double         cal0,cal1;
  int            ntag;
  short int      data;
  Long           i;
  char           form[20];
  char          *idata;
  
  if (AssertStack(2,dostr,dosignal,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL)) StackError("signal","mustwrite");
  
  kmax =  32767.;
  kmin = -32767.;

  get(&s);    pop(); /*h#i(signal:s)*/
  get(fname); pop(); /*h#i(string:fname)File name*/

  if((filp=fopen(fname,"wb"))==NULL){
     sprintf(S,"Unable to open file (%s)\n",fname);
     printa(S);
  }
  else{
    t = s->data;
    strcpy(tagparse,s->tag);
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

    t = s->data;
    rmax = rmin = *t++;
    for (i=1; i<s->np; i++){
      r = *t++;
      if (r>rmax) rmax=r;
      if (r<rmin) rmin=r;
    }
    cal1 = (rmax-rmin)/(kmax-kmin);
    cal0 = ((kmax*rmin)-(kmin*rmax))/(kmax-kmin); 

    fprintf(filp,"nbytes\t=\t2\n");
    fprintf(filp,"type\t=\t%ld\n",s->type);
    fprintf(filp,"np\t=\t%ld\n",s->np);
    fprintf(filp,"t1\t=\t%.15le\n",s->t1);
    fprintf(filp,"dt\t=\t%.15le\n",s->dt);
    fprintf(filp,"P0\t=\t%.15le\n",cal0);
    fprintf(filp,"P1\t=\t%.15le\n",cal1);
    fprintf(filp,"I0\t=\t%.15le\n",0.0);
    fprintf(filp,"I1\t=\t%.15le\n",1.0);
    for (i=0; i<ntag;i++) fprintf(filp,"#tag%ld\t=\t\"%s\"\n",i,tagfield[i]);
    fprintf(filp,"end-of-header\n");

    t = s->data;
    idata = (char*)(&data);

    if(ifswab){
       for (i=0; i<s->np; i++){
         data = floor((((*t++)-cal0)/cal1)+0.5);
         fwrite(idata+1,1,1,filp);
         fwrite(idata  ,1,1,filp);
       }
    }
    else{
       for (i=0; i<s->np; i++){
         data = floor((((*t++)-cal0)/cal1)+0.5);
         fwrite(idata  ,1,1,filp);
         fwrite(idata+1,1,1,filp);
       }
    }

    fclose(filp); filp=NULL;
  }
}

/*h#f*/ void mustwritecal8u()
/*h# Write a signal to a file.
  h# format using provided cal factors.  This format consists of an ascii
  h# header which defines timing, calibration factors, etc.  and a binary
  h# data portion. For the binary data portion, the data is converted into
  h# signed two byte integers. The calibration factors are determined so
  h# that the data will be approximately full range.*/
{ char           S[KSTR];
  ListP          L,L1,L2;
  SignalP        s;
  DoubleP        t;
  CharP          tp;
  double         r,rmax,rmin,kmax,kmin;
  double         cal0,cal1;
  int            ntag;
  short int      data;
  Long           i;
  char           form[20];
  char          *idata;
  
  if (AssertStack(5,dostr,dooary,doreal,doreal,dosignal,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL)) StackError("signal","mustwritecal");

  kmax =  32767.;
  kmin = -32767.;

  get(&s);       pop(); /*h#i(signal:s)*/
  get(&cal1);    pop(); /*h#i(real:cal1)*/
  get(&cal0);    pop(); /*h#i(real:cal0)*/
  get(&L);       pop(); /*h#i(list:L)*/
  get(fname);    pop(); /*h#i(string:fname)File name*/

  if((filp=fopen(fname,"wb"))==NULL){
     sprintf(S,"Unable to open file (%s)\n",fname);
     printa(S);
  }
  else{

    strcpy(tagparse,s->tag);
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

    fprintf(filp,"dtype\t=\t8u\n");
    fprintf(filp,"nbytes\t=\t2\n");
    fprintf(filp,"type\t=\t%ld\n",s->type);
    fprintf(filp,"np\t=\t%ld\n",s->np);
    fprintf(filp,"t1\t=\t%.15le\n",s->t1);
    fprintf(filp,"dt\t=\t%.15le\n",s->dt);
    fprintf(filp,"P0\t=\t%.15le\n",cal0);
    fprintf(filp,"P1\t=\t%.15le\n",cal1);
    fprintf(filp,"I0\t=\t%.15le\n",0.0);
    fprintf(filp,"I1\t=\t%.15le\n",1.0);

    if(L->c!=NULL) while(L!=NULL) { 
       if (L->c != dooary){
          printf("This list must consist entirely of lists!\n");
          dostop();
          return;
       }

       L1 = (ListP)L->d;
       L2 = (ListP)L1->n;

       if ((L1->c != dostr)||(L2->c != dostr)){
          printf("This internal list must consist entirely of strings!\n");
          dostop();
          return;
       }

       fprintf(filp,"%s\t=\t%s\n",(char*)L1->d,(char*)L2->d);

       L=L->n; 
    }

    for (i=0; i<ntag;i++) fprintf(filp,"#tag%ld\t=\t\"%s\"\n",i,tagfield[i]);
    fprintf(filp,"end-of-header\n");

    t = s->data;
    idata = (char*)(&data);

    if(ifswab){
       for (i=0; i<s->np; i++){
         data = floor((((*t++)-cal0)/cal1)+0.5);
         if(data>kmax) data = kmax;
         if(data<kmin) data = kmin;
         fwrite(idata+1,1,1,filp);
         fwrite(idata  ,1,1,filp);
       }
    }
    else{
       for (i=0; i<s->np; i++){
         data = floor((((*t++)-cal0)/cal1)+0.5);
         if(data>kmax) data = kmax;
         if(data<kmin) data = kmin;
         fwrite(idata  ,1,1,filp);
         fwrite(idata+1,1,1,filp);
       }
    }

    fclose(filp); filp=NULL;
  }
}

/*========================== mustwritecal16================================*/

/*h#f*/ void mustwritecal16s()
/*h# Write a signal to a file.
  h# format using provided cal factors.  This format consists of an ascii
  h# header which defines timing, calibration factors, etc.  and a binary
  h# data portion. For the binary data portion, the data is converted into
  h# signed two byte integers. The calibration factors are determined so
  h# that the data will be approximately full range.*/
{ char           S[KSTR];
  ListP          L,L1,L2;
  SignalP        s;
  DoubleP        t;
  CharP          tp;
  double         r,rmax,rmin,kmax,kmin;
  double         cal0,cal1;
  int            ntag;
  int            data;
  int            D;
  Long           i;
  char           form[20];
  char          *idata;
 
  if (AssertStack(5,dostr,dooary,doreal,doreal,dosignal,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL)) StackError("signal","mustwritecal");

  kmax = (double)((127<<8)+255);
  kmin = -kmax;

  D = sizeof(data);

  get(&s);       pop(); /*h#i(signal:s)*/
  get(&cal1);    pop(); /*h#i(real:cal1)*/
  get(&cal0);    pop(); /*h#i(real:cal0)*/
  get(&L);       pop(); /*h#i(list:L)*/
  get(fname);    pop(); /*h#i(string:fname)File name*/

  if((filp=fopen(fname,"wb"))==NULL){
     sprintf(S,"Unable to open file (%s)\n",fname);
     printa(S);
  }
  else{

    strcpy(tagparse,s->tag);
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

    fprintf(filp,"dtype\t=\t16s\n");
    fprintf(filp,"nbytes\t=\t2\n");
    fprintf(filp,"type\t=\t%ld\n",s->type);
    fprintf(filp,"np\t=\t%ld\n",s->np);
    fprintf(filp,"t1\t=\t%.15le\n",s->t1);
    fprintf(filp,"dt\t=\t%.15le\n",s->dt);
    fprintf(filp,"P0\t=\t%.15le\n",cal0);
    fprintf(filp,"P1\t=\t%.15le\n",cal1);
    fprintf(filp,"I0\t=\t%.15le\n",0.0);
    fprintf(filp,"I1\t=\t%.15le\n",1.0);

    if(L->c!=NULL) while(L!=NULL) { 
       if (L->c != dooary){
          printf("This list must consist entirely of lists!\n");
          dostop();
          return;
       }

       L1 = (ListP)L->d;
       L2 = (ListP)L1->n;

       if ((L1->c != dostr)||(L2->c != dostr)){
          printf("This internal list must consist entirely of strings!\n");
          dostop();
          return;
       }

       fprintf(filp,"%s\t=\t%s\n",(char*)L1->d,(char*)L2->d);

       L=L->n; 
    }

    for (i=0; i<ntag;i++) fprintf(filp,"#tag%ld\t=\t\"%s\"\n",i,tagfield[i]);
    fprintf(filp,"end-of-header\n");

    t = s->data;
    idata = (char*)(&data);

    if(!ifswab){
       for (i=0; i<s->np; i++){
         data = floor((((*t++)-cal0)/cal1)+0.5);
         if(data>kmax) data = kmax;
         if(data<kmin) data = kmin;
         fwrite(idata+D-2,1,1,filp);
         fwrite(idata+D-1,1,1,filp);
       }
    }
    else{
       for (i=0; i<s->np; i++){
         data = floor((((*t++)-cal0)/cal1)+0.5);
         if(data>kmax) data = kmax;
         if(data<kmin) data = kmin;
         fwrite(idata+1,1,1,filp);
         fwrite(idata  ,1,1,filp);
       }
    }

    fclose(filp); filp=NULL;
  }
}

/*h#f*/ void mustwritecal16u()
/*h# Write a signal to a file.
  h# format using provided cal factors.  This format consists of an ascii
  h# header which defines timing, calibration factors, etc.  and a binary
  h# data portion. For the binary data portion, the data is converted into
  h# signed two byte integers. The calibration factors are determined so
  h# that the data will be approximately full range.*/
{ char           S[KSTR];
   ListP          L,L1,L2;
  SignalP        s;
  DoubleP        t;
  CharP          tp;
  double         r,rmax,rmin,kmax,kmin;
  double         cal0,cal1;
  int            ntag;
  unsigned int   data;
  int            D;
  Long           i;
  char           form[20];
  char          *idata;
 
  if (AssertStack(5,dostr,dooary,doreal,doreal,dosignal,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL)) StackError("signal","mustwritecal");

  kmax = (double)((255<<8)+255);
  kmin = 0.0;

  D = sizeof(data);

  get(&s);       pop(); /*h#i(signal:s)*/
  get(&cal1);    pop(); /*h#i(real:cal1)*/
  get(&cal0);    pop(); /*h#i(real:cal0)*/
  get(&L);       pop(); /*h#i(list:L)*/
  get(fname);    pop(); /*h#i(string:fname)File name*/

  if((filp=fopen(fname,"wb"))==NULL){
     sprintf(S,"Unable to open file (%s)\n",fname);
     printa(S);
  }
  else{

    strcpy(tagparse,s->tag);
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

    fprintf(filp,"dtype\t=\t16u\n");
    fprintf(filp,"nbytes\t=\t2\n");
    fprintf(filp,"type\t=\t%ld\n",s->type);
    fprintf(filp,"np\t=\t%ld\n",s->np);
    fprintf(filp,"t1\t=\t%.15le\n",s->t1);
    fprintf(filp,"dt\t=\t%.15le\n",s->dt);
    fprintf(filp,"P0\t=\t%.15le\n",cal0);
    fprintf(filp,"P1\t=\t%.15le\n",cal1);
    fprintf(filp,"I0\t=\t%.15le\n",0.0);
    fprintf(filp,"I1\t=\t%.15le\n",1.0);

    if(L->c!=NULL) while(L!=NULL) { 
       if (L->c != dooary){
          printf("This list must consist entirely of lists!\n");
          dostop();
          return;
       }

       L1 = (ListP)L->d;
       L2 = (ListP)L1->n;

       if ((L1->c != dostr)||(L2->c != dostr)){
          printf("This internal list must consist entirely of strings!\n");
          dostop();
          return;
       }

       fprintf(filp,"%s\t=\t%s\n",(char*)L1->d,(char*)L2->d);

       L=L->n; 
    }

    for (i=0; i<ntag;i++) fprintf(filp,"#tag%ld\t=\t\"%s\"\n",i,tagfield[i]);
    fprintf(filp,"end-of-header\n");

    t = s->data;
    idata = (char*)(&data);

    if(ifswab){
       for (i=0; i<s->np; i++){
         data = floor((((*t++)-cal0)/cal1)+0.5);
         if(data>kmax) data = kmax;
         if(data<kmin) data = kmin;
         fwrite(idata+D-2,1,1,filp);
         fwrite(idata+D-1,1,1,filp);
       }
    }
    else{
       for (i=0; i<s->np; i++){
         data = floor((((*t++)-cal0)/cal1)+0.5);
         if(data>kmax) data = kmax;
         if(data<kmin) data = kmin;
         fwrite(idata+1,1,1,filp);
         fwrite(idata  ,1,1,filp);
       }
    }

    fclose(filp); filp=NULL;
  }
}

/*========================== mustwritecal24================================*/

/*h#f*/ void mustwritecal24s()
/*h# Write a signal to a file.
  h# format using provided cal factors.  This format consists of an ascii
  h# header which defines timing, calibration factors, etc.  and a binary
  h# data portion. For the binary data portion, the data is converted into
  h# signed two byte integers. The calibration factors are determined so
  h# that the data will be approximately full range.*/
{ char           S[KSTR];
  ListP          L,L1,L2;
  SignalP        s;
  DoubleP        t;
  CharP          tp;
  double         r,rmax,rmin,kmax,kmin;
  double         cal0,cal1;
  int            ntag;
  int            data;
  int            D;
  Long           i;
  char           form[20];
  char          *idata;
 
  if (AssertStack(5,dostr,dooary,doreal,doreal,dosignal,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL)) StackError("signal","mustwritecal");

  kmax = (double)((127<<16)+(255<<8)+255);
  kmin = -kmax;

  D = sizeof(data);

  get(&s);       pop(); /*h#i(signal:s)*/
  get(&cal1);    pop(); /*h#i(real:cal1)*/
  get(&cal0);    pop(); /*h#i(real:cal0)*/
  get(&L);       pop(); /*h#i(list:L)*/
  get(fname);    pop(); /*h#i(string:fname)File name*/

  if((filp=fopen(fname,"wb"))==NULL){
     sprintf(S,"Unable to open file (%s)\n",fname);
     printa(S);
  }
  else{

    strcpy(tagparse,s->tag);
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

    fprintf(filp,"dtype\t=\t24s\n");
    fprintf(filp,"nbytes\t=\t3\n");
    fprintf(filp,"np\t=\t%ld\n",s->np);
    fprintf(filp,"t1\t=\t%.15le\n",s->t1);
    fprintf(filp,"dt\t=\t%.15le\n",s->dt);
    fprintf(filp,"P0\t=\t%.15le\n",cal0);
    fprintf(filp,"P1\t=\t%.15le\n",cal1);
    fprintf(filp,"I0\t=\t%.15le\n",0.0);
    fprintf(filp,"I1\t=\t%.15le\n",1.0);

    if(L->c!=NULL) while(L!=NULL) { 
       if (L->c != dooary){
          printf("This list must consist entirely of lists!\n");
          dostop();
          return;
       }

       L1 = (ListP)L->d;
       L2 = (ListP)L1->n;

       if ((L1->c != dostr)||(L2->c != dostr)){
          printf("This internal list must consist entirely of strings!\n");
          dostop();
          return;
       }

       fprintf(filp,"%s\t=\t%s\n",(char*)L1->d,(char*)L2->d);

       L=L->n; 
    }

    for (i=0; i<ntag;i++) fprintf(filp,"#tag%ld\t=\t\"%s\"\n",i,tagfield[i]);
    fprintf(filp,"end-of-header\n");

    t = s->data;
    idata = (char*)(&data);

    if(!ifswab){
       for (i=0; i<s->np; i++){
         data = floor((((*t++)-cal0)/cal1)+0.5);
         if(data>kmax) data = kmax;
         if(data<kmin) data = kmin;
         fwrite(idata+D-3,1,1,filp);
         fwrite(idata+D-2,1,1,filp);
         fwrite(idata+D-1,1,1,filp);
       }
    }
    else{
       for (i=0; i<s->np; i++){
         data = floor((((*t++)-cal0)/cal1)+0.5);
         if(data>kmax) data = kmax;
         if(data<kmin) data = kmin;
         fwrite(idata+2,1,1,filp);
         fwrite(idata+1,1,1,filp);
         fwrite(idata  ,1,1,filp);
       }
    }

    fclose(filp); filp=NULL;
  }
}

/*h#f*/ void mustwritecal24u()
/*h# Write a signal to a file.
  h# format using provided cal factors.  This format consists of an ascii
  h# header which defines timing, calibration factors, etc.  and a binary
  h# data portion. For the binary data portion, the data is converted into
  h# signed two byte integers. The calibration factors are determined so
  h# that the data will be approximately full range.*/
{ char           S[KSTR];
  ListP          L,L1,L2;
  SignalP        s;
  DoubleP        t;
  CharP          tp;
  double         r,rmax,rmin,kmax,kmin;
  double         cal0,cal1;
  int            ntag;
  unsigned int   data;
  int            D;
  Long           i;
  char           form[20];
  char          *idata;
 
  if (AssertStack(5,dostr,dooary,doreal,doreal,dosignal,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL)) StackError("signal","mustwritecal");

  kmax = (double)((255<<16)+(255<<8)+255);
  kmin = 0;

  D = sizeof(data);

  get(&s);       pop(); /*h#i(signal:s)*/
  get(&cal1);    pop(); /*h#i(real:cal1)*/
  get(&cal0);    pop(); /*h#i(real:cal0)*/
  get(&L);       pop(); /*h#i(list:L)*/
  get(fname);    pop(); /*h#i(string:fname)File name*/

  if((filp=fopen(fname,"wb"))==NULL){
     sprintf(S,"Unable to open file (%s)\n",fname);
     printa(S);
  }
  else{

    strcpy(tagparse,s->tag);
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

    fprintf(filp,"dtype\t=\t24u\n");
    fprintf(filp,"nbytes\t=\t3\n");
    fprintf(filp,"np\t=\t%ld\n",s->np);
    fprintf(filp,"t1\t=\t%.15le\n",s->t1);
    fprintf(filp,"dt\t=\t%.15le\n",s->dt);
    fprintf(filp,"P0\t=\t%.15le\n",cal0);
    fprintf(filp,"P1\t=\t%.15le\n",cal1);
    fprintf(filp,"I0\t=\t%.15le\n",0.0);
    fprintf(filp,"I1\t=\t%.15le\n",1.0);

    if(L->c!=NULL) while(L!=NULL) { 
       if (L->c != dooary){
          printf("This list must consist entirely of lists!\n");
          dostop();
          return;
       }

       L1 = (ListP)L->d;
       L2 = (ListP)L1->n;

       if ((L1->c != dostr)||(L2->c != dostr)){
          printf("This internal list must consist entirely of strings!\n");
          dostop();
          return;
       }

       fprintf(filp,"%s\t=\t%s\n",(char*)L1->d,(char*)L2->d);

       L=L->n; 
    }

    for (i=0; i<ntag;i++) fprintf(filp,"#tag%ld\t=\t\"%s\"\n",i,tagfield[i]);
    fprintf(filp,"end-of-header\n");

    t = s->data;
    idata = (char*)(&data);

    if(!ifswab){
       for (i=0; i<s->np; i++){
         data = floor((((*t++)-cal0)/cal1)+0.5);
         if(data>kmax) data = kmax;
         if(data<kmin) data = kmin;
         fwrite(idata+D-3,1,1,filp);
         fwrite(idata+D-2,1,1,filp);
         fwrite(idata+D-1,1,1,filp);
       }
    }
    else{
       for (i=0; i<s->np; i++){
         data = floor((((*t++)-cal0)/cal1)+0.5);
         if(data>kmax) data = kmax;
         if(data<kmin) data = kmin;
         fwrite(idata+2,1,1,filp);
         fwrite(idata+1,1,1,filp);
         fwrite(idata  ,1,1,filp);
       }
    }

    fclose(filp); filp=NULL;
  }
}

/*========================== mustwritecal32================================*/

/*h#f*/ void mustwritecal32s()
/*h# Write a signal to a file.
  h# format using provided cal factors.  This format consists of an ascii
  h# header which defines timing, calibration factors, etc.  and a binary
  h# data portion. For the binary data portion, the data is converted into
  h# signed two byte integers. The calibration factors are determined so
  h# that the data will be approximately full range.*/
{ char           S[KSTR];
  ListP          L,L1,L2;
  SignalP        s;
  DoubleP        t;
  CharP          tp;
  double         r,rmax,rmin,kmax,kmin;
  double         cal0,cal1;
  int            ntag;
  int            data;
  int            D;
  Long           i;
  char           form[20];
  char          *idata;
 
  if (AssertStack(5,dostr,dooary,doreal,doreal,dosignal,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL)) StackError("signal","mustwritecal");

  kmax = (double)((127<<24)+(255<<16)+(255<<8)+255);
  kmin = -kmax;

  D = sizeof(data);

  get(&s);       pop(); /*h#i(signal:s)*/
  get(&cal1);    pop(); /*h#i(real:cal1)*/
  get(&cal0);    pop(); /*h#i(real:cal0)*/
  get(&L);       pop(); /*h#i(list:L)*/
  get(fname);    pop(); /*h#i(string:fname)File name*/

  if((filp=fopen(fname,"wb"))==NULL){
     sprintf(S,"Unable to open file (%s)\n",fname);
     printa(S);
  }
  else{

    strcpy(tagparse,s->tag);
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

    fprintf(filp,"dtype\t=\t32s\n");
    fprintf(filp,"nbytes\t=\t4\n");
    fprintf(filp,"np\t=\t%ld\n",s->np);
    fprintf(filp,"t1\t=\t%.15le\n",s->t1);
    fprintf(filp,"dt\t=\t%.15le\n",s->dt);
    fprintf(filp,"P0\t=\t%.15le\n",cal0);
    fprintf(filp,"P1\t=\t%.15le\n",cal1);
    fprintf(filp,"I0\t=\t%.15le\n",0.0);
    fprintf(filp,"I1\t=\t%.15le\n",1.0);

    if(L->c!=NULL) while(L!=NULL) { 
       if (L->c != dooary){
          printf("This list must consist entirely of lists!\n");
          dostop();
          return;
       }

       L1 = (ListP)L->d;
       L2 = (ListP)L1->n;

       if ((L1->c != dostr)||(L2->c != dostr)){
          printf("This internal list must consist entirely of strings!\n");
          dostop();
          return;
       }

       fprintf(filp,"%s\t=\t%s\n",(char*)L1->d,(char*)L2->d);

       L=L->n; 
    }

    for (i=0; i<ntag;i++) fprintf(filp,"#tag%ld\t=\t\"%s\"\n",i,tagfield[i]);
    fprintf(filp,"end-of-header\n");

    t = s->data;
    idata = (char*)(&data);

    if(!ifswab){
       for (i=0; i<s->np; i++){
         data = floor((((*t++)-cal0)/cal1)+0.5);
         if(data>kmax) data = kmax;
         if(data<kmin) data = kmin;
         fwrite(idata+3,1,1,filp);
         fwrite(idata+2,1,1,filp);
         fwrite(idata+1,1,1,filp);
         fwrite(idata  ,1,1,filp);
       }
    }
    else{
       for (i=0; i<s->np; i++){
         data = floor((((*t++)-cal0)/cal1)+0.5);
         if(data>kmax) data = kmax;
         if(data<kmin) data = kmin;
         fwrite(idata+D-4,1,1,filp);
         fwrite(idata+D-3,1,1,filp);
         fwrite(idata+D-2,1,1,filp);
         fwrite(idata+D-1,1,1,filp);
       }
    }

    fclose(filp); filp=NULL;
  }
}

/*h#f*/ void mustwritecal32u()
/*h# Write a signal to a file.
  h# format using provided cal factors.  This format consists of an ascii
  h# header which defines timing, calibration factors, etc.  and a binary
  h# data portion. For the binary data portion, the data is converted into
  h# signed two byte integers. The calibration factors are determined so
  h# that the data will be approximately full range.*/
{ char           S[KSTR];
  ListP          L,L1,L2;
  SignalP        s;
  DoubleP        t;
  CharP          tp;
  double         r,rmax,rmin,kmax,kmin;
  double         cal0,cal1;
  int            ntag;
  unsigned int   data;
  int            D;
  Long           i;
  char           form[20];
  char          *idata;
 
  if (AssertStack(5,dostr,dooary,doreal,doreal,dosignal,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL)) StackError("signal","mustwritecal");

  kmax = (double)((255<<24)+(255<<16)+(255<<8)+255);
  kmin = 0;

  D = sizeof(data);

  get(&s);       pop(); /*h#i(signal:s)*/
  get(&cal1);    pop(); /*h#i(real:cal1)*/
  get(&cal0);    pop(); /*h#i(real:cal0)*/
  get(&L);       pop(); /*h#i(list:L)*/
  get(fname);    pop(); /*h#i(string:fname)File name*/

  if((filp=fopen(fname,"wb"))==NULL){
     sprintf(S,"Unable to open file (%s)\n",fname);
     printa(S);
  }
  else{

    strcpy(tagparse,s->tag);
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

    fprintf(filp,"dtype\t=\t32u\n");
    fprintf(filp,"nbytes\t=\t4\n");
    fprintf(filp,"np\t=\t%ld\n",s->np);
    fprintf(filp,"t1\t=\t%.15le\n",s->t1);
    fprintf(filp,"dt\t=\t%.15le\n",s->dt);
    fprintf(filp,"P0\t=\t%.15le\n",cal0);
    fprintf(filp,"P1\t=\t%.15le\n",cal1);
    fprintf(filp,"I0\t=\t%.15le\n",0.0);
    fprintf(filp,"I1\t=\t%.15le\n",1.0);

    if(L->c!=NULL) while(L!=NULL) { 
       if (L->c != dooary){
          printf("This list must consist entirely of lists!\n");
          dostop();
          return;
       }

       L1 = (ListP)L->d;
       L2 = (ListP)L1->n;

       if ((L1->c != dostr)||(L2->c != dostr)){
          printf("This internal list must consist entirely of strings!\n");
          dostop();
          return;
       }

       fprintf(filp,"%s\t=\t%s\n",(char*)L1->d,(char*)L2->d);

       L=L->n; 
    }

    for (i=0; i<ntag;i++) fprintf(filp,"#tag%ld\t=\t\"%s\"\n",i,tagfield[i]);
    fprintf(filp,"end-of-header\n");

    t = s->data;
    idata = (char*)(&data);

    if(ifswab){
       for (i=0; i<s->np; i++){
         data = floor((((*t++)-cal0)/cal1)+0.5);
         if(data>kmax) data = kmax;
         if(data<kmin) data = kmin;
         fwrite(idata+3,1,1,filp);
         fwrite(idata+2,1,1,filp);
         fwrite(idata+1,1,1,filp);
         fwrite(idata  ,1,1,filp);
       }
    }
    else{
       for (i=0; i<s->np; i++){
         data = floor((((*t++)-cal0)/cal1)+0.5);
         if(data>kmax) data = kmax;
         if(data<kmin) data = kmin;
         fwrite(idata+D-4,1,1,filp);
         fwrite(idata+D-3,1,1,filp);
         fwrite(idata+D-2,1,1,filp);
         fwrite(idata+D-1,1,1,filp);
       }
    }

    fclose(filp); filp=NULL;
  }
}

/*========================== mustwritecal32================================*/

/*h#f*/ void mustwrited()
/*h# Write a signal to a file.
  h# format.  This format consists of an ascii header which defines timing,
  h# calibration factors, etc.  and a binary data portion. For the binary
  h# data portion, the data is written as double precision floating point numbers.  */

{ char           S[KSTR];
  SignalP        s;
  DoubleP        t;
  CharP          tp;
  ListP          Keys,LS;                          /*keys*/
  MessageP       cc;                               /*keys*/
  char           S1[KSTR],S2[KSTR];                /*keys*/
  int            ifkeys;                           /*keys*/
  double         r,rmax,rmin,kmax,kmin;
  double         cal0,cal1;
  int            ntag;
  Long           i;
  char           form[20];
  char          *idata;
  double         datad;
  
  if (AssertStack(2,dostr,dosignal,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL)) StackError("signal","mustwrited");
  
  get(&s);    pop(); /*h#i(signal:s)*/
  get(fname); pop(); /*h#i(string:fname)File name*/

  ifkeys = 0;                                      /*keys*/
  if (!AssertItem(0,1,dooary,NL,NL,NL,NL)){        /*keys*/
    ifkeys = 1;                                    /*keys*/
    get(&Keys); pop(); /*h#i(list:L)*/             /*keys*/
  }                                                /*keys*/

  if((filp=fopen(fname,"wb"))==NULL){
     sprintf("Unable to open file (%s)\n",fname);
     printa(S);
  }
  else{
    t = s->data;
    strcpy(tagparse,s->tag);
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

    fprintf(filp,"dtype\t=\tfp\n");
    fprintf(filp,"nbytes\t=\t8\n");
    fprintf(filp,"np\t=\t%ld\n",s->np);
    fprintf(filp,"t1\t=\t%.15le\n",s->t1);
    fprintf(filp,"dt\t=\t%.15le\n",s->dt);
    fprintf(filp,"P0\t=\t%.15le\n",0.0);
    fprintf(filp,"P1\t=\t%.15le\n",1.0);
    fprintf(filp,"I0\t=\t%.15le\n",0.0);
    fprintf(filp,"I1\t=\t%.15le\n",1.0);

    if(ifkeys){                                    /*keys*/
      if(Keys->d != NULL)                          /*keys*/
      do{                                          /*keys*/
         LS = (struct list *)Keys->d;              /*keys*/
         if (LS->c!=NULL){                         /*keys*/
            cc = LS->c;                            /*keys*/
                                                   /*keys*/
            (cc->exc)(cc,LS->d,NULL);              /*keys*/
            get(S1); pop();                        /*keys*/
            LS=LS->n;                              /*keys*/
            cc=LS->c;                              /*keys*/
            (cc->exc)(cc,LS->d,NULL);              /*keys*/
            get(S2); pop();                        /*keys*/
            fprintf(filp,"%s\t=\t%s\n",S1,S2);     /*keys*/
         }                                         /*keys*/
         Keys = Keys->n;                           /*keys*/
      } while(Keys!=NULL);                         /*keys*/
    }                                              /*keys*/

    for (i=0; i<ntag;i++) fprintf(filp,"#tag%ld\t=\t\"%s\"\n",i,tagfield[i]);
    fprintf(filp,"end-of-header\n");

    t = s->data;

    if(ifswab){
       for (i=0; i<s->np; i++){
         datad = *t++;
         swab8(&datad);
         fwrite(&datad,8,1,filp);
       }
    }
    else{
       for (i=0; i<s->np; i++){
         datad = *t++;
         fwrite(&datad,8,1,filp);
       }
    }

    fclose(filp); filp=NULL;
  }
}

/*h#f*/ void mustwritef()
/*h# Write a signal to a file.
  h# format.  This format consists of an ascii header which defines timing,
  h# calibration factors, etc.  and a binary data portion. For the binary
  h# data portion, the data is written as floating point numbers.  */

{ char           S[KSTR];
  SignalP        s;
  DoubleP        t;
  CharP          tp;
  ListP          Keys,LS;                          /*keys*/
  MessageP       cc;                               /*keys*/
  char           S1[KSTR],S2[KSTR];                /*keys*/
  int            ifkeys;                           /*keys*/
  double         r,rmax,rmin,kmax,kmin;
  double         cal0,cal1;
  int            ntag;
  Long           i;
  char           form[20];
  char          *idata;
  float          dataf;
  
  if (AssertStack(2,dostr,dosignal,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL)) StackError("signal","mustwritef");
  
  get(&s);    pop(); /*h#i(signal:s)*/
  get(fname); pop(); /*h#i(string:fname)File name*/

  ifkeys = 0;                                      /*keys*/
  if (!AssertItem(0,1,dooary,NL,NL,NL,NL)){        /*keys*/
    ifkeys = 1;                                    /*keys*/
    get(&Keys); pop(); /*h#i(list:L)*/             /*keys*/
  }                                                /*keys*/

  if((filp=fopen(fname,"wb"))==NULL){
     sprintf(S,"Unable to open file (%s)\n",fname);
     printa(S);
  }
  else{
    t = s->data;
    strcpy(tagparse,s->tag);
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

    fprintf(filp,"dtype\t=\tfp\n");
    fprintf(filp,"nbytes\t=\t4\n");
    fprintf(filp,"np\t=\t%ld\n",s->np);
    fprintf(filp,"t1\t=\t%.15le\n",s->t1);
    fprintf(filp,"dt\t=\t%.15le\n",s->dt);
    fprintf(filp,"P0\t=\t%.15le\n",0.0);
    fprintf(filp,"P1\t=\t%.15le\n",1.0);
    fprintf(filp,"I0\t=\t%.15le\n",0.0);
    fprintf(filp,"I1\t=\t%.15le\n",1.0);

    if(ifkeys){                                    /*keys*/
      if(Keys->d != NULL)                          /*keys*/
      do{                                          /*keys*/
         LS = (struct list *)Keys->d;              /*keys*/
         if (LS->c!=NULL){                         /*keys*/
            cc = LS->c;                            /*keys*/
                                                   /*keys*/
            (cc->exc)(cc,LS->d,NULL);              /*keys*/
            get(S1); pop();                        /*keys*/
            LS=LS->n;                              /*keys*/
            cc=LS->c;                              /*keys*/
            (cc->exc)(cc,LS->d,NULL);              /*keys*/
            get(S2); pop();                        /*keys*/
            fprintf(filp,"%s\t=\t%s\n",S1,S2);     /*keys*/
         }                                         /*keys*/
         Keys = Keys->n;                           /*keys*/
      } while(Keys!=NULL);                         /*keys*/
    }                                              /*keys*/

    for (i=0; i<ntag;i++) fprintf(filp,"#tag%ld\t=\t\"%s\"\n",i,tagfield[i]);
    fprintf(filp,"end-of-header\n");

    t = s->data;

    if(ifswab){
       for (i=0; i<s->np; i++){
         dataf = *t++;
         swab4(&dataf);
         fwrite(&dataf,4,1,filp);
       }
    }
    else{
       for (i=0; i<s->np; i++){
         dataf = *t++;
         fwrite(&dataf,4,1,filp);
       }
    }

    fclose(filp); filp=NULL;
  }
}

double poly(x,ncal,cal)
double x,*cal;
int    ncal;
{ double p;
  int    i;

  i = ncal-1;
  p = cal[i--];
  while(i>=0){
     p *= x;
     p += cal[i--];
  }
  return(p);
}

double ppoly(x,ncal,cal)
double x,*cal;
int    ncal;
{ double p;
  int    i;

  i = ncal-1;
  p = i*cal[i];
  i--;
  while(i>0){
     p *= x;
     p += i*cal[i];
     i--;
  }
  return(p);
}


short Counts(x,nbytes,ncal,cal)
double x,*cal;
int    nbytes,ncal;
{ double a1,a2;
  int    n;
  short  k;
  
  a1 = 200.0;
  a2 = 201.0;
  n  = 0;

  while(fabs(a2-a1)>0.01){
     a1  = a2;
     a2 -= (poly(a2,ncal,cal)-x)/ppoly(a2,ncal,cal);
     n++;
     if(n>100){
        printf("Unable to determine original counts in newedits.\n");
        dostop(); return(0); 
     }
  }
  k = nint(a2);
  if(nbytes==1){
          if(k>255) k = 255;
  }
  return(k);
}

char *getFname(s)
char *s;
{ char *np;
  int  i;

  i = strlen(s);
  np = s+i-1;

  while((*np!='/')&&(np>s)) np--;
  if(*np == '/') np++;
  return(np);
}

/*h#f*/ void newedits()
/*h# This command is waiting for further documentation.*/
{ SignalP x,y;
  char    fname[KSTR],fnamein[KSTR],fename[KSTR],cmd[KSTR],card[KSTR];
  double  *xp,*yp,time,time0,del;
  Long    i,n,ncal;
  Long    it1,itime;
  short   xc1,yc1,xcounts,ycounts;
  FILE    *fe,*fout;

  if (AssertStack(3,dostr,dosignal,dosignal,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL)) StackError("signal","newedits");

  get(&y);      pop(); /*h#i(signal:y)*/
  get(&x);      pop(); /*h#i(signal:x)*/
  get(fnamein); pop(); /*h#i(string:fnamein)*/

  if(LocalEdits) strcpy(fname,getFname(fnamein));
  else           strcpy(fname,fnamein);

  fe = fout = NULL;

  strcpy(fename,getFname(fname));
  strcat(fename,".e");
  if(!LocalEdits){
     sprintf(cmd,"rcp %s.e .",fname);
     system(cmd);
  }
  LocalEdits = 1;
  fe=fopen(fename,"rb");
  if(fe!=NULL) fgets(card,KSTR,fe);

  strcat(fname,".tmp");
  if((fout=fopen(getFname(fname),"wb"))==NULL){
     printf("Unable to create edits file (%s).\n",fname);
     dostop(); return;
  }

  strcat(fnamein,"\n");
  fputs(fnamein,fout);

  if((x->t1)!=(y->t1)){
     printf("Incompatible start times for edit signals.\n");
     printf("t1(x) = %le, t1(y) = %le\n",x->t1,y->t1);
     dostop(); return;
  }

  if((x->dt)!=(y->dt)){
     printf("Incompatible delta times for edit signals.\n");
     printf("dt(x) = %le, dt(y) = %le\n",x->dt,y->dt);
     dostop(); return;
  }

  n = min(x->np,y->np);

  xp    = x->data;
  yp    = y->data;
  time0 = x->t1;
  del   = x->dt;

  it1 = 999999999;
  if(fe!=NULL){
     fread(&it1,4,1,fe);
     fread(&yc1,2,1,fe);
     fread(&xc1,2,1,fe);
     for(i=0; i<n; i++){
        time = time0 + i*del;
        if(*xp != *yp){
           itime   = nint((time - x->t1)/x->dt) + x->offset;
           xcounts = Counts(*xp,x->nbytes,x->ncal,x->cal);
           ycounts = Counts(*yp,y->nbytes,y->ncal,y->cal);
           while(itime>it1){
              fwrite(&it1,4,1,fout);
              fwrite(&yc1,2,1,fout);
              fwrite(&xc1,2,1,fout);
              it1 = 999999999;
              if(!feof(fe)){
                 fread(&it1,4,1,fe);
                 fread(&yc1,2,1,fe);
                 fread(&xc1,2,1,fe);
              }
           }
           if(itime==it1){
              fwrite(&itime  ,4,1,fout);
              fwrite(&ycounts,2,1,fout);
              fwrite(&xc1    ,2,1,fout);
              it1 = 999999999;
              fread(&it1,4,1,fe);
              fread(&yc1,2,1,fe);
              fread(&xc1,2,1,fe);
           }
           else{
              fwrite(&itime  ,4,1,fout);
              fwrite(&ycounts,2,1,fout);
              fwrite(&xcounts,2,1,fout);
           }
        }
        xp++;
        yp++;
     }
  }
  else{
     for(i=0; i<n; i++){
        time = time0 + i*del;
        if(*xp != *yp){
           itime   = nint((time - x->t1)/x->dt) + x->offset;
           xcounts = Counts(*xp,x->nbytes,x->ncal,x->cal);
           ycounts = Counts(*yp,y->nbytes,y->ncal,y->cal);
           fwrite(&itime  ,4,1,fout);
           fwrite(&ycounts,2,1,fout);
           fwrite(&xcounts,2,1,fout);
        }
        xp++;
        yp++;
     }
  }
  if(it1!=999999999){
     while(!feof(fe)){
        fwrite(&it1,4,1,fout);
        fwrite(&yc1,2,1,fout);
        fwrite(&xc1,2,1,fout);
        fread(&it1,4,1,fe);
        fread(&yc1,2,1,fe);
        fread(&xc1,2,1,fe);
     }
  }
  strcpy(cmd,"mv ");
  strcat(cmd,getFname(fname));
  strcat(cmd," ");
  strcat(cmd,   getFname(fename)); 
  fclose(fe);   fe=NULL;
  fclose(fout); fout=NULL;
  system(cmd);
}
  

/*h#f*/ void ntagfields()
/*h# Return the number of tag fields currently set in a signal.*/
{ SignalP s;
  CharP sp;
  char  c[2],ss[KSTR];
  Long  i;
  
  get(&s); pop(); /*h#i(signal:s)*/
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
  Resultpi(doint,&i); /*h#o(int:n)Number of tag fields*/
}

/*h#f*/ void osc()
/*h# Single degree of freedom damped oscillator, suitable for a relative
  h# response spectrum calculation.  If more response points are requested
  h# than are available in the input time history, a residual response is
  h# calculated. This is accomplished by forcing the oscillator with a
  h# constant (dc) input level.
  h# 
  h# The dc input level is not automatically set to zero. It is set equal
  h# to the average of the last "nri" points of the input time history. If
  h# "nri" is entered as zero, then the dc input level is set to 0.0.*/

{ SignalP si,sr;
  DoubleP ti,tr;
  double  fn,Q;
  double  xstart,xi,w,dt,a,b,x0,x1;
  double  p0,p1,q1,q2,r1,r2,r;
  Long    i,ni,nr,nri;

  if (AssertStack(6,doreal,doreal,doint,doint,dosignal,dosignal,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL))
     StackError("signal","osc");

  get(&sr);  pop(); /*h#i(signal:sr) Signal to receive the response      */
  get(&si);  pop(); /*h#i(signal:si) Input time history                  */
  get(&nri); pop(); /*h#i(int:nri)   # points to average to determine dc.*/
  get(&nr);  pop(); /*h#i(int:nr)    # points desired in the response.   */
  get(&Q);   pop(); /*h#i(double:Q)  Quality factor (damping)            */
  get(&fn);  pop(); /*h#i(double:fn) Natural frequency of oscillator     */

  if (nr>sr->mp) nr=sr->mp;
  ni = si->np;
  dt = sr->dt = si->dt;
  sr->t1 = si->t1;
  sr->np = nr;
  if ((sr->np)>(sr->mp)) sr->np = sr->mp;
  ti    = si->data;
  tr    = sr->data;

  w  = pi2*fn;
  if (Q>0){
     a  = sqrt(4.0*Q*Q-1);
     p0 = w*dt/Q;
     b  = a*p0/2.0;
     p1 = p0*exp(-p0/2.0)*(((2.0*Q*Q-1.0)*sin(b)/a)-cos(b));
     q1 = 2.0*exp(-p0/2.0)*cos(b);
     q2 = -exp(-p0);
  }
  else{
     p0 = 0.0;
     p1 = sin(w*dt)*w*dt;
     q1 = cos(w*dt)*2.0;
     q2 = -1.0;
  }
  xstart = *ti;
  x0     = 0.0;
  r1 = r2 = 0.0;
  for (i=0; i<ni; i++){
     x1      = x0;
     x0      = *(ti+i)-xstart;
     r       = p0*x0 + p1*x1 + q1*r1 + q2*r2;
     r2      = r1;
     r1      = r ;
     *(tr+i) = r;
  }
  xi = avg(nri,x1,si);
  for (i=ni; i<nr; i++){
     r       = p0*xi + p1*xi + q1*r1 + q2*r2;
     r2      = r1;
     r1      = r ;
     *(tr+i) = r;
  }
  Result(dosignal,sr); /*h#=(signal:sr)*/
}

/*h#f*/ void oscf()
/*h# Single degree of freedom damped oscillator. The natural frequency of
  h# the oscillator is provided in a signal of the same length as the input
  h# time history. This implements a variable frequency oscillator. */
{ SignalP si,sr,sf;
  DoubleP ti,tr,tf;
  double  fn,Q;
  double  xstart,xi,w,dt,a,b,x0,x1;
  double  p0,p1,q1,q2,r1,r2,r;
  Long    i,ni;

  if (AssertStack(4,doreal,dosignal,dosignal,dosignal,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL))
     StackError("signal","oscf");

  get(&si);  pop(); /*h#i(signal:si) Input time history                                 */
  get(&sr);  pop(); /*h#i(signal:sr) Signal to receive the response (same length as si) */
  get(&sf);  pop(); /*h#i(signal:sf) Frequency (same length as si)                      */
  get(&Q);   pop(); /*h#i(double:Q)  Quality factor (damping)                           */

  ni = si->np;
  dt = sr->dt = si->dt;
  sr->t1 = si->t1;
  sr->np = ni;
  ti    = si->data;
  tr    = sr->data;
  tf    = sf->data;

  xstart = *ti;
  x0     = 0.0;
  r1 = r2 = 0.0;
  for (i=0; i<ni; i++){

     fn = *(tf+i);
     w  = pi2*fn;
     if (Q>0){
        a  = sqrt(4.0*Q*Q-1);
        p0 = w*dt/Q;
        b  = a*p0/2.0;
        p1 = p0*exp(-p0/2.0)*(((2.0*Q*Q-1.0)*sin(b)/a)-cos(b));
        q1 = 2.0*exp(-p0/2.0)*cos(b);
        q2 = -exp(-p0);
     }
     else{
        p0 = 0.0;
        p1 = sin(w*dt)*w*dt;
        q1 = cos(w*dt)*2.0;
        q2 = -1.0;
     }

     x1      = x0;
     x0      = *(ti+i)-xstart;
     r       = p0*x0 + p1*x1 + q1*r1 + q2*r2;
     r2      = r1;
     r1      = r ;
     *(tr+i) = r;
  }
  Result(dosignal,sr); /*h#=(signal:sr)*/
}

/*h#f*/ void oscd()
/*h#Single degree of freedom damped oscillator - relative displacement
  h#response to an acceleration base input.
  h#If more response points are requested
  h#than are available in the input time history, a residual response is
  h#calculated. This is accomplished by forcing the oscillator with a
  h#constant (dc) input level.
  h#
  h#The dc input level is not automatically set to zero. It is set equal
  h#to the average of the last "nri" points of the input time history. If
  h#"nri" is entered as zero, then the dc input level is set to 0.0.*/
{ SignalP si,sr;
  DoubleP ti,tr;
  double  wn,fn,Q,zeta;
  double  xstart,xi,w,dt,a,b,x0,x1;
  double  p0,p1,q1,q2,r1,r2,r;
  double  a0,b1,b2;
  Long     i,ni,nr,nri;

  if (AssertStack(6,doreal,doreal,doint,doint,dosignal,dosignal,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL))
     StackError("signal","oscd");

  get(&sr);  pop(); /*h#i(signal:sr) Signal to receive the response      */
  get(&si);  pop(); /*h#i(signal:si) Input time history                  */
  get(&nri); pop(); /*h#i(int:nri)   # points to average to determine dc.*/
  get(&nr);  pop(); /*h#i(int:nr)    # points desired in the response.   */
  get(&Q);   pop(); /*h#i(double:Q)  Quality factor (damping)            */
  get(&fn);  pop(); /*h#i(double:fn) Natural frequency of oscillator     */

  if (nr>sr->mp) nr=sr->mp;
  ni = si->np;
  dt = sr->dt = si->dt;
  sr->t1 = si->t1;
  sr->np = nr;
  if ((sr->np)>(sr->mp)) sr->np = sr->mp;
  ti    = si->data;
  tr    = sr->data;

  wn   = pi2*fn;

  if (Q>0.0){
    zeta = 1./(2.0*Q);
    b1   = 2.0*exp(-wn*zeta*dt)*cos(wn*dt*sqrt(1-(zeta*zeta)));
    b2   = -exp(-2.0*wn*zeta*dt);
    a0   = (1.0-b1-b2)/(wn*wn);
  }
  else{
     b1  = 0.0;
     b2  = 0.0;
     a0  = 1.0/(wn*wn);
  }

  xstart  = *ti;
  x0      = 0.0;
  r1 = r2 = 0.0;
  for (i=0; i<ni; i++){
     x0      = *(ti+i)-xstart;
     r       = a0*x0 + b1*r1 + b2*r2;
     r2      = r1;
     r1      = r ;
     *(tr+i) = r;
  }
  xi = avg(nri,x1,si);
  for (i=ni; i<nr; i++){
     r       = a0*xi + b1*r1 + b2*r2;
     r2      = r1;
     r1      = r ;
     *(tr+i) = r;
  }
  Result(dosignal,sr); /*h#=(signal:sr)*/
}

/*h#f*/ void probdist()
/*h# For a given number of bins (npd) and an input signal (s1), calculate
  h# the probability distribution function. The input (s1) is assumed to
  h# have been already sorted.*/

{ SignalP s1,s2;
  DoubleP t1,t2;
  double  a,b,rn,dp,ymin,ymax,yn,dy;
  Long    i,k,n,npd;
  
  if (AssertStack(3,doint,dosignal,dosignal,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL)) StackError("signal","probdist");
  
  get(&s2);  pop(); /*h#i(signal:s2)Workspace to receive the distribution.*/
  get(&s1);  pop(); /*h#i(signal:s1)Input data already sorted.*/
  get(&npd); pop(); /*h#i(int:npd)Number of points in the distribution function.*/
  
  t1 = s1->data;
  t2 = s2->data;
  n  = s1->np;
  dp = 1./(n-1);
  ymin = *t1;
  ymax = *(t1+n-1);
  dy   = (ymax-ymin)/(npd-1);
  
  s2->t1 = ymin;
  s2->dt = dy;
  s2->np = npd;
  yn     = ymin;
  
  *t2 = 0.0; t2++;
  t1++;
  
  k = 0;
  for (i=2; i<npd; i++){
    yn += dy;
    while ((*t1)<yn){ t1++; k++; }
    a = yn-(*(t1-1));
    b = (*t1)-(*(t1-1));
    *t2 = (k+(a/b))*dp; t2++; 
  }
  *t2 = 1.0;
  Result(dosignal,s2); /*h#=(signal:s2)*/
}

/*h#f*/ void putheader()
/*h# Set values in a signal header.*/
{ SignalP s;
  
  get(&s); pop();
  
  get(&(s->np  )); pop(); /*h#i(int:np)Current number of data values.*/
  get(&(s->t1  )); pop(); /*h#i(real:t1)Starting time*/
  get(&(s->dt  )); pop(); /*h#i(real:dt)Delta t = 1/sampling rate*/
  get(&(s->type)); pop(); /*h#i(int:type) 0: real  1: complex*/

  if((s->np)>(s->mp)) s->np = s->mp;

  Result(dosignal,s); /*h#=(signal:s)*/
}

/*h#f*/ void quant()
/*h# Read or set the quantization level of a signal. This is the quantity
  h# represented by a change of one bit level. The signal is assumed to
  h# have a linear cal, and so will be equal to the first order calibration
  h# factor (e.g. P1). This value can later be used by "fuzz" and is useful
  h# for smoothing the calculation of a probability density function.*/

{ SignalP s;
  double q;
  
  if (storing) {
    if (AssertStack(2,doreal,dosignal,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL)) StackError("signal","quant");
    get(&s); pop();              /*h#iA2b1(signal:s)*/
    get(&q); pop();              /*h#iA1(real:q)Quantization level*/
    s->quant = q;
    storing  = 0;
    Resultpr(doreal,&q); pop();
  }
  else {
    get(&s); pop();
    q = s->quant;
    Resultpr(doreal,&q);         /*h#ob1(real:q)Quantization level*/
  }
}

/*h#f*/ void t1skew()
/*h# This command is waiting for further documentation.*/
{ SignalP s;
  double q;
  
  if (storing) {
    if (AssertStack(2,doreal,dosignal,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL)) StackError("signal","t1skew");
    get(&s); pop(); /*h#iA2(signal:s)*/
    get(&q); pop(); /*h#iA1(real:q)*/
    s->t1skew = q;
    storing   = 0;
  }
  else {
    get(&s); pop(); /*h#ib1(signal:s)*/
    q = s->t1skew;
    push(doreal,&q); /*h#ob1(real:q)*/
  }
  Result(doreal,&q);
}

/*h#f*/ void rangemax()
/*h# Obtain the max value of a signal located within a rectangle defined by
  h# xl, xh, yl, and yh. If no value is located within the rectangle, then
  h# a large negative value is returned. This function is designed to be
  h# used for auto-scaling.  */
{ SignalP s;
  DoubleP t;
  double xl,xh,yl,yh,xmax;
  Long i,i1,i2;
  
  if (AssertStack(5,doreal,doreal,doreal,doreal,dosignal,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL)) StackError("signal","rangemax");
  
  get(&s);  pop(); /*h#i(signal:s)*/
  get(&yh); pop(); /*h#i(real:yh)Max y-value*/
  get(&yl); pop(); /*h#i(real:yl)Min y-value*/
  get(&xh); pop(); /*h#i(real:xh)Max x-value*/
  get(&xl); pop(); /*h#i(real:xl)Min x-value*/
  
  if (xl==xh){
    i1 = 0;
    i2 = s->np-1;
  }
  else{
    i1 = (xl-(s->t1))/(s->dt); if (i1<0) i1=0; if (i1>s->np) i1 = s->np-1;
    i2 = (xh-(s->t1))/(s->dt); if (i2<0) i1=0; if (i2>s->np) i2 = s->np-1;
  }
  if (yl==yh){
    yl = BIG;
    yh = -BIG;
  }
  
  t = s->data+i1;
  
  xmax = -BIG;
  for (i=i1; i<=i2; i++) {
    if ((yl< *t)&&(*t<yh)) if (*t>xmax) xmax = *t;
    t++;
  }
  Resultpr(doreal,&xmax); /*h#o(real:rmax)Max value within the rectangle*/
}

/*h#f*/ void rangemin()
/*h# Obtain the min value of a signal located within a rectangle defined by
  h# xl, xh, yl, and yh. If no value is located within the rectangle, then
  h# a large positive value is returned. This function is designed to be
  h# used for auto-scaling.  */
{ SignalP s;
  DoubleP t;
  double xl,xh,yl,yh,xmin;
  Long i,i1,i2;
  
  if (AssertStack(5,doreal,doreal,doreal,doreal,dosignal,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL)) StackError("signal","rangemin");
  
  get(&s);  pop(); /*h#i(signal:s)*/
  get(&yh); pop(); /*h#i(real:yh)Max y-value*/
  get(&yl); pop(); /*h#i(real:yl)Min y-value*/
  get(&xh); pop(); /*h#i(real:xh)Max x-value*/
  get(&xl); pop(); /*h#i(real:xl)Min x-value*/
  
  if (xl==xh){
    i1 = 0;
    i2 = s->np-1;
  }
  else{
    i1 = (xl-(s->t1))/(s->dt); if (i1<0) i1=0; if (i1>s->np) i1 = s->np-1;
    i2 = (xh-(s->t1))/(s->dt); if (i2<0) i1=0; if (i2>s->np) i2 = s->np-1;
  }
  if (yl==yh){
    yl = BIG;
    yh = -BIG;
  }
  
  t = s->data+i1;
  
  xmin = BIG;
  for (i=i1; i<=i2; i++) {
    if ((yl< *t)&&(*t<yh)) if (*t<xmin) xmin = *t;
    t++;
  }
  Resultpr(doreal,&xmin); /*h#o(real:rmin)Min value within the rectangle*/
}

/*###*/ void realfft(data,n,isign)
     DoubleP data;
     Long n,isign;
{ Long i,i1,i2,i3,i4,n2p3;
  double c1=0.5,c2,h1r,h1i,h2r,h2i,rn;
  double wr,wi,wpr,wpi,wtemp,theta;
  
  theta = pi/(double) n;
  if (isign==1) {
    c2 = -0.5;
    four1(data,n,1);
  } else {
    c2    = 0.5;
    theta = -theta;
  }
  wtemp = sin(0.5*theta);
  wpr   = -2.0*sq(wtemp);
  wpi   = sin(theta);
  wr    = 1.0+wpr;
  wi    = wpi;
  n2p3  = 2*n+3;
  for (i=2; i<=n/2; i++) {
    i4  = 1+(i3=n2p3-(i2=1+(i1=i+i-1)));
    h1r =  c1*(*(data+i1)+*(data+i3));
    h1i =  c1*(*(data+i2)-*(data+i4));
    h2r = -c2*(*(data+i2)+*(data+i4));
    h2i =  c2*(*(data+i1)-*(data+i3));
    *(data+i1) =  h1r+wr*h2r-wi*h2i;
    *(data+i2) =  h1i+wr*h2i+wi*h2r;
    *(data+i3) =  h1r-wr*h2r+wi*h2i;
    *(data+i4) = -h1i+wr*h2i+wi*h2r;
    wr = (wtemp=wr)*wpr-wi*wpi+wr;
    wi = wi*wpr+wtemp*wpi+wi;
  }
  if (isign == 1) {
    *(data+1) = (h1r= *(data+1))+ *(data+2);
    *(data+2) =  h1r- *(data+2);
  } else {
    *(data+1) = c1*((h1r= *(data+1))+ *(data+2));
    *(data+2) = c1*( h1r- *(data+2));
    four1(data,n,-1);
  }
  rn = 2.*n;
  if (isign==1) for (i=1; i<=(2*n); i++) *(data+i) /= rn;
  else          for (i=1; i<=(2*n); i++) *(data+i) *= 2.;
}

/*###*/ void rectangular()
{ pop(); }

/*h#f*/ void rosc()
/*h# This oscillator returns the difference between the input and the
  h# response, suitable for a relative response spectrum calculation.  If
  h# more response points are requested than are available in the input
  h# time history, a residual response is calculated. This is accomplished
  h# by forcing the oscillator with a constant (dc) input level.
  h#
  h# The dc input level is not automatically set to zero. It is set equal
  h# to the average of the last "nri" points of the input time history. If
  h# "nri" is entered as zero, then the dc input level is set to 0.0.*/

{ SignalP si,sr;
  DoubleP ti,tr;
  double  fn,Q;
  double  xstart,xi,w,dt,a,b,x0,x1;
  double  p0,p1,q1,q2,r1,r2,r;
  Long    i,ni,nr,nri;

  if (AssertStack(6,doreal,doreal,doint,doint,dosignal,dosignal,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL))
     StackError("signal","rosc");

  get(&sr);  pop(); /*h#i(signal:sr) Signal to receive the response      */
  get(&si);  pop(); /*h#i(signal:si) Input time history                  */
  get(&nri); pop(); /*h#i(int:nri)   # points to average to determine dc.*/
  get(&nr);  pop(); /*h#i(int:nr)    # points desired in the response.   */
  get(&Q);   pop(); /*h#i(double:Q)  Quality factor (damping)            */
  get(&fn);  pop(); /*h#i(double:fn) Natural frequency of oscillator     */

  if (nr>sr->mp) nr=sr->mp;
  ni = si->np;
  dt = sr->dt = si->dt;
  sr->t1 = si->t1;
  sr->np = nr;
  if ((sr->np)>(sr->mp)) sr->np = sr->mp;
  ti    = si->data;
  tr    = sr->data;

  w  = pi2*fn;
  if (Q>0.0){
     a  = sqrt(4.*Q*Q-1.);
     p0 = w*dt/Q;
     b  = a*p0/2.;
     p1 = p0*exp(-p0/2.)*(((2.*Q*Q-1.)*sin(b)/a)-cos(b));
     q1 = 2.0*exp(-p0/2.0)*cos(b);
     q2 = -exp(-p0);
  }
  else{
     p0 = 0.0;
     p1 = sin(w*dt)*w*dt;
     q1 = cos(w*dt)*2.0;
     q2 = -1.0;
  }
  xstart  = *ti;
  x0      = 0.0;
  r1 = r2 = 0.0;
  for (i=0; i<ni; i++){
     x1      = x0;
     x0      = *(ti+i)-xstart;
     r       = (p0*x0) + (p1*x1) + (q1*r1) + (q2*r2);
     r2      = r1;
     r1      = r ;
     *(tr+i) = r-x0;
  }
  xi = avg(nri,x1,si);
  for (i=ni; i<nr; i++){
     r       = (p0*xi) + (p1*xi) + (q1*r1) + (q2*r2);
     r2      = r1;
     r1      = r ;
     *(tr+i) = r-xi;
  }
  Result(dosignal,sr); /*h#=(signal:sr)*/
}

/*h#f*/ void sbitread()
/*h# This command is waiting for further documentation.*/
{ SignalP s;
  DoubleP t;
  double  dt,tr,t1,r,rr,rtim,rte,tadj;
  double   cal[6];
  Long     np,npold;
  Long     tim;
  int      j,te,failure;
  Long     i,neg,data,nte;
  Long     i1,mask,ibit,bitmask;
  unsigned int sl,sf,si;
  unsigned char ncal,typ,nbytes,nshift,Signed;
  char st[KSTR];
  
  si = sizeof(j);
  sl = sizeof(np);
  sf = sizeof(dt);
  
  if (AssertStack(3,dostr,dosignal,doint,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL)) StackError("signal","sbread");
  
  get(&ibit); pop(); /*h#i(int:ibit)*/
  get(&s);    pop(); /*h#i(signal:s)*/
  get(fname); pop(); /*h#i(string:fname)*/
  
  bitmask = 1<<(ibit-1);
  if ((filp=fopen(fname,"rb"))==NULL){
    sprintf(st,"Unable to open \"%s\"\n",fname);
    printa(st);
    dostop(); return;
  }
  else{
    t = s->data;
    fread(&typ   , 1,1,filp);
    if (typ>100) {
      sprintf(st,"\"%s\" is not a binary data file. typ = %d\n",fname,ncal);
      printa(st);
      dostop(); return;
    }
    fread(&nbytes, 1,1,filp);
    if ((nbytes>4)||(nbytes<1)) {
      sprintf(st,"\"%s\" is not a binary data file. nbytes = %d\n",fname,nbytes);
      printa(st);
      dostop(); return;
    }
    fread(&ncal  , 1,1,filp);
    if ((ncal>6)||(ncal<2)) {
      sprintf(st,"\"%s\" is not a binary data file. ncal = %d\n",fname,ncal);
      printa(st);
      dostop(); return;
    }
    fread(&np    ,sl,1,filp); npold = np;
    fread(&nte   ,sl,1,filp);
    fread(&dt    ,sf,1,filp);
    fread(&t1    ,sf,1,filp);
    
    
    for(i=0; i<6; i++){
      fread(&cal[i],sf,1,filp);
    }
    fread(s->tag,KSTR,1,filp);
    nshift  = 32-(8*nbytes);
    Signed  = typ&2;
    s->type = typ&1;
    s->dt   = dt;
    s->t1   = t1;
    s->np   = np;
    
    mask = 0;
    if (Signed){
      mask=255;
      for (i=1; i<nbytes; i++) mask = (mask<<8)|255;
    }
    
    if (test(0,doreal)){
      get(&tr); pop();
      s->t1 = t1-tr;
    }
    
    over(); over();

    if (geti1i2(&i1,&np,&(s->t1),s->dt,s->mp)){     /*h#i(real|int:t1|i1)Starting time -or- index*/
                                                    /*h#i(real|int:t2|i2)End time -or- length*/
      if (i1>=npold){
	sprintf(st,"Can not locate starting point in file %s\n",fname);
	printa(st);
	dostop(); return;
      }
      if (i1+np>npold) np=npold-i1;
      t1 = s->t1;
      if (nte>0){
	tadj = 0.0;
	for(i=0; i<nte; i++){
	  fread(&tim,sl,1,filp);
	  fread(&te ,si,1,filp);
	  rtim = (tim/1000.0)-tr;
	  rte  = te /1000.0;
	  if (t1>rtim) tadj=rte;
	}
	i1 -= (tadj/dt);
	if (i1<0) i1=0;
      }
      s->np = np;
      failure = fseek(filp,i1*nbytes,1);
      if (!failure) for (i=0; i<np; i++){
	fread(&data,nbytes,1,filp);
	data >>= nshift;   
	if (Signed) data &= mask;
	
	data &= bitmask;
	data >>= ibit-1;
	*t++ = (double)data;
      }
      else{
	sprintf(st,"Can not locate starting point in file %s\n",fname);
	printa(st);
	dostop(); return;
      }
    }
    fclose(filp); filp=NULL;
    drop(); drop();
  }
  Result(dosignal,s); /*h#=(signal:s)*/
}

/*h#f*/ void sfunctionwin()
/*h# A "window" is moved across a signal at constant steps of time. The
  h# windows are potentially overlapping. At each time, the segment of data
  h# within the window is extracted and a function is applied to the
  h# segment.  The function must be one which takes a signal as input and
  h# returns a real value. The real value is then included in s2.
  h# 
  h# Example: { mean } 1. .1 x y functionwin
  h#          implements a moving average filter in which averages are
  h#          calculated over 1 second windows every tenth of a second.*/

{ SignalP s1,s2,s3;
  MessageP c;
  DoubleP t1,t2,t3;
  DoubleP T1,T2,T3;
  double  x1,x2,x3,y,d1,d2,d3;
  double  step,size;
  Long   i,j,np,n1,n2,n3,nstep;
  ppointer d;
  
  if (AssertStack(4,doreal,doreal,dosignal,dosignal,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL)) StackError("signal","functionwin");
  
  get(&s2);   pop(); /*h#i(signal:s2)Receiving signal*/
  get(&s1);   pop(); /*h#i(signal:s1)Time history data*/
  get(&step); pop(); /*h#i(real:step)Delta time in the resulting signal*/
  get(&size); pop(); /*h#i(real:size)Size of the moving window*/
  
  c = (MessageP)(*spc(sp)); /*h#i(xlist:func)Function applied to each window*/
  d = spd(sp); pop();
  
  d1 = s1->dt;
  n1 = s1->np;
  x1 = s1->t1;

  i = .5 + (size/d1);  size = i*d1;
  i = .5 + (step/d1);  step = i*d1;
  
  d2 = step;
  x2 = x1 + (size-d1)/2.;
  
  n2 = 1 + ((n1*d1)-size)/step;
 
  if(n2>(s2->mp)){
    
    printm("Error with functionwin.");
    printm("Your signal is not large enough to receive all the data.");
    sprintf(card,"It requires %ld points.",n2);
    printm(card);
    push   (doreal,&size);
    push   (doreal,&step);
    push   (dosignal,s1);
    Resultp(dosignal,s2);
    dostop(); return;
  }
  
  d3 = d1;
  n3 = size/d3;
  x3 = 0.;
  
  nstep = 0.5 + (step/d1);

  d2 = nstep*d1;
  if(nstep==0) nstep=1;
  
  s3 = sgobject(n3);
  
  s3->type = 0;
  s3->dt   = d3;
  s3->t1   = x3;
  s3->np   = n3;
  
  t1    = s1->data;
  t2    = s2->data;
  t3    = s3->data;
  
  s2->type = s1->type;
  s2->dt   = d2;
  s2->t1   = x2;
  s2->np   = n2;

  for (i=0; i<n2; i++){
    T1 = t1 + (i*nstep);
    T3 = t3;
    for(j=0; j<n3; j++) *T3++ = *T1++;
    push(dosignal,s3);
    (c->exc)(c,d,NULL);
    get(&y); pop();
    *t2++ = y;
  }
  Result(dosignal,s2); /*h#=(signal:s2)*/
  free(s3);
}

/*###*  void sfunctionwin()
{ SignalP s1,s2,s3;
  MessageP c;
  DoubleP t1,t2,t3;
  DoubleP T1,T2,T3;
  double  x1,x2,x3,y,d1,d2,d3;
  double  step,size;
  Long   i,j,np,n1,n2,n3,nstep;
  ppointer d;
  
  if (AssertStack(4,doreal,doreal,dosignal,dosignal,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL)) StackError("signal","functionwin");
  
  get(&s2);   pop();
  get(&s1);   pop();
  get(&step); pop();
  get(&size); pop();
  
  c = (MessageP)(*spc(sp));
  d = spd(sp); pop();
  
  d1 = s1->dt;
  n1 = s1->np;
  x1 = s1->t1;
  
  d2 = step;
  x2 = x1 + (size/2.);
  
  n2 = ((n1*d1)-size)/step;
  
  if(n2>(s2->mp)){
    
    printm("Error with functionwin.");
    printm("Your signal is not large enough to receive all the data.");
    sprintf(card,"It requires %ld points.",n2);
    printm(card);
    push(doreal,&size);
    push(doreal,&step);
    push(dosignal,s1);
    Resultp(dosignal,s2);
    dostop(); return;
  }
  
  d3 = d1;
  n3 = size/d3;
  x3 = 0.;
  
  nstep = 0.5 + (step/d1);

  d2 = nstep*d1;
  if(nstep==0) nstep=1;
  
  s3 = sgobject(n3);
  
  s3->type = 0;
  s3->dt   = d3;
  s3->t1   = x3;
  s3->np   = n3;
  
  t1    = s1->data;
  t2    = s2->data;
  t3    = s3->data;
  
  s2->type = s1->type;
  s2->dt   = d2;
  s2->t1   = x2;
  s2->np   = n2;

  for (i=0; i<n2; i++){
    T1 = t1 + (i*nstep);
    T3 = t3;
    for(j=0; j<n3; j++) *T3++ = *T1++;
    push(dosignal,s3);
    (c->exc)(c,d,NULL);
    get(&y); pop();
    *t2++ = y;
  }
  Result(dosignal,s2);
  free(s3);
} */

/*h#f*/ void sfunctionx()
/*h# A function is applied to each "x" value of the signal. The result then
  h# replaces the "y" value. The function must be designed so that it
  h# accepts one real value and returns one real value.
  h#
  h# Example: { 10. * 2. + } x functionx  (a straight line)*/

{ SignalP  s;
  MessageP c;
  DoubleP  t;
  double   x1,x2,xi,y,dx;
  Long     i,np;
  ppointer d;
  
  if (AssertStack(2,doxary,dosignal,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL)) StackError("signal","functionx");
  
  get(&s); pop();            /*h#i(signal:s)   Time history data*/
  c = (MessageP)(*spc(sp));  /*h#i(xlist:func) The function*/
  d = spd(sp); pop();
  
  np = s->np;
  x1 = s->t1;
  dx = s->dt;
  
  t     = s->data;
  s->dt = dx;
  s->t1 = x1;
  s->np = np;
  xi = x1;
  for (i=0; i<np; i++){
    push(doreal,&xi);
    (c->exc)(c,d,NULL);
    get(t); pop();
    t++;
    xi += dx;
  }
  Result(dosignal,s); /*h#=(signal:s)*/
}

/*h#f*/ void sfunctionxy()
/*h# A function is applied to each "x" and "y" value of the signal. The
  h# result then replaces the "y" value. The function must be designed so
  h# that it accepts two real values and returns one real value.*/

{ SignalP s;
  MessageP c;
  ppointer d;
  DoubleP t;
  Long   i,np;
  double dx,ta,xi;
  
  if (AssertStack(2,doxary,dosignal,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL)) StackError("signal","functiony");
  
  get(&s); pop();           /*h#i(signal:s)   Time history data*/
  c = (MessageP)(*spc(sp)); /*h#i(xlist:func) The function*/
  d = spd(sp); pop();
  
  np = s->np;
  t  = s->data;
  dx = s->dt;
  ta = s->t1;
  
  xi = ta;
  if(s->type == 0){
     for (i=0; i<np; i++){
       push(doreal,&xi);
       push(doreal, t );
       (c->exc)(c,d,NULL);
       get(t); pop();
       t++;
       xi += dx;
     }
  }
  Result(dosignal,s); /*h#=(signal:s)*/
}

/*h#f*/ void sfunctiony()
/*h# A function is applied to each "y" value of the signal. The result
  h# then replaces the "y" value. The function must be designed so that it
  h# accepts one real value and returns one real value.
  h#
  h# Example: {sqrt} y functiony  (square root of each term in a signal)*/

{ SignalP s;
  MessageP c;
  ppointer d;
  DoubleP t;
  Long   i,np;
  
  if (AssertStack(2,doxary,dosignal,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL)) StackError("signal","functiony");
  
  get(&s); pop();           /*h#i(signal:s)   Time history data*/
  c = (MessageP)(*spc(sp)); /*h#i(xlist:func) The function*/
  d = spd(sp); pop();
  
  np = s->np;
  t  = s->data;
  
  if(s->type == 0){
     for (i=0; i<np; i++){
       push(doreal,t);
       (c->exc)(c,d,NULL);
       get(t); pop();
       t++;
     }
  }
  Result(dosignal,s); /*h#=(signal:s)*/
}

/*h#f*/ void sgnl()
/*h# This command is waiting for further documentation.*/
{ SignalP s;
  Long mp;
  
  get(&mp);   pop(); /*h#i(int:mp)*/
  s = sgobject(mp);
  Resultp(dosignal,s); /*h#o(signal:s)*/
}

int sortcompare(a,b)
     DoubleP a,b;
{ 
  if (*a<*b) return(-1);
  else if (*a>*b) return(1);
  else return(0);
}

/*h#f*/ void sgnlbuildcdf()
/*h# Build an empirical cumulative distribution function.*/
{ SignalP s;
  DoubleP dp;
  double  last,current;
  Long np,i;
 
  get(&s); pop(); /*h#i(signal:s)*/
 
  np   = s->np;

  if((np+1)>s->mp){
     printf("This signal needs to be one larger to hold the cdf.\n");
     dostop();
     return;
  }

  dp   = s->data;
  last = 0.0;
  for (i=0; i<np; i++){
     current = *dp;
     *dp++ = last;
     last += current;
  }
  *dp = last;
  dp = s->data;
  for (i=0; i<=np; i++){
     *dp /= last;
     dp++;
  }
  (s->np)++;
  Result(dosignal,s); /*h#=(signal:s)*/
}

/*###*/ void sgnlCompatible(a,b)
     SignalP a,b;
{ Long anp,bnp,atyp,btyp;
  double adt,bdt;
  
  atyp = a->type; btyp = b->type;
  adt  = a->dt;   bdt  = b->dt;
  anp  = a->np;   bnp  = b->np;
  
  if ((fabs(adt-bdt)>epsilon)||(anp!=bnp)||(atyp!=btyp)){
    push(dosignal,a);
    push(dosignal,b);
    printm("These signals are incompatible.");
    push(dosignal,a);
    Resultp(dosignal,b);
    dostop(); return;
  }
}

/*h#f*/ void sgnlContPhase()
/*h# Plots of phase are typically interrupted by discontinuities as
  h# the function goes "around the circle" - from 360 degrees to 0 degrees,
  h# or 2 pi to 0, or whatever. This command removes these discontinuities,
  h# allowing the phase to grow as large (positive or negative) as needed.
  h#
  h# It is assumed that the phase is input in radians. It is then returned
  h# in units of cycles.*/

{ SignalP s;
  DoubleP t;
  double  a1,a2,cycles;
  Long i,n;

  get(&s); /*h#i(signal:s)The phase (in radians)*/

  if(((s->type)&1) != 0){
     printm("To calculate continuous phase, you must start with") ;
     printm("a real-valued signal containing phase (in radians).");
     printm("Continuous phase is then returned in cycles.");
     dostop(); return;
  }

  pop();

  cycles = 0.0;

  t = s->data;
  n = s->np;

  a1 = (*t + pi2) / pi2;  
  *t = a1;
  t++;

  for(i=1; i<n; i++){
     a2 = (*t) / pi2;
     if(fabs(a2-a1) > .5){
        if(a2<a1) cycles += 1.0;
        else      cycles -= 1.0;
     }
     *t = cycles+a2;
     t++;
     a1 = a2;
  }
  Result(dosignal,s); /*h#=(signal:s)*/
}

/*h#f*/ void sgnlaccumulate()
/*h# Replace each element in a signal with its sum with the prior contents
/*h# of the signal. */
{ SignalP s;
  DoubleP data;
  double  rsum;
  long    i,n;

  get(&s); pop(); /*h#i(signal:s)*/
  
  n     = s->np;
  data  = s->data;

  rsum = 0.0;
  for (i=0; i<n; i++) rsum = data[i] += rsum;

  Result(dosignal,s); /*h#=(signal:s)*/
}
        
/*h#f*/ void sgnladd()
/*h# Add two signals, or a scalar to a signal*/
{ SignalP s1,s2;
  DoubleP t1,t2;
  Long    i,np;
  double  r;
  
  if (AssertItem(1,2,doreal,dosignal,NL,NL,NL)) StackError("signal","+");
  
  get(&s2); pop(); /*h#ia2b2(signal:s2)*/
  
  if (test(0,dosignal)){
    get(&s1); pop();      /*h#ia1(signal:s1)*/
    sgnlCompatible(s1,s2);

    np = s1->np;
    if (np>(s2->np)) np = s2->np;
    t2 = s2->data;
    t1 = s1->data;
    for (i=0; i<np; i++) *(t2+i) = (*(t2+i)) + (*(t1+i));

    Result(dosignal,s2); /*h#=a1(signal:s2)*/
  }
  else { 
    if (cnvreal(0,&r)){  /*h#ib1(real:r)Scalar to add to the signal.*/
      pop();
      np = s2->np;
      t2 = s2->data;
      for (i=0; i<np; i++)  *(t2+i) = *(t2+i) + r;
      Result(dosignal,s2); /*h#=b1(signal:s2)*/
    }
    else{
      printa("Unable to do this addition.\n");
      dostop(); return;
    }
  }
}

/*h#f*/ void sgnlamax()
/*h# Return the value of a signal whose absolute value is a maximum.
  h# The value is returned positive or negative with the sign unmodified.*/
{ SignalP s;
  DoubleP t;
  double  xmax;
  Long    np,i;
  
  get(&s); pop(); /*h#i(signal:s)*/
  
  np = s->np;
  t  = s->data;
  xmax = 0.0;
  for (i=0; i<np; i++) if (fabs(*(t+i))>fabs(xmax)) xmax = *(t+i);
  Resultpr(doreal,&xmax); /*h#o(real:xmax)The maximum*/
}

/*h#f*/ void sgnlamin()
/*h# Return the value of a signal whose absolute value is a minimum.
  h# The value is returned positive or negative with the sign unmodified.*/
{ SignalP s;
  DoubleP t;
  double  xmin;
  Long    np,i;
  
  get(&s); pop(); /*h#i(signal:s)*/
  
  np = s->np;
  t  = s->data;
  xmin = BIG;
  for (i=0; i<np; i++) if (fabs(*(t+i))<fabs(xmin)) xmin = *(t+i);
  Resultpr(doreal,&xmin); /*h#o(real:xmin)The minimum*/
}

/*h#f*/ void sgnlappend()
/*h# Concatenate two signals. The contents of the second signal are appended
  h# to the end of the first signal, with the timing (start time and sampling
  h# rate) ignored. If the second signal doesn't fit, then only enough points
  h# are appended to fill up the first signal.*/
{ SignalP s1,s2;
  DoubleP t1,t2;
  Long mp1,np1,np2,i;
  
  if (AssertStack(2,dosignal,dosignal,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL)) StackError("signal","append");
  
  get(&s2); pop(); /*h#i(signal:s2)*/
  get(&s1); pop(); /*h#i(signal:s1)*/
  
  np1 = s1->np;
  mp1 = s1->mp;
  np2 = s2->np;
  t1  = (s1->data)+np1;
  t2  = s2->data;
  
  if (np1+np2>mp1) np2 = mp1-np1;
  s1->np += np2;
  for (i=0; i<np2; i++) *t1++ = *t2++;
  Result(dosignal,s1); /*h#=(signal:s1)*/
}

/*h#f*/ void sgnlapsd()

/*h# Calculate the auto power spectral density of a signal.  The signal is
  h# divided up into <ns> segments. Calculated with the use of the FFT, if
  h# the segments are not even powers of two, then the segments are
  h# automatically padded and appropriately rescaled so that they are. Each
  h# segment is also automatically shifted to a mean of zero.  A data
  h# window is applied if this has been set to something other than
  h# rectangular (e.g. with "hanning" or "hamming"). If a data window is
  h# applied, then an additional <ns>-1 segments with a 50%% overlap are
  h# also analyzed. Optionally (if <npad> > 0), each segment can be zero
  h# padded, doubled in size each time. This results in additional
  h# interpolated PSD interpolated values being calculated.
  h#
  h# The signal <z> needs to be large enough to hold the final PSD,
  h# and the signal <y> needs to be the same size.*/

{ SignalP x ,y ,z;
  DoubleP xp,yp,zp,xxp;
  double  re,im,df;
  Long    ns,np,nstep,npad,nunew,npnew,i,j;
  double  rnp,factor,sum;
  int     windowing;
  
  if (AssertStack(5,doint,doint,dosignal,dosignal,dosignal,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL)) 
    StackError("signal","apsd");
  
  get(&z);       pop(); /*h#i(signal:z) Signal to hold the PSD result          */
  get(&y);       pop(); /*h#i(signal:y) A buffer for calculations              */
  get(&x);       pop(); /*h#i(signal:x) The input time history data            */
  get(&ns);      pop(); /*h#i(int:ns)   The number of segments (or averages)   */
  get(&npad);    pop(); /*h#i(int:npad) Number of times to double segment size */
  
  windowing = (window!=rectangular);
  
/*
  if (npad>0) npad=1;
*/
  np     = (x->np)/ns;
  rnp    = (double)np;
  nunew  = 1 + npad + (log(rnp-.5)/log(2.));
  npnew  = exp2(nunew);
  factor = sqrt((double)npnew/rnp);
  xp     = x->data;
  yp     = y->data;
  zp     = z->data;
  df     = 1./((x->dt)*npnew);
  
  if (windowing){
    ns    += ns-1;
    nstep  = np/2;
  }
  else nstep = np;
  
  for (i=0; i<npnew; i++) *(zp+i) = 0.0;
  for (i=0; i<ns; i++){
    xxp = xp + (i*nstep);
    sum=0.0;   
    for (j=0; j<np; j++) sum += *(xxp+j);
    sum /= rnp; 
    for (j=0; j<np; j++) *(yp+j) =  factor*(*(xxp+j)-sum);
    y->np = np;
    if (windowing) { push(dosignal,y); window(); }
    for (j=np; j<npnew; j++) *(yp+j) = 0.0;
    realfft(yp-1,npnew/2,1);
    *zp     += sq(*yp);
    *(zp+1) += sq(*(yp+1));
    for (j=2; j<npnew; j+=2){
      re = *(yp+j);
      im = *(yp+j+1);
      *(zp+j)   += sq(re)+sq(im);
      *(zp+j+1) += 0.;
    }
  }
  factor = 2./(df*ns);
  for (i=0; i<npnew; i+=2) *(zp+i) *= factor;
  *(zp+1) *= factor;
  z->np = npnew;
  z->dt = 1./((x->dt)*npnew);
  z->t1 = 0.;
  z->type = 1;
  Result(dosignal,z); /*h#=(signal:z)*/
}

/*h#f*/ void sgnlafft()
/*h# This command is waiting for documentation.*/
{ SignalP x ,y ,z;
  DoubleP xp,yp,zp,xxp;
  double  re,im,df;
  Long    ns,np,nstep,npad,nunew,npnew,i,j;
  double  rnp,factor,sum;
  int     windowing;
  
  if (AssertStack(5,doint,doint,dosignal,dosignal,dosignal,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL)) 
    StackError("signal","afft");
  
  get(&z);       pop(); /*h#i(signal:z)*/
  get(&y);       pop(); /*h#i(signal:y)*/
  get(&x);       pop(); /*h#i(signal:x)*/
  get(&ns);      pop(); /*h#i(int:ns)*/
  get(&npad);    pop(); /*h#i(int:npad)*/
  
  windowing = (window!=rectangular);
  
  if (npad>0) npad=1;
  np     = (x->np)/ns;
  rnp    = (double)np;
  nunew  = 1 + npad + (log(rnp-.5)/log(2.));
  npnew  = exp2(nunew);
  factor = sqrt((double)npnew/rnp);
  xp     = x->data;
  yp     = y->data;
  zp     = z->data;
  df     = 1./((x->dt)*npnew);
  
  if (windowing){
    ns    += ns-1;
    nstep  = np/2;
  }
  else nstep = np;
  
  for (i=0; i<npnew; i++) *(zp+i) = 0.0;
  for (i=0; i<ns; i++){
    xxp = xp + (i*nstep);
    sum=0.0;   
    for (j=0; j<np; j++) sum += *(xxp+j);
    sum /= rnp; 
    for (j=0; j<np; j++) *(yp+j) =  factor*(*(xxp+j)-sum);
    y->np = np;
    if (windowing) { push(dosignal,y); window(); }
    for (j=np; j<npnew; j++) *(yp+j) = 0.0;
    realfft(yp-1,npnew/2,1);
    *zp     = re;
    *(zp+1) = im;
    for (j=2; j<npnew; j+=2){
      re = *(yp+j);
      im = *(yp+j+1);
      *(zp+j)   += fabs(re);
      *(zp+j+1) += fabs(im);
    }
  }
  factor = 2./(df*ns);
  for (i=0; i<npnew; i++) *(zp+i) *= factor;
  *(zp+1) *= factor;
  z->np = npnew;
  z->dt = 1./((x->dt)*npnew);
  z->t1 = 0.;
  z->type = 1;
  Result(dosignal,z); /*h#=(signal:z)*/
}

/*h#f*/ void sgnlarma()
/*h# Implement an ARMA (autoregressive - moving average) time series
  h# model. This is a time domain filter of the form:
  h# 
  h#   y(t) = x(t) + (a1*x(t-1)+a2*x(t-2)+ ...) + (b1*y(t-1)+b2*y(t-2)+...)
  h#
  h# where x(i) are current and prior input values and y(i) are prior
  h# response values.*/
{ SignalP a,b,x,y;
  double  *xd,*yd,*ad,*bd,sum,*xp,*yp,*ap,*bp;
  Long    n,na,nb;
  int     i,k,t;

  Stack(4); AssertS(dosignal,dosignal,dosignal,dosignal);
  if(stkerror) StackError("signal","arma"); 

  get(&y);  pop(); /*h#i(signal:y)*/
  get(&x);  pop(); /*h#i(signal:x)Input data to be filtered*/
  get(&b);  pop(); /*h#i(signal:b)Autoregressive coefficients*/
  get(&a);  pop(); /*h#i(signal:a)Moving average coefficients*/

  n  = x->np;
  na = a->np;
  nb = b->np;

  xd = x->data;
  yd = y->data;
  ad = a->data;
  bd = b->data;

  if(n> y->mp){
    printm("The y-signal is not large enough in 'arma'");
    push(dosignal,a);
    push(dosignal,b);
    push(dosignal,x);
    Resultp(dosignal,y);
    dostop(); return;
   }
   
   for(i=0; i<na; i++) *yd++ = 0.0;

   xd += na;
   k   = 0;
   for(t=na; t<(na+nb); t++){
      xp  = xd;
      sum = *xp--;
      ap=ad;          for(i=0; i<na; i++) sum += (*ap++)*(*xp--);
      bp=bd; yp=yd-1; for(i=0; i<k;  i++) sum += (*bp++)*(*yp--);
      *yd++ = sum;
      xd++;
      k++;
   }

   for(t=(na+nb-1); t<n; t++){
      xp  = xd;
      sum = *xp--;
      ap=ad;          for(i=0; i<na; i++) sum += (*ap++)*(*xp--);
      bp=bd; yp=yd-1; for(i=0; i<nb; i++) sum += (*bp++)*(*yp--);
      *yd++ = sum;
      xd++;
   }
   y->t1 = x->t1;
   y->dt = x->dt;
   y->np = n;
   Result(dosignal,y); /*h#=(signal:y)*/
}

/*h#f*/ void sgnlaredit()
/*h# Edit a signal by replacing a point with its AR forecast.*/
{ SignalP a,b,x,model;
  double  *md,*xd,*ad,*bd,sum,*xp,*ap,*bp;
  Long    n,nb,nm,look,iedit;
  int     i,j,k,t;
  int     *imodel,minm,maxm,left,right;
  double  *res,*rp,trigger;

  Stack(4);
  AssertI(0,1,dosignal,NL,NL,NL,NL);
  AssertI(1,1,dosignal,NL,NL,NL,NL);
  AssertI(2,1,dosignal,NL,NL,NL,NL);
  AssertI(3,2,doint,doreal,NL,NL,NL);
  if(stkerror) StackError("signal","ar_edit"); 

  get(&x);      pop(); /*h#i(signal:x)Input data to be edited*/
  get(&model);  pop(); /*h#i(signal:model)Vector of index lags in model*/
  get(&b);      pop(); /*h#i(signal:b)Autoregressive coefficients*/

  n  = x->np;
  nb = b->np;
  nm = model->np;

  xd = x->data;
  bd = b->data;
  md = model->data;

  imodel = (int*)malloc(nm*sizeof(int));

  minm = maxm = md[0];
  for(i=0; i<nm; i++){
     k = nint(md[i]);
     imodel[i] = k;
     if(k>maxm) maxm = k;
     if(k<minm) minm = k;
  }
  left  = -minm;
  right =  maxm;

  Stack(1);
  AssertI(0,1,doreal,NL,NL,NL,NL);

  if(stkerror){
     get(&iedit);  pop(); /*h#i(int:iedit)Point to be replaced*/

     for(i=0; i<nm; i++){
        if( ((imodel[i]+iedit)<0)||((imodel[i]+iedit)>=n)){
           printm("Attempting to read past the ends of the signal in aredit.");
           push(dosignal,b);
           push(dosignal,model );
           push(dosignal,x);
           dostop(); return;
        }
     }   

     bp=bd;
     sum = *bp++;
     for(j=1; j<nb; j++) sum += xd[iedit+imodel[j-1]]*(*bp++);
     xd[iedit] = sum;

  }
  else{

     get(&trigger);  pop(); /*h#i(real:trigger)Point to be replaced*/

     for(i=0; i<(n-left-right); i++){
        if(xd[i]>trigger){
           bp  = bd;
           sum = *bp++;
           for(j=1; j<nb; j++) sum += xd[i+imodel[j-1]]*(*bp++);
           xd[i] = sum;
        }
     }

  }

  Result(dosignal,x); /*h#=(signal:x)*/

  free(imodel);

}

/*h#f*/ void sgnlareditmodel()
/*h# Search a signal for points to be edited and specify an AR model.*/
{ SignalP x,xm;
  double  *xd,*xmd;
  Long    nc,istart;
  Long    i,j,k;
  Long    i1,i2,j1,j2;
  double  trigger;
  Long    n,nm;

  Stack(5);
  AssertI(0,1,dosignal,NL,NL,NL,NL);
  AssertI(1,1,dosignal,NL,NL,NL,NL);
  AssertI(2,1,doint,NL,NL,NL,NL);
  AssertI(3,1,doint,NL,NL,NL,NL);
  AssertI(4,1,doreal,NL,NL,NL,NL);

  if(stkerror) StackError("signal","ar_edit_model"); 

  get(&xm);      pop(); /*h#i(signal:xm)Signal to receive the model specification*/
  get(&x);       pop(); /*h#i(signal:x)Input data*/
  get(&istart);  pop(); /*h#i(int:istart)Starting point to search in x*/
  get(&nc);      pop(); /*h#i(int:nc)Desired number of coefficients on each side*/
  get(&trigger); pop(); /*h#i(real:trigger)Points exceeding this are dropouts*/

  n   = x->np;
  xd  = x->data;
  xmd = xm->data;

  xm->np = 0;
  nm     = 0;

  i1 = istart;
  while((i1<n)&&(xd[i1]< trigger)) i1++; i2=i1;
  while((i2<n)&&(xd[i2]>=trigger)) i2++; i2--;

  if(i2>=i1){
     j1 = i1-nc; if(j1<0) j1=0; j1 -= i1;
     j2 = i1-1;  if(j2<0) j2=0; j2 -= i1;
     for(j=j1; j<=j2; j++){
        if(xd[i1+j]<trigger){
           xmd[nm++] = (double)j;
        }
     }
     j1 = i2+1;  if(j1>=n) j1=n; j1 -= i1;
     j2 = i2+nc; if(j2>=n) j2=n; j2 -= i1;
     for(j=j1; j<=j2; j++){
        if(xd[i1+j]<trigger){
           xmd[nm++] = (double)j;
        }
     }
     xm->np = nm;
  }

  push   (dosignal,xm);  /*h#o(signal:y)Overwritten with editing model*/
  push   (doint,&i1);    /*h#o(int:i1)First point in x to edit*/
  Resultpi(doint,&i2);   /*h#o(int:i2)Last contiguous point in x to edit*/

}

/*h#f*/ void sgnlarforecast()
/*h# Implement an AR (autoregressive) time series
  h# model. This is a time domain filter of the form:
  h# 
  h#   y(t) = (b1*y(t-1)+b2*y(t-2)+...)
  h#
  h# where y(i) are prior response values.*/
{ SignalP a,b,x,y,model;
  double  *md,*xd,*yd,*ad,*bd,sum,*xp,*yp,*ap,*bp;
  Long    n,nb,nm,look;
  int     i,j,k,t;
  int     *imodel,minm,maxm,left,right;

  double *res,*rp;

  Stack(4); AssertS(dosignal,dosignal,dosignal,dosignal);
  if(stkerror) StackError("signal","ar_forecast"); 

  get(&y);      pop(); /*h#i(signal:y)*/
  get(&x);      pop(); /*h#i(signal:x)Input data to be filtered*/
  get(&model);  pop(); /*h#i(signal:model)Vector of index lags in model*/
  get(&b);      pop(); /*h#i(signal:b)Autoregressive coefficients*/

  n  = x->np;
  nb = b->np;
  nm = model->np;

  xd = x->data;
  yd = y->data;
  bd = b->data;
  md = model->data;

  if(n> y->mp){
    printm("The y-signal is not large enough in 'ar_forecast'");
    push   (dosignal,b);
    push   (dosignal,model );
    push   (dosignal,x);
    Resultp(dosignal,y);
    dostop(); return;
   }

   imodel = (int*)malloc(nm*sizeof(int));

   minm = maxm = md[0];
   for(i=0; i<nm; i++){
      k = nint(md[i]);
      imodel[i] = k;
      if(k>maxm) maxm = k;
      if(k<minm) minm = k;
   }
   left  = -minm;
   right =  maxm;
   
   for(i=0; i<left; i++){ 
      *yd++ = 0.0;
      xd++;
   } 

   for(i=0; i<(n-left-right); i++){
      bp=bd;
      sum = *bp++;
      for(j=1; j<nb; j++) sum += xd[imodel[j-1]]*(*bp++);
      *yd = sum;
      yd++;
      xd++;
   }

   for(i=0; i<right; i++) *yd++ = 0.0;

   y->t1 = x->t1;
   y->dt = x->dt;
   y->np = n;
   Result(dosignal,y); /*h#=(signal:y)*/

   free(imodel);
}

/*h#f*/ void sgnlarmaforecast()
/*h# Implement an ARMA (autoregressive - moving average) time series
  h# model. This is a time domain filter of the form:
  h# 
  h#   y(t) = x(t) + (a1*x(t-1)+a2*x(t-2)+ ...) + (b1*y(t-1)+b2*y(t-2)+...)
  h#
  h# where x(i) are current and prior input values and y(i) are prior
  h# response values.*/
{ SignalP a,b,x,y;
  double  *xd,*yd,*ad,*bd,sum,*xp,*yp,*ap,*bp;
  Long    n,na,nb,look;
  int     i,j,k,t;

  double *res,*rp;

  Stack(4); AssertS(dosignal,dosignal,dosignal,dosignal);
  if(stkerror) StackError("signal","arma_forecast"); 

  look = 1;

  get(&y);  pop(); /*h#i(signal:y)*/
  get(&x);  pop(); /*h#i(signal:x)Input data to be filtered*/
  get(&b);  pop(); /*h#i(signal:b)Autoregressive coefficients*/
  get(&a);  pop(); /*h#i(signal:a)Moving average coefficients*/

  n  = x->np;
  na = a->np;
  nb = b->np;

  xd = x->data;
  yd = y->data;
  ad = a->data;
  bd = b->data;

  if(n> y->mp){
    printm("The y-signal is not large enough in 'arma_forecast'");
    push   (dosignal,a);
    push   (dosignal,b);
    push   (dosignal,x);
    Resultp(dosignal,y);
    dostop(); return;
   }
   
   for(i=0; i<(nb+look-1); i++){ 
      *yd++ = 0.0;
      xd++;
   } 

/*
   printf("a: "); for(j=0; j<na; j++) printf(" %.4f",ad[j]); printf("\n");
   printf("b: "); for(j=0; j<nb; j++) printf(" %.4f",bd[j]); printf("\n");
*/

   if(na>0){
      res = (double*)malloc(na*sizeof(double));
      for(i=0; i<na; i++) res[i] = 0.0;
      for(i=nb+look-1; i<n; i++){
         xp  = xd-1;
         sum = 0.0;
         bp=bd;               for(j=0; j<nb; j++) sum += (*bp++)*(*xp--);
         ap=ad; rp=res+na-1;  for(j=0; j<na; j++) sum -= (*ap++)*(*rp--);
         for(j=0; j<(na-1); j++) res[j] = res[j+1];
         *yd = sum;
         res[na-1] = sum - *xd;
         yd++;
         xd++;
      }
      free(res);
   }
   else{
      for(i=nb+look-1; i<n; i++){
         xp  = xd-1;
         sum = 0.0;
         bp=bd; for(j=0; j<nb; j++) sum += (*bp++)*(*xp--);
         *yd = sum;
         yd++;
         xd++;
      }
   }

   y->t1 = x->t1;
   y->dt = x->dt;
   y->np = n;
   Result(dosignal,y); /*h#=(signal:y)*/
}

/*h#f*/ void sgnlbands()

/*h# Integrate a signal containing a PSD function to equally sized
  h# bands.*/

{ SignalP s1,s2;
  DoubleP data1,data2;
  int done;
  Long i,j,ja,jb,np1,np2;
  DoubleP sptr;
  double  fmax;
  double  dela,delb,fa,fb,far,fbr,dt1,dt2,erra,errb,factor;
  double  bandlvl;

  if (AssertStack(3,doreal,dosignal,dosignal,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL)) StackError("signal","bands");

  get(&s2);  pop(); /*h#i(signal:s2)Receiving signal          */
  get(&s1);  pop(); /*h#i(signal:s1)Signal containing the PSD */
  get(&dt2); pop(); /*h#i(real:dt2) Size of each band         */

  dt1   = s1->dt;
  np1   = s1->np;
  data1 = s1->data;
  data2 = s2->data;

  fmax = dt1*(np1-1);
  np2  = nint(fmax/dt2)+1;

  for(i=0; i<np2; i++){
     fa   = (i-0.5)*dt2;
     fb   = (i+0.5)*dt2;
     ja   = nint(fa/dt1);
     jb   = nint(fb/dt1);
     far  = ja*dt1;
     fbr  = jb*dt1;
     dela = (fa-far)/dt1;
     delb = (fbr-fb)/dt1;
     erra = (.5+dela)*(*(data1+ja));
     errb = (.5+delb)*(*(data1+jb));
     factor = 1.0;
     if(ja<0      ){ja=0;       erra= *(data1      )/2.0; factor=2.0;}
     if(jb>(np1-1)){jb=(np1-1); errb= *(data1+np1-1)/2.0; factor=2.0;}
     bandlvl = 0.0;
     for(j=ja; j<=jb; j++) bandlvl += *(data1+j);
     bandlvl -= erra+errb;
     bandlvl *= factor;
     *(data2+i) = bandlvl*dt1/dt2;
  }
  s2->np = np2;
  s2->t1 = s1->t1;
  s2->dt = dt2;
  Result(dosignal,s2); /*h#=(signal:s2)*/
}

/*h#f*/ void sgnlbicoherence()
/*h# Calculate the auto bicoherence function a signal at a given frequency.*/
{ SignalP x ,y ,z;
  DoubleP xp,yp,xxp;
  double  *znp,*zdp,*wp;
  double  re,im,df;
  Long    ns,np,nstep,npad,nunew,npnew,i,j;
  double  rnp,factor,sum;
  double  f1,f2,f12;
  double  r1,r2,r3,r4,c1,c2,c3,c4;
  double  R1,C1,R4,R5,R6;
  double  rden;
  double  rn,cn,rd;
  Long     if1,if2,if3,n,k;
  int     windowing;
  
  if (AssertStack(4,doreal,doint,dosignal,dosignal,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL)) 
    StackError("signal","bicoherence");

  get(&y);  pop(); /*h#i(signal:y) Signal to receive the result           */  
  get(&x);  pop(); /*h#i(signal:x) The input time history data            */
  get(&ns); pop(); /*h#i(int:ns)   The number of segments (or averages)   */
  get(&f1); pop(); /*h#i(real:f1)  Reference frequency                    */
  
  windowing = (window!=rectangular);
  
  np     = (x->np)/ns;
  rnp    = (double)np;
  nunew  = 1 + (log(rnp-.5)/log(2.));
  npnew  = exp2(nunew);
  factor = sqrt((double)npnew/rnp);
  xp     = x->data;
  yp     = y->data;
  df     = 1./((x->dt)*npnew);
  if1    = (Long)((f1/df)+0.5);
  f1     = df*if1;

  znp = (double*)malloc(npnew*sizeof(double));
  zdp = (double*)malloc(npnew*sizeof(double));
  wp  = (double*)malloc(npnew*sizeof(double));
  
  if (windowing){
    ns    += ns-1;
    nstep  = np/2;
  }
  else nstep = np;
  
  for (i=0; i<npnew; i++){
     *(znp+i) = 0.0;
     *(zdp+i) = 0.0;
  }

  for (i=0; i<ns; i++){
    xxp = xp + (i*nstep);
    sum=0.0;   
    for (j=0; j<np; j++) sum += *(xxp+j);
    sum /= rnp; 
    for (j=0; j<np; j++) *(wp+j) =  factor*(*(xxp+j)-sum);
    if (windowing) { push(dosignal,y); window(); }
    for (j=np; j<npnew; j++) *(wp+j) = 0.0;

    realfft(wp-1,npnew/2,1);

/*
    *zp     += sq(*wp);
    *(zp+1) += sq(*(wp+1));
*/

    r1 = *(wp+2*if1);
    c1 = *(wp+2*if1+1);
    
    for (j=2; j<(npnew-(2*if1)); j+=2){
      if2 = j/2;
      if3 = if1+if2;
      r2 = *(wp+2*if2);          c2 = *(wp+2*if2+1);
      r3 = *(wp+2*if3);          c3 = *(wp+2*if3+1);
      r4 = cmultr(r1,c1,r2, c2); c4 = cmulti(r1,c1,r2, c2);
      R1 = cmultr(r4,c4,r3,-c3); C1 = cmulti(r4,c4,r3,-c3);
      R4 = sq(r1)+sq(c1);
      R5 = sq(r2)+sq(c2);
      R6 = sq(r3)+sq(c3);

      *(znp+j) += R1;       *(znp+j+1) += C1;  /* Numerator   */
      *(zdp+j) += R4*R5*R6; *(zdp+j+1) += 0.;  /* Denominator */
    }
  }

  k  = 0;
  yp = y->data;
  for (j=2; j<(npnew-(2*if1)); j+=2){
     rn = *(znp+j)/ns;
     cn = *(znp+j+1)/ns;

     rn = sqrt(rn*rn+cn*cn);
     rd = sqrt(*(zdp+j)/ns);

     *yp++ = rn/rd;
     k++;
  }
  y->dt   = df;
  y->np   = k;
  y->t1   = 0.;
  y->type = 0;

  free(wp);
  free(zdp);
  free(znp);

  Result(dosignal,y); /*h#=(signal:y)*/
}

/*h#f*/ void sgnlbowtie()

/*h# When the time correlation function is calculated between two
  h# signals (or of one signal with auto-correlation), the amount of data
  h# being correlated decreases with increasing time lags. This results in
  h# a distortion of the correlation function, and the bowtie function is
  h# designed to correct for this distortion.*/

{ SignalP s;
  DoubleP t;
  double  rn;
  Long    i,n;
  
  get(&s); pop(); /*h#i(signal:s)The time history data*/
  t = s->data;
  n = s->np;
  rn = n;
  for (i=0; i<n; i++) *(t+i) = rn/(rn-i);
  Result(dosignal,s); /*h#=(signal:s)*/
}

/*h#f*/ void sgnlclear()
/*h# Clear a signal. Actually, the length is set back to zero.*/
{ SignalP s;
  
  get(&s); pop();  /*h#i(signal:s)Signal to be cleared*/
  s->np = 0;
  Result(dosignal,s); /*h#=(signal:s)*/
}

/*h#f*/ void sgnlcomplex()
/*h# Combine two real signals into a complex valued signal.*/

{ SignalP sr,si,sc;
  DoubleP srp,sip,scp;
  double  last;
  Long    np,i,typ;
  
  if (AssertStack(3,dosignal,dosignal,dosignal,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL)) StackError("signal","complex");
  
  get(&sc); pop(); /*h#i(signal:sc)Signal to receive the complex data*/
  get(&si); pop(); /*h#i(signal:si)Signal with the imaginary part*/
  get(&sr); pop(); /*h#i(signal:sr)Signal with the real part*/
  
  np = sr->np;
  
  scp = (sc->data) + 2*np - 3;
  srp = (sr->data) + np - 1;
  sip = (si->data) + np - 2;
  
  last = *srp; srp--;
  for(i=1; i<(np-1); i++){
    (*scp--) = (*sip--);
    (*scp--) = (*srp--);
  }
  *scp-- = last;
  *scp   = *srp;
  
  sc->dt   = sr->dt;
  sc->np   = 2*np-2;
  sc->t1   = 0.0;
  sc->type = 1;
  strcpy(sc->tag,sr->tag);
  
  Result(dosignal,sc); /*h#=(signal:sc)*/
}

/*h#f*/ void sgnlconjg()

/*h# Each term of a complex-valued signal is replaced with its complex
  h# conjugate (the imaginary part is multiplied by -1).*/

{ SignalP s;
  DoubleP t;
  Long i;

  get(&s); pop(); /*h#i(signal:s)Signal to be modified*/

  if (((s->type)&1) != 0){
     t = s->data;
     for (i=2; i<(s->np); i+=2){
        *(t+i+1) = -1.0 * *(t+i+1);
     }
  } 
  else {
     printa("\"conjg\" - Requires a frequency domain signal.\n");
     dostop(); return;
  }

  Result(dosignal,s); /*h#=(signal:s)*/
}

/*h#f*/ void sgnlconvolve()

/*h# Perform a convolution between two signals. The convolution procedure
  h# works like this. s1, a shorter signal than s2, is first aligned so
  h# that the first point of s1 is in line with the first point of s2. Then
  h# the dot product is calculated for the overlapping portions of signals,
  h# with s1 in reverse order. This process is then repeated as s1 is moved
  h# along s2 one point at a time, and s2 is overwritten with the resulting
  h# dot products that are calculated.
  h#
  h# If s1 contains the impulse response function of a filter, then the
  h# convolution applies that filter to s2. The impulse response function
  h# is the inverse fourier transform of the transfer function.*/

{ SignalP s1,s2;
  Long    n1,n2,i,j,lag;
  DoubleP p1,p2,psave;
  double  sum,dt;

  if (AssertStack(2,dosignal,dosignal,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL)) StackError("signal","convolve");

  get(&s2);  pop(); /*h#i(signal:s2)Raw time history data*/
  get(&s1);  pop(); /*h#i(signal:s1)Impulse response function*/

  n1 = s1->np;
  n2 = s2->np;
  p2 = s2->data;
  dt = s2->dt;

  lag = (s1->np)/2;

  psave = (s1->data)+n1-1;

  i = 0;
  while((i+n1)<=n2){
     sum   = 0.;
     j     = 0;
     p1    = psave; while(j<n1) sum += (*p1--)*(*(p2+j++));
     *p2++ = sum;
     i++;
  }
  s2->np -= (n1-1);
  s2->t1 += lag*(s2->dt);
  Result(dosignal,s2); /*h#=(signal:s2)*/
}

/*h#f*/ void sgnlconvolvecirc()
/*h# This command is waiting for further documentation.*/
{ SignalP s1,s2;
  DoubleP p1,p2,psave;
  DoubleP t,a,b;
  Long    n1,n2,na,nb,i,j,lag;
  double  sum,dt;

  if (AssertStack(3,doint,dosignal,dosignal,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL))
     StackError("signal","convolvecirc");

  get(&s2);  pop(); /*h#i(signal:s2)*/
  get(&s1);  pop(); /*h#i(signal:s1)*/
  get(&lag); pop(); /*h#i(int:lag)*/

  n1    = s1->np;
  n2    = s2->np;
  p2    = s2->data;
  dt    = s2->dt;
  psave = (s1->data)+n1-1;


  if((t=(DoubleP)malloc((s2->np)*sizeof(double)))==NULL){
     printf("Unable to allocate memory in <convolvecirc>.\n");
     dostop(); return;
  }

  b = t;
  a = s2->data;
  for(i=0; i<s2->np; i++) *b++ = *a++;

  b = t;
  i = 0;
  while((i+n1)<=n2){
     sum = 0.;
     j   = 1;
     p1 = psave; 
     while(j<n1) sum += (*p1--)*(*(b+j++));
     sum += (*p1)*(*b);
     *p2++ = sum*dt;
     b++;
     i++;
  }
  na = n1-1;
  nb = 2;
  while(i<n2){
     sum = 0.;
     p1  = psave; 
     j=1; while(j<na)sum += (*p1--)*(*(b+j++));
     j=0; while(j<nb)sum += (*p1--)*(*(t+j++));
     na--; nb++; i++; b++;
     *p2++ = sum*dt;
  }
  free(t);
  if(lag != 0){
     push(doint,&lag);
     push(dosignal,s2);
     sgnlrotate();
  }
  else Result(dosignal,s2); /*h#=(signal:s2)*/
     
}

/*h#f*/ void sgnlcorrelate()
/*h# This command is waiting for further documentation.*/
{ SignalP s1,s2;
  Long    n1,n2,i,j,lag;
  DoubleP p1,p2,psave;
  double  sum,dt;

  if (AssertStack(3,doint,dosignal,dosignal,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL))
     StackError("signal","correlate");

  get(&s2);  pop(); /*h#i(signal:s2)*/
  get(&s1);  pop(); /*h#i(signal:s1)*/
  get(&lag); pop(); /*h#i(int:lag)*/

  n1 = s1->np;
  n2 = s2->np;
  p2 = s2->data;
  dt = s2->dt;

  psave = s1->data;

  i = 0;
  while((i+n1)<n2){
     sum   = 0.;
     j     = 0;
     p1    = psave; while(j<n1) sum += (*p1++)*(*(p2+j++));
     *p2++ = sum*dt;
     i++;
  }
  s2->np -= n1;
  s2->t1 += lag*(s2->dt);
  Result(dosignal,s2); /*h#=(signal:s2)*/

}

/*h#f*/ void sgnlcorrelatecirc()
/*h# This command is waiting for further documentation.*/
{ SignalP s1,s2;
  DoubleP p1,p2,psave;
  DoubleP t,a,b;
  Long    n1,n2,na,nb,i,j,lag;
  double  sum,dt;

  if (AssertStack(3,doint,dosignal,dosignal,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL))
     StackError("signal","correlate");

  get(&s2);  pop(); /*h#i(signal:s2)*/
  get(&s1);  pop(); /*h#i(signal:s1)*/
  get(&lag); pop(); /*h#i(int:lag)*/

  n1    = s1->np;
  n2    = s2->np;
  p2    = s2->data;
  dt    = s2->dt;
  psave = s1->data;


  if((t=(DoubleP)malloc((s2->np)*sizeof(double)))==NULL){
     printf("Unable to allocate memory in <convolvecirc>.\n");
     dostop(); return;
  }

  b = t;
  a = s2->data;
  for(i=0; i<s2->np; i++) *b++ = *a++;

  b = t;
  i = 0;
  while((i+n1)<=n2){
     sum = 0.;
     j   = 0;
     p1 = psave; 
     while(j<n1) sum += (*p1++)*(*(b+j++));
     *p2++ = sum*dt;
     b++;
     i++;
  }
  na = n1-1;
  nb = 1;
  while(i<n2){
     sum = 0.;
     p1  = psave; 
     j=0; while(j<na)sum += (*p1++)*(*(b+j++));
     j=0; while(j<nb)sum += (*p1++)*(*(t+j++));
     na--; nb++; i++; b++;
     *p2++ = sum*dt;
  }
  free(t);
  if(lag != 0){
     push(doint,&lag);
     push(dosignal,s2);
     sgnlrotate();
  }
  else Result(dosignal,s2); /*h#=(signal:s2)*/
     
}

/*h#f*/ void sgnlcopyx()
/*h# Copy the "x" portion of a vector into a signal. The signal's
  h# start and delta times are then set to 0.0 and 1.0 respectively.*/

{ VectorP v;
  SignalP x;

  Long    i,nv,nx,n;
  DoubleP vdata,xdata;

  if (AssertStack(2,dovector,dosignal,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL)) 
     StackError("signal","copyx");

  get(&x); pop(); /*h#i(signal:x)Receiving signal will be overwritten*/
  get(&v); pop(); /*h#i(vector:v)Vector containing the data          */

  nv  = v->np;
  nx  = x->np;

  xdata = x->data;
  vdata = v->x;

  if(nv>nx){
     if(nv > x->mp) n = nv = x->mp;
  }
  n = nv;

  for(i=0; i<n; i++) *xdata++ = *vdata++;

  x->np = n;
  x->t1 = 0.0;
  x->dt = 1.0;

  Result(dosignal,x); /*h#=(signal:x)*/

}

/*h#f*/ void sgnlcopyy()
/*h# Copy the "y" portion of a vector into a signal. The signal's
  h# start and delta times are then set to the first vector time and
  h# the difference between the first two vector times respectively.*/

{ VectorP v;
  SignalP x;

  Long    i,nv,nx,n;
  DoubleP vdata,xdata,tdata;

  if (AssertStack(2,dovector,dosignal,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL)) 
     StackError("signal","copyx");

  get(&x); pop(); /*h#i(signal:x)Receiving signal will be overwritten.*/
  get(&v); pop(); /*h#i(vector:v)Vector containing the data*/

  nv  = v->np;
  nx  = x->np;

  xdata = x->data;
  vdata = v->y;
  tdata = v->x;

  if(nv>nx){
     if(nv > x->mp) n = nv = x->mp;
  }
  n = nv;

  for(i=0; i<n; i++) *xdata++ = *vdata++;

  x->np   = n;
  x->t1   = tdata[0];
  x->dt   = tdata[1]-tdata[0];
  x->type = 0;

  Result(dosignal,x); /*h#=(signal:x)*/

}

/*h#f*/ void sgnlcor()
/*h# Calculate the sample correlation between two signals with
  h# a given lag between the two signals.*/

{ SignalP s1,s2;
  DoubleP t1,t2;
  double  x,sumxx,sumyy,sumx,sumy,sumxy,sdxx,sdyy,a,re,im;
  double  mx,my,mxy,rx,ry,cor;
  Long    np,np1,np2,i;
  Long    type1,type2,lag;
  Long    k,kx,ky,n,nl;
  
  if (AssertStack(3,doint,dosignal,dosignal)) StackError("signal","cor");

  get(&s2);  pop(); /*h#i(signal:s2)*/
  get(&s1);  pop(); /*h#i(signal:s1)*/
  get(&lag); pop(); /*h#i(int:lag)*/
  
  if(lag>=0){
     np1   = s1->np;
     type1 = s1->type;
     t1    = s1->data;
     np2   = s2->np;
     type2 = s2->type;
     t2    = s2->data;
     np    = np1;
  }
  else{
     np1   = s2->np;
     type1 = s2->type;
     t1    = s2->data;
     np2   = s1->np;
     type2 = s1->type;
     t2    = s1->data;
     np    = np1;
     lag   = -lag;
  }

  if ((type1!=0)||(type2!=0)){
    printa("These must be time domain signals to calculate correlation.");
    push(dosignal,s1);
    push(dosignal,s2);
    Resultpi(doint,&lag);
    dostop(); return;
  }
  n = np1;
  if(np2<n) n = np2;
  nl = n-lag;

  sumx = sumy = 0.0;
  kx   = ky   = 0;
  for (i=0; i<(n-lag); i++){
    rx  = *(t1+i);
    if(!isnan(rx)){
       ry  = *(t2+i+lag);
       if(!isnan(ry)){
          sumx += rx; kx++;
          sumy += ry; ky++;
       }
    }
  }

  mx      = sumx/kx;
  my      = sumy/ky;
  sumxx   = sumyy = sumxy   = 0.0;
  kx = ky = k = 0;

  for(i=0; i<(n-lag); i++){
    rx     = *(t1+i);
    if(!isnan(rx)){
       ry     = *(t2+i+lag);
       if(!isnan(ry)){
          sumxx += (rx-mx)*(rx-mx); kx++;
          sumyy += (ry-my)*(ry-my); ky++;
          sumxy += (rx-mx)*(ry-my); k++;
       }
    }
  }
  sdxx = sqrt(sumxx/(kx-1));
  sdyy = sqrt(sumyy/(ky-1));
  cor  = (sumxy/(k-1))/(sdxx*sdyy);

  Resultpr(doreal,&cor); /*h#o(real:cor)*/

}

/*h#f*/ void sgnlccor()
/*h# Calculate the sample circular correlation between two signals with
  h# a given lag between the two signals.*/

{ SignalP s1,s2;
  DoubleP t1,t2;
  double  x,sumxx,sumyy,sumx,sumy,sumxy,sdxx,sdyy,a,re,im;
  double  mx,my,mxy,rx,ry,cor;
  Long    np,np1,np2,i,j;
  Long    type1,type2,lag;
  Long    k,kx,ky,n,nl;
  
  if (AssertStack(3,doint,dosignal,dosignal)) StackError("signal","ccor");

  get(&s2);  pop(); /*h#i(signal:s2)*/
  get(&s1);  pop(); /*h#i(signal:s1)*/
  get(&lag); pop(); /*h#i(int:lag)*/
  
  if(lag>=0){
     np1   = s1->np;
     type1 = s1->type;
     t1    = s1->data;
     np2   = s2->np;
     type2 = s2->type;
     t2    = s2->data;
     np    = np1;
  }
  else{
     np1   = s2->np;
     type1 = s2->type;
     t1    = s2->data;
     np2   = s1->np;
     type2 = s1->type;
     t2    = s1->data;
     np    = np1;
     lag   = -lag;
  }

  if ((type1!=0)||(type2!=0)){
    printa("These must be time domain signals to calculate correlation.");
    push(dosignal,s1);
    push(dosignal,s2);
    Resultpi(doint,&lag);
    dostop(); return;
  }
  n = np1;
  if(np2<n) n = np2;
  nl = n-lag;

  sumx = sumy = 0.0;
  kx   = ky   = 0;
  for (i=0; i<n; i++){
    j = (i+lag)%n;
    rx  = *(t1+i);
    ry  = *(t2+j);
    if(!isnan(rx)){
       if(!isnan(ry)){
          sumx += rx; kx++;
          sumy += ry; ky++;
       }
    }
  }

  mx      = sumx/kx;
  my      = sumy/ky;
  sumxx   = sumyy = sumxy   = 0.0;
  kx = ky = k = 0;

  for(i=0; i<n; i++){
    rx     = *(t1+i);
    if(!isnan(rx)){
       j = (i+lag)%n;
       ry     = *(t2+j);
       if(!isnan(ry)){
          sumxx += (rx-mx)*(rx-mx); kx++;
          sumyy += (ry-my)*(ry-my); ky++;
          sumxy += (rx-mx)*(ry-my); k++;
       }
    }
  }
  sdxx = sqrt(sumxx/(kx-1));
  sdyy = sqrt(sumyy/(ky-1));
  cor  = (sumxy/(k-1))/(sdxx*sdyy);

  Resultpr(doreal,&cor); /*h#o(real:cor)*/

}

/*h#f*/ void sgnlccov()
/*h# Calculate the sample circular covariance between two signals with
  h# a given lag between the two signals.*/
{ SignalP s1,s2;
  DoubleP t1,t2;
  double  x,sumxx,sumyy,sumx,sumy,sumxy,a,re,im;
  double  mx,my,mxy,rx,ry,cov;
  Long    np,np1,np2,i,j;
  Long    type1,type2,lag;
  Long    k,kx,ky,n,nl;
  
  if (AssertStack(3,doint,dosignal,dosignal)) StackError("signal","ccov");

  get(&s2);  pop(); /*h#i(signal:s2)*/
  get(&s1);  pop(); /*h#i(signal:s1)*/
  get(&lag); pop(); /*h#i(int:lag)*/
  
  if(lag>=0){
     np1   = s1->np;
     type1 = s1->type;
     t1    = s1->data;
     np2   = s2->np;
     type2 = s2->type;
     t2    = s2->data;
     np    = np1;
  }
  else{
     np1   = s2->np;
     type1 = s2->type;
     t1    = s2->data;
     np2   = s1->np;
     type2 = s1->type;
     t2    = s1->data;
     np    = np1;
     lag   = -lag;
  }

  if ((type1!=0)||(type2!=0)){
    printa("These must be time domain signals to calculate covariance.");
    push(dosignal,s1);
    push(dosignal,s2);
    Resultpi(doint,&lag);
    dostop(); return;
  }
  n = np1;
  if(np2<n) n = np2;
  nl = n-lag;

  sumx = sumy = 0.0;
  kx   = ky   = 0;
  for (i=0; i<n; i++){
    j = (i+lag)%n;
    rx = *(t1+i);
    ry = *(t2+j);
    if(!isnan(rx)){
      if(!isnan(ry)){
        sumx += rx; kx++;
        sumy += ry; ky++;
      }
    }
  }

  mx    = sumx/kx;
  my    = sumy/ky;
  sumxy = 0.0;
  k     = 0;
  for(i=0; i<n; i++){
    rx     = *(t1+i);
    if(!isnan(rx)){
       j  = (i+lag)%n;
       ry     = *(t2+j);
       if(!isnan(ry)){
          sumxy += (rx-mx)*(ry-my);
          k++;
       }
    }
  }
  cov = sumxy/(k-1);

  Resultpr(doreal,&cov); /*h#o(real:cov)covariance*/
}

/*h#f*/ void sgnlcostaper()
/*h# Apply a cosine taper to the beginning portion of a signal
  h# of a specified length. The taper is a factor that starts at
  h# zero and, following a cosine function, rises to 1.0 at the
  h# end of the taper. */
{ SignalP s;
  DoubleP dat;
  double  dur,rpi,rpi2,rcos,rn,rx;
  long    i,n;
  
  if (AssertStack(2,doreal,dosignal,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL)) StackError("signal","cosine_taper");

  get(&s);   pop(); /*h#i(signal:s)Signal containing the data*/
  get(&dur); pop(); /*h#i(real:dur)Duration of the taper*/
  
  dat = s->data;

  rpi  = 3.14159265358979323846;
  rpi2 = rpi/2.0;
  n    = 1 + (long)(dur / s->dt);
  rn   = (double)n;

  if(n>s->np){
     printm("Cosine taper is longer than the data. Stopping.");
     dostop();
  }

  for(i=0; i<n; i++){
     rx = rpi + ((double)i/rn)*rpi;
     rcos = (1.0 + cos(rx))/2.0;
     *dat++ *= rcos;
  }

  Result(dosignal,s); /*h#o(signal:s)*/
}

/*h#f*/ void sgnllintaper()
/*h# Apply a linear taper to the beginning portion of a signal
  h# of a specified length. The taper is a factor that starts at
  h# zero and, following a linear function, rises to 1.0 at the
  h# end of the taper. */
{ SignalP s;
  DoubleP dat;
  double  dur,rpi,rpi2,rn,rx;
  long    i,n;
  
  if (AssertStack(2,doreal,dosignal,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL)) StackError("signal","linear_taper");

  get(&s);   pop(); /*h#i(signal:s)Signal containing the data*/
  get(&dur); pop(); /*h#i(real:dur)Duration of the taper*/
  
  dat = s->data;

  n    = 1 + (long)(dur / s->dt);
  rn   = (double)n;

  if(n>s->np){
     printm("Linear taper is longer than the data. Stopping.");
     dostop();
  }

  for(i=0; i<n; i++){
     rx = (double)i/rn;
     *dat++ *= rx;
  }

  Result(dosignal,s); /*h#o(signal:s)*/
}

/*h#f*/ void sgnlcov()
/*h# Calculate the sample covariance between two signals with
  h# a given lag between the two signals.*/
{ SignalP s1,s2;
  DoubleP t1,t2;
  double  x,sumxx,sumyy,sumx,sumy,sumxy,a,re,im;
  double  mx,my,mxy,rx,ry,cov;
  Long    np,np1,np2,i;
  Long    type1,type2,lag;
  Long    k,kx,ky,n,nl;
  
  if (AssertStack(3,doint,dosignal,dosignal,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL)) StackError("signal","cov");

  get(&s2);  pop(); /*h#i(signal:s2)*/
  get(&s1);  pop(); /*h#i(signal:s1)*/
  get(&lag); pop(); /*h#i(int:lag)*/
  
  if(lag>=0){
     np1   = s1->np;
     type1 = s1->type;
     t1    = s1->data;
     np2   = s2->np;
     type2 = s2->type;
     t2    = s2->data;
     np    = np1;
  }
  else{
     np1   = s2->np;
     type1 = s2->type;
     t1    = s2->data;
     np2   = s1->np;
     type2 = s1->type;
     t2    = s1->data;
     np    = np1;
     lag   = -lag;
  }

  if ((type1!=0)||(type2!=0)){
    printa("These must be time domain signals to calculate covariance.");
    push(dosignal,s1);
    push(dosignal,s2);
    Resultpi(doint,&lag);
    dostop(); return;
  }
  n = np1;
  if(np2<n) n = np2;
  nl = n-lag;

  sumx = sumy = 0.0;
  kx   = ky   = 0;
  for (i=0; i<(n-lag); i++){
    rx = *(t1+i);
    ry = *(t2+i+lag);
    if(!isnan(rx)){
      if(!isnan(ry)){
        sumx += rx; kx++;
        sumy += ry; ky++;
      }
    }
  }

  mx    = sumx/kx;
  my    = sumy/ky;
  sumxy = 0.0;
  k     = 0;
  for(i=0; i<(n-lag); i++){
    rx     = *(t1+i);
    if(!isnan(rx)){
       ry     = *(t2+i+lag);
       if(!isnan(ry)){
          sumxy += (rx-mx)*(ry-my);
          k++;
       }
    }
  }
  cov = sumxy/(k-1);

  Resultpr(doreal,&cov); /*h#o(real:cov)covariance*/
}

/*h#f*/ void sgnlcpy()
/*h# Copy a signal into another signal. This is normally accomplished
  h# with the "arrow" notation: "s1 --> s2" or "cs1 --> s2".*/

{ SignalP s1,s2;
  SignalP cs1;
  Long i,n;
  DoubleP t1,t2;

  if (AssertItem(1,2,dosignal,dosignal,NL,NL,NL)) StackError("signal","copy");

  get(&s2); pop(); /*h#ia2b2(signal:s2)Receiving signal*/

  if (test(0,dosignal)){
     get(&s1); pop();  /*h#ia1(signal:s1)Signal to be copied*/
     n = s1->np;
     if (n>s2->mp) n = s2->mp;
     s2->np     = n;
     s2->type   = s1->type;
     s2->dt     = s1->dt;
     s2->t1     = s1->t1;
     s2->quant  = s1->quant;
     s2->offset = s1->offset;
     s2->offset_r = s1->offset_r;
     s2->ncal   = s1->ncal;
     for(i=0; i<s1->ncal; i++){
        s2->cal[i] = s1->cal[i];
     } 
     s2->nbytes = s1->nbytes;
     strcpy(s2->tag,s1->tag);
     t1 = s1->data;
     t2 = s2->data;
     for (i=0; i<n; i++) *(t2+i) = *(t1+i);
  }

  Result(dosignal,s2); /*h#=a1b1(signal:s2)*/
}

/*###*/ void sgnlcpyarrow()
{ SignalP s1,s2;
  SignalP cs1;
  Long i,n;
  DoubleP t1,t2;

  get(&s2); pop();

  if (test(0,dosignal)){
     get(&s1); pop();
     n = s1->np;
     if (n>s2->mp) n = s2->mp;
     s2->np     = n;
     s2->type   = s1->type;
     s2->dt     = s1->dt;
     s2->t1     = s1->t1;
     s2->quant  = s1->quant;
     s2->offset = s1->offset;
     s2->offset_r = s1->offset_r;
     s2->ncal   = s1->ncal;
     for(i=0; i<s1->ncal; i++){
        s2->cal[i] = s1->cal[i];
     } 
     s2->nbytes = s1->nbytes;
    //     strcpy(s2->tag,s1->tag);
     t1 = s1->data;
     t2 = s2->data;
     for (i=0; i<n; i++) *(t2+i) = *(t1+i);
  }
}

/*h#f*/ void sgnldecimate()
/*h# Decimate, or resample, a signal. For example, "3 x decimate"
  h# keeps every third point, throwing away two thirds of the data.*/

{ SignalP s;
  DoubleP tnew,told;
  Long   i,np,nstep;

  if (AssertStack(2,doint,dosignal,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL)) StackError("signal","decimate");

  get(&s);     pop(); /*h#i(signal:s)Signal containing the data*/
  get(&nstep); pop(); /*h#i(int:n)   Keep every "n-th" point.*/

  s->dt *= nstep;
  np     = s->np;
  s->np  = ((s->np-1)/nstep)+1;
  tnew   = told = s->data;
  for (i=0; i<np; i+=nstep){
     *tnew = *(told+i);
     tnew++;
  }
  Result(dosignal,s); /*h#=(signal:s)*/
}

/*h#f*/ void sgnlderiv()
/*h# Calculate the derivative of a signal. Each point is replaced by
  h# the average slope through the two immediate adjacent points. The end
  h# points are replaced with the slope between the last two points and the
  h# first two points so that the original signal length is preserved.*/

{ SignalP s;
  DoubleP data;
  double h2,diff,last;
  Long np,i;
 
  get(&s); pop(); /*h#i(signal:s)*/
 
  h2   = s->dt * 2;
  np   = s->np;
  data = s->data;

  last   = *(data+1) - *data;
  last  /= s->dt;
  data++;

  for (i=1; i<(np-1); i++){
     diff      =   *(data+1);
     diff     -=   *(data-1);
     diff     /= h2;
     *(data-1) = last;
     last      = diff;
     data++;
  }

  diff      = *data - *(data-1);
  diff     /= s->dt;
  *(data-1) = last;
  *data     = diff;

  Result(dosignal,s); /*h#=(signal:s)*/
}

/*h#f*/ void sgnldestroy()
/*h# Free the memory associated with a signal and set its maximum
  h# length down to zero. As a result, the signal can not receive any data,
  h# but it can then be used to accept a pointer to another signal (e.g. 
  h# y >x), or its memory space can be resized (e.g. 1000 y --> mp).*/

{ SignalP s;
  DoubleP d;

  get(&s); pop(); /*h#i(signal:s)Signal to be destroyed*/

  s->mp = s->mp_r = 0;
  s->np = s->np_r = 0;
  d     = s->data_r;

  free(d-2);

}

/*h#f*/ void sgnldifference()
/*h# Difference a signal: s(i) = s(i) - s(i-k) for all i.
  h# The first k points in the signal are then discarded. */
{ SignalP s;
  Long    i,k,n;
  double *t;

  Stack(2); AssertS(doint,dosignal);
  if(stkerror) StackError("signal","difference"); 

  get(&s); pop(); /*h#i(signal:s)*/
  get(&k); pop(); /*h#i(int:k)*/

  t = s->data;
  n = s->np;

  if(k<0) k -= -1;

  if(k>=n){
    printm("The amount of differencing is set too large.");
    push(doint,&k);
    Resultp(dosignal,s);
    dostop(); return;
  }

  t += (n-1);

  for(i=k; i<n; i++){
     *t -= *(t-k);
     t--;
  }
  
  t = s->data;
  for(i=0; i<(n-k); i++){
     *t = *(t+k);
     t++;
  }
  s->np -= k;
  s->t1 += (s->dt)*k;

  Result(dosignal,s); /*h#=(signal:s)*/
}


/*h#f*/ void sgnldiv()
/*h# Divide two signals, term by term.*/
{ SignalP s1,s2;
  Long i,np;
  DoubleP t1,t2;
  double  xr,yr,xi,yi,cd;
  
  if (AssertStack(2,dosignal,dosignal,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL)) StackError("signal","/");
  
  get(&s2); pop(); /*h#i(signal:s2)*/
  get(&s1); pop(); /*h#i(signal:s1)*/
  
  sgnlCompatible(s1,s2);
  
  np = s1->np;
  if (np>(s2->np)) np = s2->np;
  t2 = s2->data;
  t1 = s1->data;
  if ((s1->type) == 0){
    for (i=0; i<np; i++){
      if (*(t2+i)==0.0) *(t2+i) = BIG;
      else              *(t2+i) = *(t1+i)/(*(t2+i));
    }
  }
  else{
    for (i=0; i<np; i+=2){
      xr = *(t1+i); xi = *(t1+i+1);
      yr = *(t2+i); yi = *(t2+i+1);
      cd = (yr*yr)+(yi*yi);
      if (cd==0.0) {
	*(t2+i)   = BIG;
	*(t2+i+1) = 0.;
      }
      else{
	*(t2+i)   = ((xr*yr)+(xi*yi))/cd;
	*(t2+i+1) = ((xi*yr)-(xr*yi))/cd;
      }
    }
  }
  Result(dosignal,s2); /*h#=(signal:s2)*/
}

/*h#f*/ void sgnldot()
/*h# Calculate the dot product between two signals. The signals must both
  h# be time histories and of the same length.*/

{ SignalP s1,s2;
  DoubleP t1,t2;
  double  x,sumxy;
  Long    np,np1,np2,i;
  Long    type1,type2;
  
  if (AssertStack(2,dosignal,dosignal,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL)) StackError("signal","dot");

  get(&s2); pop(); /*h#i(signal:s2)*/
  get(&s1); pop(); /*h#i(signal:s1)*/
  
  np1   = s1->np;
  type1 = s1->type;
  t1    = s1->data;
  np2   = s2->np;
  type2 = s2->type;
  t2    = s2->data;
  np    = np1;
  if ((type1!=0)||(type2!=0)){
    printa("These must be time domain signals to calculate covariance.");
    push(dosignal,s1);
    Resultp(dosignal,s2);
    dostop(); return;
  }
  if(np1!=np2){
    printa("These must have the same length to calculate covariance.");
    push(dosignal,s1);
    Resultp(dosignal,s2);
    dostop(); return;
  }

  sumxy = 0.0;
  for (i=0; i<np; i++){
    sumxy += (*(t1+i)) * (*(t2+i));
  }
  Resultpr(doreal,&sumxy); /*h#o(real:d)*/
}

/*h#f*/ void sgnldwt()
/*h# Calculate the discrete wavelet transform (FFT) of a real-valued time
  h# history signal.  The function does not provide any special treatment
  h# for handling signal length. The data must have a length equal to some
  h# power of two.*/

{ SignalP s;
  DoubleP t;
  double  rn;
  Long    n,nu;
  
  get(&s); pop(); /*h#i(signal:s)Time history input data*/

  t = s->data;

  rn = s->np;
  nu = log(rn+.5)/log(2.);
  n  = exp2(nu);
  
  wt1(t-1,n,1);

  Result(dosignal,s); /*h#=(signal:s)Wavelet transformed data*/
}

/*h#f*/ void sgnlidwt()
/*h# Calculate the inverse discrete wavelet transform (FFT) of a
  h# real-valued time history signal.  The function does not provide
  h# any special treatment for handling signal length. The data must
  h# have a length equal to some power of two.*/

{ SignalP s;
  DoubleP t;
  double  rn;
  Long    n,nu;
  
  get(&s); pop(); /*h#i(signal:s)Time history input data*/

  t  = s->data;
  rn = s->np;
  nu = log(rn+.5)/log(2.);
  n  = exp2(nu);

  wt1(t-1,n,-1);
  
  s->np   = n;
  s->type = 0;
  Result(dosignal,s); /*h#=(signal:s)Wavelet transformed data*/
}

/*h#f*/ void sgnlfetch()
/*h# This command is waiting for further documentation.*/
{ SignalP s;
  DoubleP t;
  Long i,i1,i2,n,freq;
  double  t1;
  
  get(&s); pop(); /*h#i(signal:s)*/
  
  freq = (s->type) & 1;
  t  = s->data;
  t1 = s->t1;
  if (geti1i2(&i1,&n,&t1,s->dt,s->mp)){ /*h#i(real|int:t2|i2)End time -or- # of data points*/
                                        /*h#i(real|int:t1|i1)Starting time -or- index*/
    i2 = i1+n;
    if (i2>(s->np)) i2 = (s->np);
    for (i=i1; i<i2; i++) push(doreal,t+i); Result(doreal,t+(s->np)-1); /*h#o(real:x[i]...x[j])*/

  }
}

/*h#f*/ void sgnlfft()
/*h# Calculate the fast fourier transform (FFT) of a real-valued time
  h# history signal.  The function does not provide any special treatment
  h# for handling signal length. The data must have a length equal to some
  h# power of two.*/

{ SignalP s;
  DoubleP t;
  double  rn;
  Long    n,nu,np;
  
  get(&s); pop(); /*h#i(signal:s)Time history input data*/
  
  t  = s->data;
  np = (s->np)/2;
  
  rn = np;
  nu = log(rn+.5)/log(2.);
  n  = exp2(nu);
  
  if (n!=np){
    printa("The input signal must have a length equal to some power of 2 for an FFT.\n");
    Resultp(dosignal,s);
    dostop(); return;
  }
  
  realfft(t-1,n,1);
  
  n *= 2;
  
  s->np   = n;
  s->dt   = 1.0/((s->dt)*(s->np));
  s->t1   = 0.0;
  s->type = 1;
  Result(dosignal,s); /*h#=(signal:s)Fourier transformed data*/
}

/*h#f*/ void sgnlfft2()
/*h# This command is waiting for further documentation.*/
{ SignalP s;
  DoubleP t;
  double  rn;
  Long    n,n2,i,nu,typ;
  
  get(&s); pop(); /*h#i(signal:s)*/
  
  t   = s->data;
  typ = s->type;
  n   = s->np;
  
  if (!typ){
    printa("fft2 only operates on complex signals.\n");
    dostop(); return;
  }
  
  rn = n;
  nu = log(rn+.5)/log(2.);
  n  = exp2(nu);
  n2 = n>>1;
  rn = n2;
  
  four1(t-1,n2,1);
  for (i=0; i<=n; i++) *(t+i) /= rn;
  
  s->dt   = 1.0/((s->dt)*rn);
  s->t1   = 0.0;
  
  Result(dosignal,s); /*h#=(signal:s)*/
}

/*h#f*/ void sgnlfuzz()
/*h# This function only applies to signals which have been read in from a
  h# "MUST" file.  When a signal has been read in this way, the size of the
  h# quantization is stored with the signal.  For example, some telemetry
  h# data is stored as 8-bit integers, which means that any data value must
  h# be represented by one of only 256 possible discrete levels.  The
  h# quantization is then the distance between any two adjacent levels. If
  h# the signal has this quantization level stored, then the "fuzz"
  h# function adds a uniformly distributed random number to each data
  h# value. This function was originally designed to fix up data for the
  h# estimation of probability density functions.*/

{ SignalP s;
  DoubleP sd;
  double  fuzz,q,q2;
  Long    i,np,nstep;

  get(&s); pop(); /*h#i(signal:s)Time history data*/

  np = s->np;
  q  = s->quant;

  if (q>0.0){
     q2 = q/2.0;
     sd = s->data;
     for(i=0; i<np; i++){
        fuzz = ran1(&randomseed)*q - q2;
        *sd++ += fuzz;
     }
     s->quant = 0.0;
  }
  Result(dosignal,s); /*h#=(signal:s)*/
}

/*h#f*/ void sgnlifft()
/*h# Calculate the inverse fast fourier transform (IFFT) of a
  h# complex-valued frequency domain signal. The signal must be in the same
  h# form as that produced by the FFT function, i.e. it has complex
  h# conjugate symmetry about the Nyquist frequency and hence only the
  h# unique portion up to the Nyquist is included.*/

{ SignalP s;
  DoubleP t;
  double  rn;
  Long    n,nu;
  
  get(&s); pop(); /*h#i(signal:s)*/
  
  t = s->data;
  n = (s->np)/2;
  
  rn = n;
  nu = log(rn+.5)/log(2.);
  n  = exp2(nu);

  realfft(t-1,n,-1);
  
  n *= 2;
  
  s->np   = n;
  s->dt   = 1.0/((s->dt)*(s->np));
  s->type = 0;
  Result(dosignal,s); /*h#=(signal:s)*/
}

/*h#f*/ void sgnlifft2()
/*h# This command is waiting for further documentation.*/
{ SignalP s;
  DoubleP t;
  double  rn;
  Long    m,n,n2,i,nu,typ;
  
  get(&s); pop(); /*h#i(signal:s)*/
  
  t   = s->data;
  typ = s->type;
  n   = s->np;
  m   = s->mp;
  
  rn = n;
  nu = log(rn+.5)/log(2.);
  n  = exp2(nu);
  n2 = n>>1;
  rn = n2;
  
  four1(t-1,n2,-1);
  
  s->dt   = 1.0/((s->dt)*n2);
  s->type = 1;
  Result(dosignal,s); /*h#=(signal:s)*/
}

/*h#f*/ void sgnlifnan()
/*h# Check if a signal contains any nan (not a number) values.*/

{ SignalP s;
  DoubleP t;
  double  r;
  long    i,n,test;

  get(&s); pop(); /*h#i(signal:s)*/

  t  = s->data;
  n = s->np;
  test=0;

  for(i=0; i<n; i++){
     r = *(t+i);
     if(isnan(r)){
        test=1;
        Resultpi(doboolean,&t); /*h#o(boolean:test)result*/
        return;
     }
  }
  Resultpi(doboolean,&test);
}

/*h#f*/ void sgnlnancount()
/*h# Return the number of nan (not a number) values in a signal.*/
{ SignalP s;
  DoubleP t;
  double  r;
  long    i,k,n;

  get(&s); pop(); /*h#i(signal:s)*/

  t = s->data;
  n = s->np;

  k = 0;
  for(i=0; i<n; i++) if(isnan(*(t+i))) k++;

  Resultpi(doint,&k);

}


/*h#f*/ void sgnlimag()
/*h# If an input signal is complex, this function overwrites it with the
  h# imaginary portion.*/

{ SignalP s;
  DoubleP t1,t2;
  double  second;
  Long    i;
  
  get(&s);  /*h#i(signal:s)*/
  
  if (((s->type)&1) != 0){
    pop();
    t1 = t2 = s->data;
    *t1++ = 0.0;
    t2++;
    t2++;
    t2++;
    for (i=2; i<(s->np); i+=2){
      *t1 = *t2;
      t1++;
      t2++;
      t2++;
    }
    *t1=0.0;
    s->np = 1 + ((s->np)/2);
    s->type = 0;
    Result(dosignal,s); /*h#=(signal:s)*/
  }
}

/*h#f*/ void sgnlimax()
/*h# Return the maximum entry of a signal, along with the index to its
  h# location.*/

{ SignalP s;
  DoubleP t;
  double  xmax;
  Long    np,i,imax;
  
  get(&s); pop(); /*h#i(signal:s)*/
  
  np = s->np;
  t  = s->data;
  xmax = -BIG;
  imax = 0;
  for (i=0; i<np; i++) if (*(t+i)>xmax){
    xmax = *(t+i);
    imax = i;
  }
  push   (doint ,&imax);  /*h#o(int:imax)Index to the max value.*/
  Resultpr(doreal,&xmax); /*h#o(real:xmax)The max value*/
}

/*h#f*/ void sgnlimin()
/*h# Return the minimum entry of a signal, along with the index to its
  h# location.*/
{ SignalP s;
  DoubleP t;
  double  xmin;
  Long    np,i,imin;
  
  get(&s); pop(); /*h#i(signal:s)*/
  
  np = s->np;
  t  = s->data;
  xmin = BIG;
  imin = 0;
  for (i=0; i<np; i++) if (*(t+i)<xmin){
    xmin = *(t+i);
    imin = i;
  }
  push   (doint ,&imin);  /*h#o(int:imin)Index to the min value.*/
  Resultpr(doreal,&xmin); /*h#o(real:xmin)The min value.*/
}

/*h#f*/ void sgnlindex()
/*h# This function allows for either writing to or reading from a single
  h# location in a signal.*/

{ SignalP s;
  DoubleP t;
  double  val;
  CharP   use = "index.i signal --- val.r";
  Long    i,n;
  
  chk(1,doint,"index",1,use);
  
  if (AssertStack(2,doint,dosignal,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL)) StackError("signal","index");
  
  get(&s); pop();  /*h#iA3b2(signal:s)*/
  get(&i); pop();  /*h#iA2b1(int:i)*/
  
  t = s->data;
  n = s->np;

  if(i<0) i += n;

  if((i<0)||(i>=n)){
     printa("Signal index is out of range. Stopping.\n");
     dostop();
     return;
  }

  if (!s->type){
    if (storing) {
      get(&val); pop(); /*h#iA1(real:val)*/
      *(t+i) = val;
      storing = 0;
    }
    else { 
      Resultpr(doreal,t+i); /*h#ob1(real:val)*/
    }
  }
}

/*h#f*/ void sgnlinit_n()
/*h# Initialize a signal.*/
{ SignalP s;
  DoubleP t;
  double  dt,t1;
  Long    np,i;
  
  if (AssertStack(4,doreal,doreal,doint,dosignal,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL)) StackError("signal","init");
  
  get(&s);  pop(); /*h#i(signal:s)*/
  get(&np); pop(); /*h#i(int:np)Signal length*/
  get(&t1); pop(); /*h#i(real:t1)Start time*/
  get(&dt); pop(); /*h#i(real:dt)Delta time = 1/sampling rate*/
  
  if (np>(s->mp)) np = s->mp;
  s->type = 0;
  s->dt   = dt;
  s->t1   = t1;
  s->np   = np;
  t = s->data;
  for (i=0; i<np; i++) *(t+i) = 0.0;
  Result(dosignal,s); /*h#=(signal:s)*/
}

/*h#f*/ void sgnlinit_time()
/*h# Initialize a signal, given a start and end time.*/
{ SignalP s;
  DoubleP t;
  double  dt,t1,t2;
  Long    np,i;
  
  if (AssertStack(4,doreal,doreal,doreal,dosignal,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL)) StackError("signal","initt");
  
  get(&s);  pop(); /*h#i(signal:s)*/
  get(&t2); pop(); /*h#i(real:t2)End time*/
  get(&dt); pop(); /*h#i(real:dt)Delta time = 1/sampling rate*/
  get(&t1); pop(); /*h#i(real:t1)Start time*/

  np = 1 + (fabs(t2-t1)+epsilon)/dt;
 
  if (np>(s->mp)) np = s->mp;
  s->type = 0;
  s->dt   = dt;
  s->t1   = t1;
  s->np   = np;
  t = s->data;
  for (i=0; i<np; i++) *(t+i) = 0.0;
  Result(dosignal,s); /*h#=(signal:s)*/
}

/*h#f*/ void sgnlinterp()
/*h# Add a straight line to a signal. The signal must already be
  h# initialized, i.e. the time must already be defined. Then given a
  h# starting and ending point this function will calculate a straight line
  h# interpolation from (x1,y1) to (x2,y2). The interpolation will not
  h# overwrite the signal, but will be added to whatever is contained
  h# there.*/

{ SignalP s;
  DoubleP t;
  double  y1,y2,t1;
  Long    i,i1,np;
  
  if (AssertStack(3,doreal,doreal,dosignal,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL)) StackError("signal","interp");
  
  get(&s);  pop(); /*h#i(signal:s)*/
  get(&y2); pop(); /*h#i(real:y2)y-value at the right end of the interval*/
  get(&y1); pop(); /*h#i(real:y1)y-value at the left end of the interval*/
                   /*h#i(real|int:x2)Real: ending time Int: number of points to affect*/
                   /*h#i(real|int:x1)Real: starting time Int: starting index*/
  t  = s->data;
  np = s->np;
  t1 = s->t1;
  if ((s->type)==0){
    if (geti1i2(&i1,&np,&t1,s->dt,s->mp)){
      for (i=i1; i<(i1+np); i++){
	*(t+i)  += y1+(((i-i1)/(double)(np-1))*(y2-y1));
      }
    }
  }
  Result(dosignal,s); /*h#=(signal:s)*/
}

/*h#f*/ void sgnlinterpXY()
/*h# A piecewise linear function is defined by connecting each point in a
  h# vector (v) with a straight line. Both axes are understood to be on a
  h# log scale. The y-values of the signal (s) are then obtained by
  h# evaluating the function for each of the times defined in the signal.
  h# If any of the signal times fall outside the range defined in the
  h# vector, then these are calculated by extrapolation from the two points
  h# at the appropriate end of the vector.*/

{ SignalP s;
  VectorP v;
  DoubleP xp1,xp2,yp1,yp2,sp,xplast;
  double  XP1,XP2,YP1,YP2,X;
  double  x,t1,t2,dt;
  Long    i,i1,np;
  
  if (AssertStack(2,dovector,dosignal,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL)) StackError("signal","interpXY");
  
  get(&s); pop(); /*h#i(signal:s)Signal with its timing defined*/
  get(&v); pop(); /*h#i(vector:v)Vector containing the interpolation data*/
  
  sp = s->data;
  dt = s->dt;
  np = s->np;
  t1 = s->t1;
  t2 = t1 + ((np-1)*dt);
  if ((dt<=0.0)||(np<=0)) {
    printm("You need to initialize this signal first, to set the");
    printm("start time, sampling rate, and signal length.");
    push(dovector,v);
    Resultp(dosignal,s);
    dostop(); return;
  }
  x   = t1;
  xp1 = xp2 = v->x; xp2++;
  yp1 = yp2 = v->y; yp2++;
  
  XP1 = log(*xp1); 
  YP1 = log(*yp1);
  XP2 = log(*xp2); 
  YP2 = log(*yp2);
  xplast = (v->x)+(v->np)-1;
  
  i1=0;
  if (t1<=0.0){ 
    i1=1;
    sp++;
  }
  
  for(i=i1; i<np; i++){
    X = log(t1+(i*dt));
    while((XP2<X)&&(xp2<xplast)) { 
      XP2 = log(*(++xp2)); YP2 = log(*(++yp2)); 
      XP1 = log(*(++xp1)); YP1 = log(*(++yp1));
    }
    *sp++ += exp((X-XP1) * (YP2-YP1) / (XP2-XP1) + YP1);
  }
  Result(dosignal,s); /*h#=(signal:s)*/
}

/*h#f*/ void sgnlinterpXy()
/*h# A piecewise linear function is defined by connecting each point in a
  h# vector (v) with a straight line. The X-axis is understood to be on a
  h# log scale. The y-values of the signal (s) are then obtained by
  h# evaluating the function for each of the times defined in the signal.
  h# If any of the signal times fall outside the range defined in the
  h# vector, then these are calculated by extrapolation from the two points
  h# at the appropriate end of the vector.*/

{ SignalP s;
  VectorP v;
  DoubleP xp1,xp2,yp1,yp2,sp,xplast;
  double  XP1,XP2,YP1,YP2,X;
  double  x,t1,t2,dt;
  Long    i,i1,np;
  
  if (AssertStack(2,dovector,dosignal,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL)) StackError("signal","interpXy");
  
  get(&s); pop(); /*h#i(signal:s)Signal with its timing defined*/
  get(&v); pop(); /*h#i(vector:v)Vector containing the interpolation data*/
  
  sp = s->data;
  dt = s->dt;
  np = s->np;
  t1 = s->t1;
  t2 = t1 + ((np-1)*dt);
  if ((dt<=0.0)||(np<=0)) {
    printm("You need to initialize this signal first, to set the");
    printm("start time, sampling rate, and signal length.");
    push(dovector,v);
    Resultp(dosignal,s);
    dostop(); return;
  }
  x   = t1;
  xp1 = xp2 = v->x; xp2++;
  yp1 = yp2 = v->y; yp2++;
  
  XP1 = log(*xp1); YP1 = *yp1;
  XP2 = log(*xp2); YP2 = *yp2;
  xplast = (v->x)+(v->np)-1;
  
  i1=0;
  if (t1<=0.0){ 
    i1=1;
    sp++;
  }
  
  for(i=i1; i<np; i++){
    X = log(t1+(i*dt));
    while((XP2<X)&&(xp2<xplast)) { 
      XP2 = log(*(++xp2)); YP2 = *(++yp2); 
      XP1 = log(*(++xp1)); YP1 = *(++yp1);
    }
    *sp++ += (X-XP1) * (YP2-YP1) / (XP2-XP1) + YP1;
  }
  Result(dosignal,s); /*h#=(signal:s)*/
}

/*h#f*/ void sgnlinterpxY()
/*h# A piecewise linear function is defined by connecting each point in a
  h# vector (v) with a straight line. The Y-axis is understood to be on a
  h# log scale. The y-values of the signal (s) are then obtained by
  h# evaluating the function for each of the times defined in the signal.
  h# If any of the signal times fall outside the range defined in the
  h# vector, then these are calculated by extrapolation from the two points
  h# at the appropriate end of the vector.*/

{ SignalP s;
  VectorP v;
  DoubleP xp1,xp2,yp1,yp2,sp,xplast;
  double  XP1,XP2,YP1,YP2,X;
  double  x,t1,t2,dt;
  Long    i,np;
  
  if (AssertStack(2,dovector,dosignal,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL)) StackError("signal","interpxY");
  
  get(&s); pop(); /*h#i(signal:s)Signal with its timing defined*/
  get(&v); pop(); /*h#i(vector:v)Vector containing the interpolation data*/
  
  sp = s->data;
  dt = s->dt;
  np = s->np;
  t1 = s->t1;
  t2 = t1 + ((np-1)*dt);
  if ((dt<=0.0)||(np<=0)) {
    printm("You need to initialize this signal first, to set the");
    printm("start time, sampling rate, and signal length.");
    push(dovector,v);
    Resultp(dosignal,s);
    dostop(); return;
  }
  x   = t1;
  xp1 = xp2 = v->x; xp2++;
  yp1 = yp2 = v->y; yp2++;
  
  XP1 = *xp1; YP1 = log(*yp1);
  XP2 = *xp2; YP2 = log(*yp2);
  
  xplast = (v->x)+(v->np)-1;
  for(i=0; i<np; i++){
    X = t1+(i*dt);
    while((XP2<X)&&(xp2<xplast)) { 
      XP2 = *(++xp2); YP2 = log(*(++yp2)); 
      XP1 = *(++xp1); YP1 = log(*(++yp1));
    }
    *sp++ += exp((X-XP1) * (YP2-YP1) / (XP2-XP1) + YP1);
  }
  Result(dosignal,s); /*h#=(signal:s)*/
}

/*h#f*/ void sgnlinterpxy()
/*h# A piecewise linear function is defined by connecting each point in a
  h# vector (v) with a straight line. The y-values of the signal (s) are
  h# then obtained by evaluating the function for each of the times defined
  h# in the signal.  If any of the signal times fall outside the range
  h# defined in the vector, then these are calculated by extrapolation from
  h# the points at the appropriate end of the vector.*/

{ SignalP s;
  VectorP v;
  DoubleP xp1,xp2,yp1,yp2,sp,xplast;
  double  x,t1,t2,dt;
  Long    i,np;
  
  if (AssertStack(2,dovector,dosignal,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL)) StackError("signal","interpxy");
  
  get(&s); pop(); /*h#i(signal:s)Signal with its timing defined.*/
  get(&v); pop(); /*h#i(vector:v)Vector containing the interpolation data.*/
  
  sp = s->data;
  dt = s->dt;
  np = s->np;
  t1 = s->t1;
  t2 = t1 + ((np-1)*dt);
  if ((dt<=0.0)||(np<=0)) {
    printm("You need to initialize this signal first, to set the");
    printm("start time, sampling rate, and signal length.");
    push(dovector,v);
    Resultp(dosignal,s);
    dostop(); return;
  }
  x   = t1;
  xp1 = xp2 = v->x; xp2++;
  yp1 = yp2 = v->y; yp2++;
  xplast = (v->x)+(v->np)-1;
  for(i=0; i<np; i++){
    x = t1 + (i*dt);
    while(((*xp2<x)&&(xp2<xplast))||(*xp1 == *xp2)) { 
      xp2++; yp2++; 
      xp1++; yp1++;
    }
    *sp++ += (x-(*xp1)) * ((*yp2)-(*yp1)) / ((*xp2)-(*xp1)) + (*yp1);
  }
  Result(dosignal,s); /*h#=(signal:s)*/
}

/*h#f*/ void sgnlinsert()
/*h# Insert a new point into a signal.*/
{ SignalP s;
  DoubleP data,dp;
  Long    i,mp,np,pos;
  double  val;

  get(&s);   pop(); /*h#i(signal:s)*/
  get(&pos); pop(); /*h#i(int:pos)*/
  get(&val); pop(); /*h#i(real:val)*/

  mp = s->mp;
  np = s->np;

  if(np>=mp){
     printf("Signal already full in <insert>\n");
     dostop();
     return;
  }
  (s->np)++;

  dp = s->data + np;
  for(i=pos; i<np; i++){ *dp = *(dp-1); dp--; }
  *dp = val;

  Result(dosignal,s); /*h#=(signal:s)*/

}

/*h#f*/ void sgnlintg()
/*h# Integrate a signal using the trapezoidal rule.*/
{ SignalP s;
  DoubleP data,dp;
  double h2,sum,s1,r,first;
  Long np,i;
 
  get(&s); pop(); /*h#i(signal:s)*/
 
  h2   = s->dt/2;
  np   = s->np;
  data = s->data;

  dp    = data;
  sum   = 0.0;

  for (i=1; i<np; i++){
     dp        = data;
     r         = *dp++;
     r        += *dp;
     r        *= h2;
     *(data++) = sum;
     sum      += r;
  }
  *data = sum;

  Result(dosignal,s); /*h#=(signal:s)*/
}

/*h#f*/ void sgnlinv()
/*h# Calculate the inverse (1/xi) of each point (xi) of a signal.*/
{ SignalP s1;
  Long    i,np;
  DoubleP t1;
  double  cd,r;
  
  get(&s1); pop(); /*h#i(signal:s)*/
  np = s1->np;
  t1 = s1->data;
  if ((s1->type) == 0)
    for (i=0; i<np; i++){
      r = *(t1+i);
      if (r==0.0) r=SMALL;
      *(t1+i) = 1.0/r;
    }
  else
    for (i=0; i<np; i+=2){
      cd = sq(*(t1+i))+sq(*(t1+i+1));
      if (cd==0.0) cd = SMALL;
      *(t1+i)   =  *(t1+i)/cd;
      *(t1+i+1) = -*(t1+i+1)/cd;
    }
  Result(dosignal,s1); /*h#=(signal:s1)*/
}

/*h#f*/ void sgnllookup()
/*h# Return the y-value in a signal associated with a given time. If the
  h# time falls between two points in the signal, then the y-value is
  h# calculated by linear interpolation. If the time is outside the range
  h# of the signal, then the y-value is obtained by linear extrapolation.*/

{ SignalP s;
  DoubleP d;
  double t,t1,dt,d1,d2,data,ta,tb;
  Long   i1,i2,np;
  
  if (AssertStack(2,doreal,dosignal,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL)) StackError("signal","lookup");
  
  get(&s); pop(); /*h#i(signal:s)*/
  get(&t); pop(); /*h#i(real:t)The to look up in s*/
  
  t1 = s->t1;
  dt = s->dt;
  np = s->np;
  d  = s->data;

  if(np==1){
     data = *d;
  }
  else{
     i1 = floor((t-t1)/dt);
  
     if (i1<0)      i1=0;
     if (i1>(np-2)) i1 = np-2;
     i2 = i1+1;
  
     ta = t1 + (i1*dt);
     tb = t1 + (i2*dt);
  
     d1 = *(d+i1);
     d2 = *(d+i2);
  
     data = d1+((t-ta)*(d2-d1)/(tb-ta));
  }
  
  Resultpr(doreal,&data); /*h#o(real:data)The calculated y-value*/
}

/*h#f*/ void sgnlmavg()
/*h# Overwrite a signal with a moving average of its contents.*/
{ SignalP s1;
  DoubleP t1;
  Long    i,j,npi,navg,na,np,n,nstep;
  double  cd,r,sum;
  char st[KSTR];
  
  if (AssertStack(3,doint,doint,dosignal,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL)) StackError("signal","mavg");
  
  get(&s1);    pop(); /*h#i(signal:s)*/
  get(&nstep); pop(); /*h#i(int:nstep)Number of points to the next moving average*/
  get(&navg);  pop(); /*h#i(int:navg)Number of points to average*/

  np = s1->np;
  t1 = s1->data;
  if ((s1->type) == 0){
    n=0;
    for (i=na; i<(np-na); i+=nstep){
      sum = 0.;
      for (j= -na; j<= na; j++) sum += *(t1+i+j);
      sum /= ((na*2.)+1.);
      *(t1+n) = sum;
      n++;
    }
    s1->np = n;
    s1->t1 += na*(s1->dt);
    s1->dt *= nstep;
    Result(dosignal,s1); /*h#=(signal:s1)*/
  }
}

/*h#f*/ void sgnlmax()
/*h# Return the maximum value of a signal.*/
{ SignalP s;
  DoubleP t;
  double  xmax,rx;
  Long    np,i;
  
  get(&s); pop(); /*h#i(signal:s)*/
  
  np = s->np;
  t  = s->data;
  xmax = -BIG;
  for (i=0; i<np; i++){
     rx = *(t+i);
     if(!isnan(rx)){
        if (rx>xmax) xmax = rx;
     }
  }
  Resultpr(doreal,&xmax); /*h#o(real:xmax)The maximum.*/
}

/*h#f*/ void sgnlmean()
/*h# Return the mean value of a signal.*/
{ SignalP s;
  DoubleP dp;
  double  x,sum,r;
  Long np,i,k;
  Long  type;
  
  get(&s); pop(); /*h#i(signal:s)*/
  
  k    = 0;
  np   = s->np;
  type = s->type;
  dp   = s->data;
  if (type==0){
    sum = 0.0;
    for (i=0; i<np; i++){
       r = *(dp+i);
       if(!isnan(r)){ sum  += r; k++; }
    }
    x = sum/k;
    Resultpr(doreal,&x); /*h#o(real:x)The calculated mean value.*/
  }
}

/*h#f*/ void sgnlmin()
/*h# Return the minimum value of a signal.*/
{ SignalP s;
  DoubleP t;
  double  xmin,rx;
  Long    np,i;
  
  get(&s); pop(); /*h#i(signal:s)*/
  
  np = s->np;
  t  = s->data;
  xmin = BIG;
  for (i=0; i<np; i++){
     rx = *(t+i);
     if(!isnan(rx)){
        if (rx<xmin) xmin = rx;
     }
  }
  Resultpr(doreal,&xmin); /*h#o(real:xmin)The minimum value*/
}

/*h#f*/ void sgnlmpad()
/*h# Pad a signal by inserting zeroes into the middle.*/
{ SignalP s;
  Long   nu;
  
  if (AssertStack(2,doint,dosignal,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL)) StackError("signal","mpad");
  
  get(&s);  pop(); /*h#i(signal:s)*/
  get(&nu); pop(); /*h#i(int:nu)2^nu = final size of the signal*/
  mpad(s,nu);
  Result(dosignal,s); /*h#=(signal:s)*/
}

/*h#f*/ void sgnlmul()
/*h# Multiply a signal either by a scalar, or by another signal.
  h# If multiplied by another signal, the signals are multiplied
  h# term by term.*/
{ SignalP s1,s2;
  Long    i,np;
  DoubleP t1,t2;
  double  r,re,im;
  
  if (AssertItem(1,2,doreal,dosignal,NL,NL,NL)) StackError("signal","*");
  
  get(&s2); pop();    /*h#ia2b2(signal:s2)Signal to be multiplied*/
  if (test(0,dosignal)){
    get(&s1); pop();        /*h#ia1(signal:s1)Signal multiplier*/
    sgnlCompatible(s1,s2);
    np = s1->np;
    if (np>(s2->np)) np = s2->np;
    t2 = s2->data;
    t1 = s1->data;
    if ((s1->type) == 0){
      for (i=0; i<np; i++) *(t2+i) = *(t2+i)*(*(t1+i));
    } else {
      for (i=2; i<np; i+=2){
	re = (*(t1+i)  *(*(t2+i))) - (*(t1+i+1)*(*(t2+i+1)));
	im = (*(t1+i+1)*(*(t2+i))) + (*(t1+i)  *(*(t2+i+1)));
	*(t2+i)   = re;
	*(t2+i+1) = im;
      }
      *t2 = (*t1)*(*t2);
      *(t2+1) = (*(t1+1)) * (*(t2+1));
    }
    Result(dosignal,s2); /*h#=a1b1(signal:s2)*/
  }
  else { 
    if (cnvreal(0,&r)){      /*h#ib1(real:r)Scalar multiplier*/
      pop();
      np = s2->np;
      t2 = s2->data;
      for (i=0; i<np; i++)  *(t2+i) = *(t2+i) * r;
      Result(dosignal,s2);
    }
    else{
      printa("Unable to do this multiplication.\n");
      dostop(); return;
    }
  }
}

/*h#f*/ void sgnloffset()
/*h# This command is waiting for further documentation.*/
{ SignalP s;

  get(&s); pop(); /*h#i(signal:s)*/

  Resultpi(doint,&(s->offset)); /*h#o(int:offset)*/
}

/*h#f*/ void sgnlpad()
/*h# Pad a signal with zeroes, which are appended to the end of the
  h# signal. The signal is also multiplied by a factor. */

{ SignalP s;
  Long   m;
  
  if (AssertStack(2,doint,dosignal,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL)) StackError("signal","pad");
  
  get(&s); pop(); /*h#i(signal:s)*/
  get(&m); pop(); /*h#i(int:m)New signal length*/
  
  sgnlpad1(s,m);
  Result(dosignal,s); /*h#=(signal:s)*/
}

/*###*/ void sgnlpad1(s,m)
     SignalP s;
     Long   m;
{ DoubleP t;
  Long   i,n;
  double  factor;
  if (m>(s->mp)) m=(s->mp);
  t = s->data;
  n = s->np;
  factor = (double)m/(double)(n);
  for (i=0; i<n; i++) *(t+i) *= factor;
  for (i=n; i<m; i++) *(t+i)  = 0.0;
  s->np = m;
}

/*h#f*/ void sgnlphderiv()
/*h# This command is waiting for further documentation.*/
{ SignalP s;
  DoubleP t,t2;
  double dt,a,b,c,size,accum;
  Long np,i,ns;

  if (AssertStack(2,doreal,dosignal,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL)) StackError("signal","phasederive");

  get(&s);    pop(); /*h#i(signal:s)*/
  get(&size); pop(); /*h#i(real:size)*/

  dt = s->dt;
  np = s->np;
  t  = s->data;
  s->t1 += dt/2.;
  accum=0.0;
  for (i=1; i<np; i++){
     a     = *t;
     b     = *(t+1);
     c     = fmod(((a+pi2)-b),pi);
     accum += c/dt;
     *t    =  accum; 
     t++;
  }
  ns = size/dt;
  t  = s->data;
  t2 = t+ns;
  for (i=1; i<(np-ns); i++){
     *t = (*(t+ns) - *t)/(pi2*size);
  }
  s->np -= ns+1;
  s->t1 += size/2.;
  Result(dosignal,s); /*h#=(signal:s)*/
}

/*h#f*/ void sgnlpolar()
/*h# Conver a complex signal from rectangular coordinates to
  h# polar coordinates.*/
{ SignalP s;
  DoubleP t;
  double  re,im;
  Long    i;
  
  get(&s); /*h#i(signal:s)*/
  
  if (((s->type)&1) != 0){
    pop();
    t = s->data;
    for (i=2; i<(s->np); i+=2){
      re  = *(t+i);
      im  = *(t+i+1);
      *(t+i)   =  sqrt(re*re+im*im);
      *(t+i+1) =  thetaz(re,im);
    }
/*
    *t     = fabs(*t);
    *(t+1) = fabs(*(t+1)); 
*/
    Result(dosignal,s); /*h#=(signal:s)*/
  } 
  else {
     printa("\"polar\" - Requires a frequency domain signal.\n");
     dostop(); return;
  }
}

/*h#f*/ void sgnlpsdband()
/*h# Integrate a signal containing a PSD function over a subset of frequencies. */

{ SignalP s1;
  DoubleP data1;
  Long    i,j,ja,jb,np1;
  double  fmax;
  double  fa,fb,far,fbr,dt1;
  double  bandlvl,result;
  double  y1,y2,da,d;

  if (AssertStack(3,doreal,doreal,dosignal,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL)) StackError("signal","psdband");

  get(&s1); pop(); /*h#i(signal:s1)Signal containing the PSD */
  get(&fb); pop(); /*h#i(real:fb) Ending frequency           */
  get(&fa); pop(); /*h#i(real:fa) Starting frequency         */

  dt1   = s1->dt;
  np1   = s1->np;
  data1 = s1->data;

  fmax = dt1*(np1-1);

  if(fb>fmax) fb = fmax;
  if(fa<0.0 ) fa = 0.0;
  if(fb<=fa)  fb = fmax;

  ja   = fa/dt1;
  jb   = fb/dt1;

  if((fa/dt1)>ja) ja++;

  bandlvl = 0.0;
  for(j=(ja+1); j<jb; j++) bandlvl += *(data1+j);
  bandlvl += (*(data1+ja) + *(data1+jb))/2.0;
  bandlvl *= dt1;

  far  = ja*dt1;
  fbr  = jb*dt1;

  if(fa<far){
     y1 = *(data1+ja-1);
     y2 = *(data1+ja);
     da = far-fa;
     bandlvl += (da*y2)-((da*da)/(2*dt1))*(y2-y1);
  }

  if(fbr<fb){
     y1 = *(data1+jb+1);
     y2 = *(data1+jb);
     da = fb-fbr;
     bandlvl += (da*y2)-((da*da)/(2*dt1))*(y2-y1);
  }

  result = bandlvl/(fb-fa);

  Resultpr(doreal,&result); /*h#=(real:result)*/
}

/*h#f*/ void sgnlpsdrms()
/*h# Integrate a power spectral density (PSD) function to calculate the
  h# overall rms of a signal.*/

{ SignalP s;
  DoubleP t;
  double  df,sum,re,im;
  Long    np,i;
  Long    type;
  
  get(&s); pop();  /*h#i(signal:s)PSD function - a frequency domain signal*/

  np   = s->np;
  type = s->type;
  t    = s->data;
  df   = s->dt;
  if (type==1){
    sum = 0.0;
    re= *t;        im = *(t+1);    sum =sqrt((re*re)+(im*im));
    re= *(t+np-2); im = *(t+np-1); sum+=sqrt((re*re)+(im*im));
    sum /= 2.;
    for (i=2; i<(np-2); i+=2){
      re   = *(t+i);
      im   = *(t+i+1);
      sum += sqrt((re*re)+(im*im));
    }
    sum = sqrt(sum*df);
    Resultpr(doreal,&sum);
  }
  else{
    sum = ((*t)+(*(t+np-1)))/2.0;
    t++;
    for (i=1; i<(np-1); i++) sum += *t++;
    sum = sqrt(sum*df);
    Resultpr(doreal,&sum); /*h#o(real:rms)Overall rms level*/
  }
}

/*h#f*/ void sgnlput()
/*h# Fill a signal with real numbers retrieved from the stack. Real values 
  h# are retrieved until a non-real value is encountered.*/

{ SignalP s;
  DoubleP t;
  Long    i,n;
  
  if (AssertStack(2,doreal,dosignal,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL)) StackError("signal","put");
  
  get(&s);       pop(); /*h#i(signal:s)Signal to receive the data.*/
  get(&(s->dt)); pop(); /*h#i(real:dt)Delta t (1/sample rate)*/
  
  n=0.0;
  while (test(n,doreal)) n++;
  s->type = 0;
  s->np   = n;
  s->t1   = 0.0;
  t = s->data;
  for (i=n-1; i>=0; i--) { get(t+i); pop(); } /*h#i(real:x..x)Real numbers*/
  pop();                                      /*h#i(any:marker)Non-real marker*/
  Result(dosignal,s); /*h#=(signal:s)*/
}

/*h#f*/ void sgnlputvalue()
/*h# Append a real value to the end of a signal, if there is space for
  h# it. The size of the signal is incremented by one.*/

{ SignalP s;
  DoubleP t;
  double  d;
  Long    i,m,n;
  
  if (AssertStack(2,doreal,dosignal,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL)) StackError("signal","putvalue");
  
  get(&s); pop(); /*h#i(signal:s)Signal to receive the data*/
  get(&d); pop(); /*h#i(real:d)Real data value*/
  
  m = s->mp;
  n = s->np;
  t = s->data;

  if(n>=m){
     printf("Signal is full\n");
     dostop();
     return;
  }
  if(n==0){
     s->t1 = 0.0;
     s->dt = 1.0;
  }
  *(t+n) = d;
  (s->np)++;
  Result(dosignal,s); /*h#=(signal:s)*/
}

/*h#f*/ void sgnlquantile()
/*h# Obtain a given quantile (or percentile) level of a signal.  The signal
  h# is first sorted, and each data value is then mapped to occupy an equal
  h# space between zero and one. The corresponding quantile level is then
  h# obtained by linear interpolation.*/

{ SignalP s;
  DoubleP t,t2,ta,tb;
  double  per,ri,frac,x,old,new;
  double  r1,r2,rx;
  Long    np,i,i1,i2,type;

  if (AssertStack(2,doreal,dosignal,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL)) StackError("signal","quantile");

  get(&s);   pop(); /*h#i(signal:s)*/
  get(&per); pop(); /*h#i(real:per)Percentile (between 0 and 1)*/

  np   = s->np;
  type = s->type;
  t    = s->data;

  if(per>1.0) per = 1.0;
  if(per<0.0) per = 0.0;

  ta   = t;
  tb   = t+1;
  for(i=1; i<np; i++){
     if(*ta > *tb){
        push(dosignal,s);
        sort();
        break;
     } 
     ta++;
     tb++;
  }

  r2 = exp((log(0.5)/np));
  r1 = 1.0-r2;
  ri = (np-1.0)*(per-r1)/(r2-r1);

  i1 = ri;

  if(i1<0)      i1 = 0;
  if(i1>(np-2)) i1 = np-2;

  i2   = i1+1;
  frac = ri-i1;

  x = frac*(t[i2]-t[i1]) + t[i1];

  Resultpr(doreal,&x); /*h#o(real:x)Data value in "s" corresponding to "per"*/
}

/*h#f*/ void sgnlreal()
/*h# Overwrite a complex-value signal with the real part.*/
{ SignalP s;
  DoubleP t1,t2;
  double  last;
  Long i;
  
  get(&s); pop(); /*h#i(signal:s)*/
  
  if (((s->type)&1) != 0){
    t1 = t2 = s->data;
    last = *(t1+1);
    for (i=0; i<(s->np); i+=2){
      *t1 = *t2;
      t1++;
      t2++;
      t2++;
    }
    *t1 = last;
    s->np = 1 + (s->np)/2;
    s->type = 0;
    Result(dosignal,s); /*h#=(signal:s)*/
  }
}

/*h#f*/ void sgnlrect()
/*h# Convert a complex valued signal from polar to rectangular coordinates.*/
{ SignalP s;
  DoubleP t;
  double  rad,theta;
  Long i;

  get(&s); /*h#i(signal:s)*/

  if (((s->type)&1) != 0){
     pop();
     t = s->data;
     for (i=2; i<(s->np); i+=2){
        rad      = *(t+i);
        theta    = *(t+i+1);
        *(t+i)   = cos(theta)*rad;
        *(t+i+1) = sin(theta)*rad;
     }
     Result(dosignal,s); /*h#=(signal:s)*/
  } 
  else {
     printa("\"rect\" - Requires a frequency domain signal.\n");
     dostop(); return;
  }
}

/*h#f*/ void sgnlremove()
/*h# Remove a point from a signal.*/
{ SignalP s;
  DoubleP data,dp;
  Long    i,np,pos;
  double  val;

  get(&s);   pop(); /*h#i(signal:s)*/
  get(&pos); pop(); /*h#i(int:pos)*/

  np = s->np;

  if(pos>=np){
     printf("Position not found in the signal in <remove>\n");
     dostop();
     return;
  }

  dp = s->data + pos;
  for(i=pos; i<np; i++){ *dp = *(dp+1); dp++; }
  (s->np)--;

  Result(dosignal,s); /*h#=(signal:s)*/

}

/*h#f*/ void sgnlreset()
/*h# For a signal that has been reduced with the "subset" command,
  h# restore the original signal.*/
{ SignalP s;
  
  get(&s); pop(); /*h#i(signal:s)*/
  
  if(s->subset){
     s->subset = 0;
     s->np    += (s->mp_r)-(s->mp);
     s->np     = max((s->np),(s->np_r));
     s->t1     = s->t1_r;
     s->dt     = s->dt_r;
     s->mp     = s->mp_r;
     s->data   = s->data_r;
     s->offset = s->offset_r;
     s->np_r   = 0;
  }
  Result(dosignal,s); /*h#=(signal:s)*/
}


/*h#f*/ void sgnlresolve()
/*h# Replace a signal with max/min values within segments of the
  h# signal. This is used for plotting signals with large quantities of
  h# data. The segments are typically the width of a pixel on the printer.*/

{ SignalP s;
  DoubleP t;
  double size,ppblock,ymin,ymax,d,dt,t1,t2,xo,xm;
  Long   np,nblocks,i,j,j1,j2,imin,imax;

  if (AssertStack(4,doreal,doreal,doreal,dosignal,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL)) StackError("signal","resolve");

  get(&s);    pop(); /*h#i(signal:s)*/
  get(&size); pop(); /*h#i(real:size)Width (in inches) available for plotting*/
  get(&xm);   pop(); /*h#i(real:xm)Max x-value on the x-axis*/
  get(&xo);   pop(); /*h#i(real:xo)Min x-value on the x-axis*/

  t       = s->data;
  dt      = s->dt;
  np      = s->np;
  t1      = s->t1;
  t2      = t1 + (np*dt);
  nblocks = ((t2-t1)*size*dpi)/(xm-xo);
  ppblock = (xm-xo)/(dt*size*dpi);
  if (ppblock>2.0){
     for (i=0; i<nblocks; i++){
        j1 = i*ppblock;
        j2 = (i+1)*ppblock;
        ymin = ymax = *(t+j1);
        imin = imax = 0;
        for (j=(j1+1); j<=j2; j++){
           d = *(t+j);
           if (d<ymin) { ymin=d; imin=j; }
           if (d>ymax) { ymax=d; imax=j; }
        }
        if (imin<imax){
           *(t+(2*i))   = ymin;
           *(t+(2*i)+1) = ymax;
        }
        else{
           *(t+(2*i))   = ymax;
           *(t+(2*i)+1) = ymin;
        }
     }
     s->dt *= (ppblock/2.0);
     s->t1 -= (s->dt)*0.5;
     s->np  = 2*nblocks;
  }
  Result(dosignal,s); /*h#=(signal:s)*/
}

/*h#f*/ void sgnlreverse()
/*h# Replace a signal with its contents in reversed order.*/
{ SignalP s;
  DoubleP s1,s2;
  double  a,b;
  Long    i,np;
  
  get(&s); pop(); /*h#i(signal:s)*/
  
  np = s->np;
  s1 = s->data;
  s2 = s->data + np - 1;
  
  for (i=0; i<((np+1)/2); i++){
    a     = *s1;
    b     = *s2;
    *s1++ = b;
    *s2-- = a;
  }
  
  Result(dosignal,s); /*h#=(signal:s)*/
}

/*h#f*/ void sgnlrms()
/*h# Calculate the RMS of a signal. This is obtained by first squaring each
  h# point in the signal, calculating the average, and then taking the
  h# square root. Note that the mean is not first subtracted from the
  h# signal.*/
{ SignalP s;
  DoubleP t;
  double  x,sum,sum2,re,im,rx;
  Long    np,i,k,type;
  
  get(&s); pop(); /*h#i(signal:s)*/
  
  np   = s->np;
  type = s->type;
  t    = s->data;
  if (type==0){
    sum2 = 0.0;
    k    = 0;
    for (i=0; i<np; i++){
      rx =*(t+i);
      if(!isnan(rx)){
         sum2 += sq(rx);
         k++;
      }
    }
    x = sqrt(sum2/k);
    Resultpr(doreal,&x);
  }
  else{
    sum = 0.0;
    re= *t;        im= *(t+1);    sum =(re*re)+(im*im);
    re= *(t+np-2); im= *(t+np-1); sum+=(re*re)+(im*im);
    for (i=2; i<(np-2); i+=2){
      re   = *(t+i);
      im   = *(t+i+1);
      sum += 2.0*((re*re)+(im*im));
    }
    re  = *(t);   sum += 2.0*(re*re);
    re  = *(t+1); sum += 2.0*(re*re);
    sum = sqrt(sum);
    Resultpr(doreal,&sum); /*h#o(real:rms)RMS level of the signal*/
  }
}

/*h#f*/ void sgnlrotate()
/*h# Rotate a signal. Data values are shifted to the right by n
  h# positions. Values that would be shifted off the end of the signal are
  h# then moved to the start of the signal.*/
{ SignalP s;
  DoubleP a,b,t;
  Long   i,n,n2,np;

  if (AssertStack(2,doint,dosignal,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL))
     StackError("signal","rotate");

  get(&s); pop(); /*h#i(signal:s)*/
  get(&n); pop(); /*h#i(int:n)Number of positions to shift*/

  np = s->np;

  if((t=(DoubleP)malloc(np*sizeof(double)))==NULL){
     printf("Unable to allocate memory in <rotate>.\n");
     dostop(); return;
  }

  if(n<0) n += np;

  a  = s->data;
  b  = t+n;
  n2 = np-n;
  i  = 0;
  while((i++)<n2) *b++ = *a++;  b=t; i--; 
  while((i++)<np) *b++ = *a++;  b=t; a = s->data; i=0;
  while((i++)<np) *a++ = *b++;
  free(t);
  Result(dosignal,s); /*h#=(signal:s)*/
}

/*h#f*/ void sgnlsdev()
/*h# Calculate the standard deviation of a signal. This is equivalent to
  h# the "rms" function, but the mean is subtracted out.*/

{ SignalP s;
  DoubleP t;
  double  x,sum,sum2,a,re,im,r;
  Long    np,i,k;
  Long    type;
  
  get(&s); pop(); /*h#i(signal:s)*/
  
  np   = s->np;
  type = s->type;
  t    = s->data;
  k    = 0;
  if (type==0){
    sum = sum2 = 0.0;
    for (i=0; i<np; i++){
      r = *(t+i);
      if(!isnan(r)){
        sum  += *(t+i);
        sum2 += sq(*(t+i));
        k++;
      }
    }
    a = k*((sum2/k)-(sq(sum/k)))/(k-1);
    if (a>0.0) x=sqrt(a); else x=0.0; 
    Resultpr(doreal,&x); /*h#o(real:sigma)Standard deviation*/
  }
  else{
    sum = 0.0;
    re= *t;        im= *(t+1);    sum =(re*re)+(im*im);
    re= *(t+np-2); im= *(t+np-1); sum+=(re*re)+(im*im);
    for (i=2; i<(np-2); i+=2){
      re   = *(t+i);
      im   = *(t+i+1);
      sum += 2.0*((re*re)+(im*im));
    }
    re  = *(t+1);
    sum += 2.0*(re*re);
    if (sum>0.0) sum = sqrt(sum); else sum = 0.0;
    Resultpr(doreal,&sum);
  }
}

/*h#f*/ void sgnlselect()
/*h# Return the kth smallest value in a signal. The input
     signal will be rearranged.*/
{ SignalP       s;
  DoubleP       arr;
  ULong          i,j,k,l,n,ir,mid;
  double        rk,rf,a,tempr;
  double        r1,r2,r;
 
  if (AssertItem(0,1,dosignal,NL,NL,NL,NL))  StackError("signal","select");
  if (AssertItem(1,2,doreal,doint,NL,NL,NL)) StackError("signal","select");

  get(&s);  pop(); /*h#i(signal:s)*/

  if (!AssertItem(0,1,doreal,NL,NL,NL,NL)){
    get(&rk); pop(); /*h#i(real:k)*/
    rk += 1.0;
    k   = rk;
    rf  = rk-(double)k;
  }
  else{
    get(&k); pop();
    k++;
    rk = (double)k;
    rf = 0.0;
  }

  arr = (s->data)-1;
  n   = s->np;

  if((rk<1.0)||(rk>(double)n)){
    printf("Your index is out of range in <select>.\n");
    dostop();
  }

  l  = 1;
  ir = n;

  for(;;){
    if(ir <= l+1){
      if((ir == l+1)&&(arr[ir]<arr[l])){
        SWAP(arr[l],arr[ir]);
      }
      if(rf == 0.0){
        Resultpr(doreal,&(arr[k])); /*h#=(real:r)*/
      }else{
        r1 = arr[k];
        r2 = arr[k+1];
        for(i=k+2; i<=n; i++){
          r = arr[i];
          if(r<r2) r2 = r;
        }
        r = r1 + rf*(r2-r1);
        Resultpr(doreal,&r);
      }
      return;
    }
    else{
      mid = (l+ir)>>1;
      SWAP(arr[mid],arr[l+1]);
      if(arr[l+1]>arr[ir]){
        SWAP(arr[l+1],arr[ir]);
      }
      if(arr[l]>arr[ir]){
        SWAP(arr[l],arr[ir]);
      }
      if(arr[l+1]>arr[l]){
        SWAP(arr[l+1],arr[l]);
      }
      i = l+1;
      j = ir;
      a = arr[l];
      for(;;){
        do i++; while(arr[i]<a);
        do j--; while(arr[j]>a);
        if(j<i) break;
        SWAP(arr[i],arr[j]);
      }
      arr[l] = arr[j];
      arr[j] = a;
      if(j>=k) ir = j-1;
      if(j<=k) l=i;
    }
  }
}

/*h#f*/ void sgnlselectpdf()
/*h# Build an empirical cumulative distribution function.*/
{ SignalP s;
  DoubleP dp;
  double  r,sum1,sum2;
  Long np,i,i1,i2;
 
  if (AssertStack(2,doreal,dosignal,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL)) StackError("signal","selectpdf");

  get(&s); pop(); /*h#i(signal:s)*/
  get(&r); pop(); /*h#i(real:r)*/
 
  np   = s->np;
  dp   = s->data;

  sum1 = 0.0;
  for (i=0; i<np; i++){
     sum1 += *dp++;
  }
  r *= sum1;

  dp   = s->data;
  sum1 = 0.0;
  sum2 = 0.0;
  i2   = 0;
  while(r>sum2){
     sum1 = sum2;
     sum2 += *dp++;
     i2++;
  }
  i1 = i2-1;

  dp = s->data;
  r  = i1 + (r-sum1)/(sum2-sum1);

  Resultpr(doreal,&r); /*h#=(real:r)*/
}

/*h#f*/ void setdwt()
{ Long n;

  get(&n); pop(); /*h#i(int:n)0:daub4, 4:daub4, 12:daub12, 20:daub20*/

  if(n==0){
     wtstep = daub4;
  }
  else if((n==4)||(n==12)||(n==20)){
     pwtset(n);
     wtstep = pwt;
  }
  else{
     printf("Unavailable option in setdwt.\n");
     printf("Available values are {0,4,12,20}.\n");
     dostop();
     return;
  }
}

/*h#f*/ void sgnlshow()
/*h# Display the contents of a signal to the screen. The display is in
  h# two columns (time, data), and the format of both is determined by the
  h# commands "fix" or "sci".*/

{ SignalP s;
  DoubleP t;
  double  t1;
  Long    i1,i2,i;
  char    st[KSTR],form[KSTR];
  
  get(&s); pop(); /*h#i(signal:s)*/
  
  if (test(0,doreal)){
    get(&t1);  pop();
    i1 = (t1-(s->t1))/(s->dt);}
  else { if (test(0,doint)){
    get(&i1);  pop();}
  else i1 = 0; }
  
  if (nfix>=0) sprintf(form,"%%ld %%.%ldlf %%.%ldlf\n", nfix, nfix);
  else         sprintf(form,"%%ld %%.%ldle %%.%ldle\n",-nfix,-nfix);
  
  if (i1<0) i1 = 0;
  i2 = (s->np);
  t = s->data;
  if (((s->type)&1)==0){
    for (i=i1; i<i2; i++){
      sprintf(st,form,i,i*(s->dt)+(s->t1),*(t+i));
      if (printm(st)) return;
    }
  }
  else {
    if (i1==0){
      sprintf(st,"%d   %lf   %lf\n",0,s->t1,*t);
      printm(st);
      i1++;
    }
    if (i2==(s->np)){
      for (i=(2*i1); i<(i2-1); i+=2){
	sprintf(st,"%ld   %lf   %lf   %lf\n"
		,i/2,(i/2)*(s->dt)+(s->t1),*(t+i),*(t+i+1));
	if (printm(st)) return;
      }
      sprintf(st,"%ld   %lf   %lf\n",i2/2,(i2/2)*(s->dt)+(s->t1),*(t+1));
      if (printm(st)) return;
    }
    else{
      for (i=(2*i1); i<i2; i+=2){
	sprintf(st,"%ld   %lf   %lf   %lf\n"
		,i/2,(i/2)*(s->dt)+(s->t1),*(t+i),*(t+i+1));
	if (printm(st)) return;
      }
    }
  }
}

/*h#f*/ void sgnlshuffle()
/*h# Shuffle, or permute, the contents of a signal. */
{ SignalP s;
  DoubleP t;
  double  r;
  ULong   i,j,n;
  double *rp;
  DoubleP xdata,ydata;
  
  get(&s); pop(); /*h#i(signal:s)*/
  
  t  = s->data;
  n  = s->np;

  xdata = (double*)malloc(n*sizeof(double));
  ydata = (double*)malloc(n*sizeof(double));

  for(i=0; i<n; i++){
     r  = ran2(&randomseed);
     *(xdata+i) = r;
     *(ydata+i) = (double)i;
  }

  hpsort(n,xdata-1,ydata-1);

  for(i=0; i<n; i++){
     j = (Long)(*(ydata+i));
     *(xdata+i) = *(t+j);
  }

  memcpy(t,xdata,n*sizeof(double));

  free(ydata);
  free(xdata);

  Result(dosignal,s); /*h#=(signal:s)*/

}

/*h#f*/ void sgnlsin()
/*h# Calculate a sine function, and add it to the contents of a signal.*/
{ SignalP s;
  DoubleP t;
  double deltat,a,f,p;
  Long i;
  
  if (AssertStack(3,doreal,doreal,dosignal,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL)) StackError("signal","sin");
  
  get(&s); pop(); /*h#i(signal:s)*/
  get(&p); pop(); /*h#i(real:p)Phase (in radians)*/
  get(&f); pop(); /*h#i(real:f)Frequency (in hz)*/
  get(&a); pop(); /*h#i(real:a)Amplitude*/
  deltat = s->dt;
  t = s->data;
  for (i=0; i<(s->np); i++) *(t+i) += a*sin(2.*pi*f*i*deltat + p);
  Result(dosignal,s); /*h#=(signal:s)*/
}

/*h#f*/ void sgnlsub()
/*h# Subtract two signals.*/
{ SignalP s1,s2;
  DoubleP t1,t2;
  Long i,np;
  
  if (AssertStack(2,dosignal,dosignal,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL)) StackError("signal","-");
  
  get(&s2); pop(); /*h#i(signal:s2)*/
  get(&s1); pop(); /*h#i(signal:s1)*/
  
  sgnlCompatible(s1,s2);
  
  np = s1->np;
  if (np>(s2->np)) np = s2->np;
  t2 = s2->data;
  t1 = s1->data;
  for (i=0; i<np; i++) *(t2+i) = *(t1+i)-*(t2+i);
  Result(dosignal,s2); /*h#=(signal:s2)*/
}

/*h#f*/ void sgnlsubset() 
/*h# Temporarily truncate to some subset of a signal. The signal can later
  h# be restored (with "restore"). Any modifications to the signal affect
  h# the subset only and remain intact after the full signal is restored.*/
{ SignalP s;
  Long i1,np1;
  
  get(&s); pop(); /*h#i(signal:s)*/
  
  if (s->type != 0){
    printm("Unable to truncate complex-valued signals.");
    printm("Convert to real-valued with \"real\" or \"imaginary\"");
    dostop(); return;
  }
  if (s->np_r==0){
    s->np_r = s->np;
    s->t1_r = s->t1;
    s->dt_r = s->dt;
  }
  np1 = s->np;
  if (geti1i2(&i1,&(s->np),&(s->t1),s->dt,s->mp)){  /*h#i(real|int:t2|i2)End time -or- # of data points*/
    s->mp     -= np1-(s->np);                       /*h#i(real|int:t1|i1)Starting time -or- index*/
    s->data   += i1;
    s->offset += i1;
  }
  s->subset = 1;
  Result(dosignal,s); /*h#=(signal:s)*/
}

/*h#f*/ void sgnlsum()
/*h# Sum the contents of a signal.*/
{ SignalP s;
  Long i,n;
  double sum,*sp;
  
  get(&s); pop(); /*h#i(signal:s)*/
  
  sp = s->data;
  n  = s->np;

  sum = 0.0;
  for(i=0; i<n; i++){
     sum += *sp++;
  }

  Resultpr(doreal,&sum); /*h#o(real,sum)*/

}

/*h#f*/ void sgnltmax()
/*h# Get the maximum value and associated time of a signal.*/
{ SignalP s;
  DoubleP t;
  double  xmax,tmax,delta,ta;
  Long    np,i;
  
  get(&s); pop(); /*h#i(signal:s)*/
  
  np    = s->np;
  t     = s->data;
  delta = s->dt;
  ta    = s->t1;
  xmax = -BIG;
  tmax = ta;
  for (i=0; i<np; i++) if (*(t+i)>xmax){
    xmax = *(t+i);
    tmax = ta + (i*delta);
  }
  push(doreal,&tmax);       /*h#o(real:tmax)Time associated with the max value*/
  Resultpr(doreal,&xmax);   /*h#o(real:xmax)Max value*/
}

/*h#f*/ void sgnltmin()
/*h# Get minimum value and associated time of a signal.*/
{ SignalP s;
  DoubleP t;
  double  xmin,tmin,delta,ta;
  Long np,i;
  
  get(&s); pop();
  
  np    = s->np;
  t     = s->data;
  delta = s->dt;
  ta    = s->t1;
  xmin = BIG;
  tmin = ta;
  for (i=0; i<np; i++) if (*(t+i)<xmin){
    xmin = *(t+i);
    tmin = ta + (i*delta);
  }
  push(doreal,&tmin);      /*h#o(real:tmin)Time associated with the min value*/
  Resultpr(doreal,&xmin);  /*h#o(real:xmin)Min value*/
}

/*h#f*/ void sgnlatrigger()
/*h# Locate the first value of a signal whose absolute value exceeds a
  h# given trigger value.*/
{ SignalP s;
  DoubleP t;
  double  xmin,tmin,delta,ta,trigger;
  Long np,i;

  get(&s);       pop();  /*h#i(signal:s)*/
  get(&trigger); pop();  /*h#i(real:trigger)*/

  np    = s->np;
  t     = s->data;
  delta = s->dt;
  ta    = s->t1;

  for(i=0; i<np; i++){
     if(fabs(*t++)>trigger){
        ta = (s->t1) + i*delta;
        Resultpi(doint,&i);
        return;
     }
  }
  i = np;
  Resultpi(doint,&i);   /*h#o(int:i)Index location in s*/
}

/*h#f*/ void sgnlstrigger()
/*h# Locate the first value of a signal whose value exceeds a
  h# given trigger value.*/
{ SignalP s;
  DoubleP t;
  double  xmin,tmin,delta,ta,trigger;
  Long np,i;

  get(&s);       pop();  /*h#i(signal:s)*/
  get(&trigger); pop();  /*h#i(real:trigger)*/

  np    = s->np;
  t     = s->data;
  delta = s->dt;
  ta    = s->t1;

  for(i=0; i<np; i++){
     if((*t++)>trigger){
        ta = (s->t1) + i*delta;
        Resultpi(doint,&i);
        return;
     }
  }
  i = np;
  Resultpi(doint,&i);   /*h#o(int:i)Index location in s*/
}

/*h#f*/ void sgnltruncate()
/*h# Extract a segment of s1 and place it in s2.*/
{ SignalP s1,s2;
  Long i1,mp,np;
  DoubleP t1,t2;
  CharP use = "start end signalin signalout --- signalout";
  
  chk(1,dosignal,"truncate",1,use);
  
  if (AssertStack(2,dosignal,dosignal,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL)) StackError("signal","truncate");
  
  get(&s2); pop(); /*h#i(signal:s2)*/
  get(&s1); pop(); /*h#i(signal:s1)*/
  
  if (s1->type != 0){
    printm("Unable to truncate complex-valued signals.");
    printm("Convert to real-valued with \"real\" or \"imaginary\"");
    push(dosignal,s1);
    Resultp(dosignal,s2);
    dostop(); return;
  }
  t1 = s1->data;
  t2 = s2->data;
  s2->np = s1->np;
  s2->dt = s1->dt;
  s2->t1 = s1->t1;
  s2->type = s1->type;
  s2->quant = s1->quant;
  if (s2->type==0){
    if (geti1i2(&i1,&(s2->np),&(s2->t1),s2->dt,s2->mp)) /*h#i(real|int:t2|i2)End time -or- # of data points*/
      if (i1>=0) memcpy(t2,t1+i1,(s2->np)*sizeof(*t1)); /*h#i(real|int:t1|i1)Starting time -or- index*/
  }
  else{
    np = s2->np/2;
    mp = s2->mp/2;
    if (geti1i2(&i1,&np,&(s2->t1),s2->dt,mp)){
      if (i1>0) memcpy(t2,t1+2*i1,2*np*sizeof(*t1));
      s2->np = 2*np;
    }
  }
  Result(dosignal,s2); /*h#=(signal:s2)*/
}

/*h#f*/ void sgnltavg()
/*h# Overwrite a signal with a trailing moving average of its contents.*/
{ SignalP s1;
  DoubleP t1,t2;
  Long    i,navg,np;
  double  sum1,sum2,rnavg;
  
  if (AssertStack(2,doint,dosignal,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL)) StackError("signal","tavg");
  
  get(&s1);    pop(); /*h#i(signal:s)*/
  get(&navg);  pop(); /*h#i(int:navg)Number of points to average*/

  np    = s1->np;
  t1    = t2 = s1->data;
  rnavg = (double)navg;

  if ((s1->type) == 0){
    sum2 = 0.0;
    for(i=0; i<navg; i++){
       sum2 += *t2++;
    }

    for (i=0; i<(np-navg); i++){
      sum1  = sum2 - *t1;
      *t1++ = sum2/rnavg;
      sum2 = sum1 + *t2++;
    }
    *t1 = sum2/rnavg;

    s1->np -= (navg-1);
    s1->t1 += (rnavg-1.)*(s1->dt);
    Result(dosignal,s1); /*h#=(signal:s1)*/
  }
}

/*h#f*/ void sgnltwrite()
/*h# This command is waiting for further documentation.*/
{ SignalP s;
  DoubleP t;
  Long    i;
  double  t1,dt;
  
  strcpy(fname,"tek.plot");
  
  get(&s);    pop(); /*h#i(signal:s)*/
  if ((filp=fopen("tek.plot","wb"))==NULL) printa("Unable to open file\n");
  else{
    t = s->data;
    t1 = s->t1;
    dt = s->dt;
    for (i=0; i<(s->np); i++) 
      fprintf(filp,"%-14.7e  %-14.7e\n",t1+(i*dt),*(t+i));
    fclose(filp); filp=NULL;
  }
}

/*h#f*/ void sgnlxcorr()
/*h# This command is waiting for further documentation.*/
{ SignalP x ,y ,xb, yb, z;
  DoubleP xp,yp,xbp,ybp,zp,xxp,yyp;
  double  xre,yre,xim,yim,rnp,factor,rmsx,rmsy,rms2;
  Long    ns,np,nunew,npnew,i,j;
  
  if (AssertStack(6,doint,dosignal,dosignal,dosignal,dosignal,dosignal,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL)) StackError("signal","xcorr");
  
  get(&z);  pop(); /*h#i(signal:z)*/
  get(&yb); pop(); /*h#i(signal:yb)*/
  get(&xb); pop(); /*h#i(signal:xb)*/
  get(&y);  pop(); /*h#i(signal:y)*/
  get(&x);  pop(); /*h#i(signal:x)*/
  get(&ns); pop(); /*h#i(int:ns)*/
  
  np     = (x->np)/ns;
  rnp    = (double)np;
  nunew  = 1 + (log(rnp-.5)/log(2.));
  npnew  = exp2(nunew+1);
  factor = sqrt((double)npnew/rnp);
  xp     = x->data;
  yp     = y->data;
  xbp    = xb->data;
  ybp    = yb->data;
  zp     = z->data;
  
  rmsx = rmsy = 0.;
  for (i=0; i<x->np; i++){
    rmsx += sq(*(xp+i));
    rmsy += sq(*(yp+i));
  }
  rmsx /= (double)(x->np); rmsx = sqrt(rmsx);
  rmsy /= (double)(x->np); rmsy = sqrt(rmsy);
  rms2  = rmsx*rmsy;
  
  for (i=0; i<npnew; i++) *(zp+i) = 0.0;
  for (i=0; i<ns; i++){
    xxp = xp + (i*np);
    yyp = yp + (i*np);
    for (j=0;  j<np; j++){
      *(xbp+j) = *(xxp+j)*factor;
      *(ybp+j) = *(yyp+j)*factor;
    }
    for (j=np; j<npnew; j++){
      *(xbp+j) = 0.0;
      *(ybp+j) = 0.0;
    }
    realfft(xbp-1,npnew/2,1);
    realfft(ybp-1,npnew/2,1);
    for (j=0; j<npnew; j+=2){
      xre = *(xbp+j);
      xim = *(xbp+j+1);
      yre = *(ybp+j);
      yim = *(ybp+j+1);
      *(zp+j)   += xre*yre + xim*yim;
      *(zp+j+1) += xre*yim - xim*yre;
    }
  }
  realfft(zp-1,npnew/2,-1);
  for (i=0; i<(3*np/4); i++) 
    *(zp+i)*=((double)np/(rms2*ns*(np-i+1)));
  z->np = np*3/4;
  z->dt = x->dt;
  z->t1 = 0.;
  z->type = 0;
  Result(dosignal,z); /*h#=(signal:z)*/
}
/*h#f*/ void sgnlxmax()
/*h# Return the maximum time of a signal.*/
{ SignalP s;
  double xmax;
  
  get(&s); pop(); /*h#i(signal:s)*/

  if(s->np == 0){ xmax = -BIG; return; }
  xmax = s->t1 + ((s->dt)*(s->np-1));
  Resultpr(doreal,&xmax); /*h#o(real:xmax)Max time*/
}

/*h#f*/ void sgnlxmin()
/*h# Return the minimum time of a signal.*/
{ SignalP s;
  double xmin;
  
  get(&s); pop(); /*h#i(signal:s)*/
  
  if(s->np == 0){ xmin = BIG; return; }

  xmin = s->t1;
  Resultpr(doreal,&xmin); /*h#o(real:xmin)Min time*/
}

/*h#f*/ void sgnlxpsd()
/*h# This command is waiting for further documentation.*/
{ SignalP x ,y ,xb, yb, z;
  DoubleP xp,yp,xbp,ybp,zp,xxp,yyp;
  double  xre,yre,xim,yim,rnp,factor,sumx,sumy,df;
  Long    ns,np,nstep,npad,nunew,npnew,i,j;
  int     windowing;
  
  if (AssertStack(7,doint,doint,
		  dosignal,dosignal,
		  dosignal,dosignal,
		  dosignal,
                  NL,NL,NL,NL,NL,NL,NL,NL,NL,NL          )) StackError("signal","xpsd");
  
  get(&z);    pop(); /*h#i(signal:z)*/
  get(&yb);   pop(); /*h#i(signal:yb)*/
  get(&xb);   pop(); /*h#i(signal:xb)*/
  get(&y);    pop(); /*h#i(signal:y)*/
  get(&x);    pop(); /*h#i(signal:x)*/
  get(&ns);   pop(); /*h#i(int:ns)*/
  get(&npad); pop(); /*h#i(int:npad)*/
  
  windowing = (window!=rectangular);
  
/*
  if (npad) npad=1;
*/
  np     = (x->np)/ns;
  rnp    = (double)np;
  nunew  = 1 + npad + (log(rnp-.5)/log(2.));
  npnew  = exp2(nunew);
  factor = sqrt((double)npnew/rnp);
  xp     = x->data;
  yp     = y->data;
  xbp    = xb->data;
  ybp    = yb->data;
  zp     = z->data;
  df     = 1./((x->dt)*npnew);
  
  if (windowing){
    ns    += ns-1;
    nstep  = np/2;
  }
  else nstep = np;
  
  for (i=0; i<npnew; i++) *(zp+i) = 0.0;
  for (i=0; i<ns; i++){
    xxp = xp + (i*nstep);
    yyp = yp + (i*nstep);
    sumx=0.0;   
    sumy=0.0;   
    for (j=0; j<np; j++){
      sumx += *(xxp+j);
      sumy += *(yyp+j);
    }
    sumx /= rnp; 
    sumy /= rnp; 
    for (j=0; j<np; j++){
      *(xbp+j) =  factor*(*(xxp+j)-sumx);
      *(ybp+j) =  factor*(*(yyp+j)-sumy);
    }
    xb->np = np;
    yb->np = np;
    if (windowing){
      push(dosignal,xb); window();
      push(dosignal,yb); window();
    }
    for (j=np; j<npnew; j++){
      *(xbp+j) = 0.0;
      *(ybp+j) = 0.0;
    }
    realfft(xbp-1,npnew/2,1);
    realfft(ybp-1,npnew/2,1);
    *zp     += (*xbp)*(*ybp);
    *(zp+1) += (*(xbp+1))*(*(ybp+1));
    for (j=2; j<npnew; j+=2){
      xre = *(xbp+j);
      xim = *(xbp+j+1);
      yre = *(ybp+j);
      yim = *(ybp+j+1);
      *(zp+j)   += xre*yre + xim*yim;
      *(zp+j+1) += xre*yim - xim*yre;
    }
  }
  factor = 2./(df*ns);
  for (i=0; i<npnew; i++) *(zp+i) *= factor;
  z->np = npnew;
  z->dt = 1./((x->dt)*npnew);
  z->t1 = 0.;
  z->type = 1;
  Result(dosignal,z); /*h#=(signal:z)*/
}
/*h#f*/ void sgnlzero()
/*h# Set the contents of a signal to zero.*/
{ SignalP s;
  DoubleP t;
  Long np,i;
  
  get(&s); pop(); /*h#i(signal:s)*/
  
  np = s->np;
  t  = s->data;
  for (i=0; i<np; i++) *(t+i) = 0.0;
  Result(dosignal,s); /*h#=(signal:s)*/
}

/*h#f*/ void slowdft()
/*h# This is the straightforward "slow" version of the fourier transform.
  h# If the input data has a length which is an even power of two, this
  h# should give the same results as the "fft" function, or the fast
  h# fourier transform.  This function, however, may be useful in
  h# situations where it is necessary to work with data of arbitrary
  h# length. It was originally created for a situation in which a specific
  h# frequency resolution was required, and this is accomplished by
  h# transforming data of a corresponding specific length, not necessarily
  h# a power of two.*/

{ SignalP s1,s2;
  DoubleP t1,t2;
  Long    mp,np,nf,i,j,q;
  
  if (AssertStack(2,dosignal,dosignal,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL)) StackError("signal","dft");
  
  get(&s2); pop(); /*h#i(signal:s2)Receiving signal*/
  get(&s1); pop(); /*h#i(signal:s1)Input data*/
  
  np = s1->np;
  t2 = s2->data;
  mp = s2->mp;
  nf = np;
  if (nf>mp) nf = mp;
  
  t1 = s1->data;
  *t2 = 0.0;
  for(i=0; i<np; i++) *t2 += *t1++;
  *t2++ /= (double)np;
  
  t1  = s1->data;
  *t2 = 0.0;
  for (i=0; i<np; i++) *t2 += (*t1++) * cos(i*pi);
  (*t2++) /= (double)np;
  
  for (q=1; q<(nf/2); q++) {
    t1 = s1->data;
    *t2 = 0.0;
    for (i=0; i<np; i++) *t2 += (*t1++) * cos(2.*pi*q*i/(double)np);
    (*t2++) /= (double)np;
    
    t1 = s1->data;
    *t2 = 0.0;
    for (i=0; i<np; i++) *t2 += (*t1++) * sin(2.*pi*q*i/(double)np);
    (*t2++) /= (double)np;
  }
  s2->np   = nf;
  s2->type = 1;
  s2->t1   = 0.0;
  s2->dt   = 1./(np*(s1->dt));
  Result(dosignal,s2); /*h#=(signal:s2)*/
}

/*h#f*/ void slowidft()
/*h# This is the straightforward "slow" version of the inverse fourier
  h# transform.  If the input data has a length which is an even power of
  h# two, this should give the same results as the "ifft" function, or the
  h# inverse fast fourier transform.  This function, however, may be useful
  h# in situations where it is necessary to work with data of arbitrary
  h# length. It was originally created for a situation in which a specific
  h# frequency resolution was required, and this is accomplished by
  h# transforming data of a corresponding specific length, not necessarily
  h# a power of two.*/

{ SignalP s1,s2;
  DoubleP t1,t2;
  Long   mp,np,i,j,q;
  
  if (AssertStack(2,dosignal,dosignal,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL)) StackError("signal","idft");
  
  get(&s2); pop();  /*h#i(signal:s2)Receiving signal*/
  get(&s1); pop();  /*h#i(signal:s1)Input data*/
  
  np = s1->np;
  t2 = s2->data;
  mp = s2->mp;
  if (np>mp) return;
  
  for (q=0; q<np; q++) {
    t1 = s1->data;
    *t2 = *t1;                 t1++;
    *t2 += *t1 * cos(pi*q);  t1++;
    for (i=1; i<(np/2); i++){
      *t2 += *t1 * 2.*cos(2.*pi*q*i/(double)np);
      t1 += 2;
    }
    
    t1 = s1->data; 
    t1 += 3;
    for (i=1; i<(np/2); i++){
      *t2 += *t1 * 2.*sin(2.*pi*q*i/(double)np);
      t1 += 2;
    }
    t2++;
  }
  s2->np = np;
  s2->type = 0;
  s2->t1   = 0.0;
  s2->dt   = 1./(np*(s1->dt));
  Result(dosignal,s2); /*h#=(signal:s2)*/
}

/*h#f*/ void sort()
/*h# Sort the contents of a signal with the quicksort algorithm.*/
{ SignalP s;
  DoubleP t;
  double  rn;
  Long    i,n;

  get(&s); pop(); /*h#i(signal:s)*/
  t = s->data;
  n = s->np;
  qsort(t,n,sizeof(*t),sortcompare);
  Result(dosignal,s); /*h#=(signal:s)*/
}

/*h#f*/ void splice()
/*h# The contents of s2 are appended to the end of s1 beginning with the
  h# first time point following the end time of s1. If the signals do not
  h# overlap in time, then s1 is left unmodified.*/
{ SignalP s1,s2;
  DoubleP t1,t2;
  double  s1t1,s1t2,s2t1,dt;
  Long    s1np,s2np,np2,s2i1,i;
  
  if (AssertStack(2,dosignal,dosignal,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL)) StackError("signal","splice");
  
  get(&s2); pop(); /*h#i(signal:s2)*/
  get(&s1); pop(); /*h#i(signal:s1)*/
  
  t1 = s1->data;
  t2 = s2->data;
  s1np = s1->np;
  s2np = s2->np;
  s1t1 = s1->t1;
  s2t1 = s2->t1;
  dt   = s1->dt;
  s1t2 = s1t1 + (s1np*dt);
  if (s1t2>s2t1){
    s2i1 = 0.5 + ((s1t2-s2t1)/dt);
    np2  = s2np-s2i1;
    if ((s1np+np2)>(s1->mp)) np2 = (s1->mp)-s1np;
    t1 += s1np;
    t2 += s2i1;
    for (i=(s1np+1); i<=(s1np+np2); i++) *t1++ = *t2++;
    (s1->np) += np2;
    Result(dosignal,s1); /*h#=(signal:s1)*/
  }
}

/*h#f*/ void swapdata()
/*h# Swap the real and imaginary parts of a complex signal. If the
  h# signal is in the time domain, then it is not modified.  */

{ SignalP s;
  Long    i,np;
  double  d1,d2,*t;

  get(&s); pop(); /*h#i(signal:s)*/

  np = s->np;
  t  = s->data;

  if(s->type != 0){
     for(i=0; i<np; i+=2){
       d1       = *(t+i);
       d2       = *(t+i+1);
       *(t+i)   = d2;
       *(t+i+1) = d1;
     }
  }

  Result(dosignal,s); /*h#=(signal:s)*/
}

/*h#f*/ void swrite()
/*h# This command is waiting for further documentation.*/
{ SignalP  s;
  DoubleP  t;
  double   dt,tr,t1,r;
  double   cal[6],rmax,rmin,kmax,kmin;
  unsigned int sl,sf;
  unsigned char typ,ncal,nbytes,nshift;
  int      nte,j;
  Long     np,data;
  Long     i,neg;
  Long     i1;
  sl     = sizeof(np);
  sf     = sizeof(dt);
  nbytes = 2;
  nshift = 32-(8*nbytes);
  
  kmax =  32767.;
  kmin = -32767.;
  
  if (AssertStack(2,dostr,dosignal,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL)) StackError("signal","swrite");
  
  get(&s);    pop(); /*h#i(signal:s)*/
  get(fname); pop(); /*h#i(string:fname)*/
  if ((filp=fopen(fname,"wb"))==NULL){
    printa("Unable to open file\n");
  }
  else{
    typ  = s->type;
    ncal = 2;
    np   = s->np;
    nte  = 0;
    dt   = s->dt;
    t1   = s->t1;
    
    t = s->data;
    rmax = rmin = *t++;
    for (i=1; i<np; i++){
      r = *t++;
      if (r>rmax) rmax=r;
      if (r<rmin) rmin=r;
    }
    cal[2] = cal[3] = cal[4] = cal[5] = 0.0;
    cal[1] = (rmax-rmin)/(kmax-kmin);
    cal[0] = ((kmax*rmin)-(kmin*rmax))/(kmax-kmin); 
    
    fwrite(&typ   , 1,1,filp); 
    fwrite(&nbytes, 1,1,filp); 
    fwrite(&ncal  , 1,1,filp); 
    fwrite(&np    ,sl,1,filp);
    fwrite(&nte   ,sl,1,filp); 
    fwrite(&dt    ,sf,1,filp); 
    fwrite(&t1    ,sf,1,filp); 
    for(i=0; i<6; i++) fwrite(&cal[i],sf,1,filp);
    fwrite(s->tag,KSTR,1,filp);
    t = s->data;
    for (i=0; i<np; i++){
      data = floor((((*t++)-cal[0])/cal[1])+0.5);
      data <<= nshift;
      fwrite(&data,nbytes,1,filp);
    }
    fclose(filp); filp=NULL;
  }
}

#define Same (((*t1>mean)&&(*t2>mean))||((*t1<mean)&&(*t2<mean)))
#define Diff (((*t1>mean)&&(*t2<mean))||((*t1<mean)&&(*t2>mean)))

/*h#f*/ void zerocross()
/*h# This function counts the number of times a signal crosses the
  h# zero axis and calculates the corresponding zero-crossing frequency.*/
{ SignalP s;
  DoubleP t1,t2;
  Long    i,j,np,kount;
  double  count,mean;
  double  k1,k2,x1,x2,f;

  get(&s); pop(); /*h#i(signal:s)*/

  np = s->np;
  t1 = s->data;

  f    = 0.0;
  mean = 0.0;
  for(i=0; i<np; i++) mean += *t1++;
  mean /= np;
  t1 = s->data;
  t2 = t1+1;

  j=0;
  while(Same){
     t1++;
     t2++;
     j++;
     if(j>=np){
        Resultpr(doreal,&f);
        return;
     }
  } 
  k1 = j+fabs((*t1)/((*t2)-(*t1)));
  t1++;
  t2++;
  j++;

  kount=0;
  for(i=j; i<(np-1); i++){
     if(Diff) { k2 = i+fabs((*t1)/((*t2)-(*t1))); kount++; }
     t1++;
     t2++;
  }

  count = kount/2.;
  f = count/((s->dt)*(k2-k1));
  Resultpr(doreal,&f); /*h#o(real:f)Zero crossing frequency*/
}

/*h#f*/ void sgnlzeroes()
/*h# This function returns the zerocrossings in a signal.*/
{ SignalP s,sz;
  DoubleP t1,t2,zp;
  double  mean,tstart,dt,r,rx1,rx2,ry1,ry2;
  Long    i,ns,nsz,msz;

  if (AssertStack(2,dosignal,dosignal,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL)) StackError("signal","zeroes");

  get(&s);  pop(); /*h#i(signal:s)*/
  get(&sz); pop(); /*h#i(signal:sz)*/

  ns     = s->np;
  tstart = s->t1;
  dt     = s->dt;
  t1     = s->data;
  t2     = t1+1;
  zp     = sz->data;

  msz   = sz->mp;
  nsz   = 0;
  mean  = 0.0;

  for(i=0; i<(ns-1); i++){
    if(Diff){
       rx1 = tstart + i*dt;
       rx2 = rx1 + dt;
       ry1 = *t1;
       ry2 = *t2;
       r   = rx1 - ry1*(rx2-rx1)/(ry2-ry1);
       *zp++ = r;
       nsz++;       
    }
    t1++;
    t2++;
  }
  sz->np = nsz;
  sz->t1 = 0.0;
  sz->dt = 1.0;

  Result(dosignal,&sz); /*h#o(signal:sz)Zero crossings*/
}


/*h#f*/ void zeropad()
/*h# Append zeroes to the end of a signal to give a final signal
  h# length of m. No other modification of the signal is done.*/
{ SignalP s;
  Long    m;
  DoubleP t;
  Long    i,n;
  
  if (AssertStack(2,doint,dosignal,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL)) StackError("signal","zeropad");
  
  get(&s); pop();  /*h#i(signal:s)*/
  get(&m); pop();  /*h#i(int:m)Final signal length*/
  
  if (m>(s->mp)) m=(s->mp);
  t = s->data;
  n = s->np;
  for (i=n; i<m; i++) *(t+i) = 0.0;

  s->np = m;
  Result(dosignal,s); /*h#=(signal:s)*/
}

/****************************************************************************/

void binomial_mult( int n, double *p , double *a)
{ int i, j;

  for(i=0; i<n; i++){
     for(j=i; j>0; j--){
        a[2*j  ] += p[2*i] * a[2*(j-1)  ] - p[2*i+1] * a[2*(j-1)+1];
        a[2*j+1] += p[2*i] * a[2*(j-1)+1] + p[2*i+1] * a[2*(j-1)  ];
     }
     a[0] += p[2*i  ];
     a[1] += p[2*i+1];
  }
}

/*h#f*/ void sgnlbutterworthlp()
/*h# Calculate the coefficients for a lowpass Butterworth filter.*/
{ SignalP sd,sc;
  double *pd,*pc;
  double  rsr,rfc,rpi,rsf;
  double  r,rw,rfw,parg0,parg,sparg,cparg,st,ct;
  double *rcof;
  long    i,m,n;

  if (AssertStack(5,doint,doreal,doreal,dosignal,dosignal,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL,NL)) StackError("signal","butterworthlp");
  
  get(&sd);  pop();  /*h#i(signal:sd)*/
  get(&sc);  pop();  /*h#i(signal:sc)*/
  get(&rsr); pop();  /*h#i(real:rsr) */
  get(&rfc); pop();  /*h#i(real:rfc) */
  get(&n);   pop();  /*h#i(int:n)    */

  pc = sc->data;
  pd = sd->data;

  rcof = (double*)malloc(2*n*sizeof(double));

  /*****************************
   Calculate the scaling factor.
   *****************************/

  rpi = 3.14159265358979323846;
  rw  = rpi * (rfc/(rsr/2.0));
  rfw = sin(rw);
  parg0 = rpi / (2.0*n);
  m = n/2;
  rsf = 1.0;
  for(i=0; i<(n/2); i++){
     rsf *= 1.0 + rfw * sin((2.0*i+1)*parg0);
  }
  rfw = sin(rw/2.0);
  if(n%2) rsf *= rfw + cos(rw/2.0);
  rsf = pow(rfw,n)/rsf;

  /********************************
   Calculate scaled c-coefficients.
   ********************************/

  pc[0] = 1.0;
  pc[1] = (double)n;

  for(i=2; i<=(n/2); i++){
    pc[i] = (n-i+1)*pc[i-1]/i;
    pc[n-i] = pc[i];
  }
  pc[n-1] = (double)n;
  pc[n  ] = 1.0;

  for(i=0; i<=n; i++) pc[i] *= rsf;

  sc->np = n+1;
  sc->t1 = 0.0;
  sc->dt = 1.0;

  /*****************************
   Calculate the d-coefficients.
   *****************************/

  st = sin(rw);
  ct = cos(rw);
  for(i=0; i<n; i++){
     parg        = rpi * (2.0*i+1.0)/(2.0*n);
     sparg       = sin(parg);
     cparg       = cos(parg);
     r           = 1.0 + st*sparg;
     rcof[2*i  ] = -ct/r;
     rcof[2*i+1] = -st*cparg/r;
  }
  for(i=0; i<(2*n); i++) pd[i]=0.0;

  binomial_mult( n, rcof, pd);
  free(rcof);

  pd[1] = pd[0];
  pd[0] = 1.0;
  for(i=3; i<=n; i++) pd[i] = pd[2*i-2];

  sd->np = n+1;
  sd->t1 = 0.0;
  sd->dt = 1.0;

  Result(dosignal,sc); /*h#=(signal:sc)*/
}




