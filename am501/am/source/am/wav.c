/***************************************
 Copyright 2015, by Greg Lobser as an
 unpublished work. All rights reserved.
 ***************************************/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "wav.h"
#include "global.h"
#include "error.h"
#include "errormsg.h"
#include "ClassSignal.h"
#include "ClassString.h"
#include "ClassRootP.h"

FILE *fp;

Long   ChunkSize,Subchunk1ID,Subchunk1Size,AudioFormat,NumChannels;
Long   SampleRate,ByteRate,BlockAlign,BitsPerSample,BytesPerSample;
Long   Subchunk2ID,Subchunk2Size,ExtraParamSize,NumSamples;
double duration;

void wavInit()
{ 
  dcinstall("wavread"   ,doexec,wavread   ,dictsignal); /*HELP*/
  dcinstall("wavsummary",doexec,wavsummary,dictstr   ); /*HELP*/
  dcinstall("wavwrite"  ,doexec,wavwrite  ,dictsignal); /*HELP*/
}

void  wavheader(sr1,sr2,np,nbps,nbpc)
double sr1,sr2;
Long np,nbps,nbpc;
{
  printf("nbytes = %ld\n",nbpc/8);
  printf("type   = 0\n");
  printf("np     = %ld\n",np);
  printf("t1     = 0.0e+00\n");
  printf("dt     = %le\n",1./sr1);
  printf("P0     = -1.\n");
  printf("P1     = 7.8125e-03\n");
  printf("I0     = 0.0\n");
  printf("I1     = 1.0\n");
  printf("end-of-header\n");
}

int positionstr(char *str,FILE *fp)
{ static int result;
  int  ifmatch,ip,done,nc;
  char c;

  fseek(fp,0,0);
  nc      = strlen(str);
  ifmatch = 0;
  ip      = 0;
  done    = 0;
  while(!ifmatch){
     if((c=(fgetc(fp)==str[ip]))){
        ip++;
        if(ip==nc ) return(1);
        if(feof(fp)) done = 1;
     }
     else{fseek(fp,-ip,1); ip=0; }
  }
  return(0);
}

void clearWavParameters()
{   ChunkSize = Subchunk1Size = AudioFormat = NumChannels = SampleRate
  = ByteRate = BlockAlign = BitsPerSample = BytesPerSample
  = ExtraParamSize = Subchunk2Size = NumSamples
  = 0;
}

void readWavHeader(FILE *fwav)
{ char    c;
  Long    i;
  int     ifdata;
  char    fname[KSTR],S[KSTR];

  clearWavParameters();

  fread(S,4,1,fwav); S[4]=0;
  if(strcmp(S,"RIFF")){
     printm("Probably not a valid RIFF wav file. Should have read RIFF.");
     printf("Actually read (%s).\n",S);
     printf("Stopping.\n");
     dostop();
  }
  fread(&ChunkSize,4,1,fwav);
  fread(S,4,1,fwav);
  if(strcmp(S,"WAVE")){
     printm("Probably not a valid RIFF wav file. Should have read WAVE.");
     printf("Actually read (%s).\n",S);
     printf("Stopping.\n");
     dostop();
  }

  if(!positionstr("fmt ",fwav)){
     printm("Not a valid wav file. Stopping.");
     dostop();
  }

  fread(&Subchunk1Size ,4,1,fwav);
  fread(&AudioFormat   ,2,1,fwav);
  fread(&NumChannels   ,2,1,fwav);
  fread(&SampleRate    ,4,1,fwav);
  fread(&ByteRate      ,4,1,fwav);
  fread(&BlockAlign    ,2,1,fwav);
  fread(&BitsPerSample ,2,1,fwav);
  fread(&ExtraParamSize,2,1,fwav);

  if(!positionstr("data",fwav)){
     printm("Not a valid wav file. Stopping.");
     dostop();
  }

  fread(&Subchunk2Size ,4,1,fwav);

  NumSamples     = ChunkSize / (NumChannels*BitsPerSample/8); 
  duration       = (double)NumSamples/(double)SampleRate;
  BytesPerSample = BitsPerSample/8;

}


Long swap2b(i)
{ static short j;
  Long c1,c2;

  c1 = (i    ) & 0xff;
  c2 = (i>> 8) & 0xff;

  j =    ( c1 <<  8 )
       | ( c2       ) ;

  return j;
}

Long swap4b(i)
{ static Long j;
  Long c1,c2,c3,c4;

  c1 = (i    ) & 0xff;
  c2 = (i>> 8) & 0xff;
  c3 = (i>>16) & 0xff;
  c4 = (i>>24) & 0xff;

  j =    ( c1 << 24 )
       | ( c2 << 16 )
       | ( c3 <<  8 )
       | ( c4       ) ;

  return j;
}

void wavread_11(t,nread)
DoubleP t;
Long    nread;
{ char c;
  Long i;

  for(i=0; i<nread; i++){
    fread(&c,1,1,fp);
    *t++ = (((double)c)/128.0)-1.0;
  }
}
 
void wavread_21(ts1,ts2,nread)
DoubleP ts1,ts2;
Long    nread;
{ char c1,c2;
  Long i;

  for(i=0; i<nread; i++){
    fread(&c1,1,1,fp);
    fread(&c2,1,1,fp);
    *ts1++ = (((double)c1)/128.0)-1.0;
    *ts2++ = (((double)c2)/128.0)-1.0;
  }
}
 
void wavread_12(t,nread)
DoubleP t;
Long    nread;
{ short dat;
  Long i,d;

  for(i=0; i<nread; i++){
    fread(&dat,2,1,fp);
    *t++ = (((double)dat)/32768.0);
  }
}
 
void wavread_13(ts,nread)
DoubleP ts;
Long    nread;
{ long dat;
  Long i,d;
  unsigned char a1,a2;
           char a3;

  for(i=0; i<nread; i++){
    a1 = fgetc(fp);
    a2 = fgetc(fp);
    a3 = fgetc(fp);

    *ts++ = (65536.0*a3 + 256.0*a2 + (double)a1)/8388608.0;
  }

}
 
void wavread_22(ts1,ts2,nread)
DoubleP ts1,ts2;
Long    nread;
{ short dat1,dat2;
  Long i,d1,d2;

  for(i=0; i<nread; i++){
    fread(&dat1,2,1,fp);
    fread(&dat2,2,1,fp);
    *ts1++ = (((double)dat1)/32768.0);
    *ts2++ = (((double)dat2)/32768.0);
  }
}
 
void wavread_23(ts1,ts2,nread)
DoubleP ts1,ts2;
Long    nread;
{ Long i,d1,d2;
  unsigned char a1,a2,b1,b2;
           char a3,b3;

  for(i=0; i<nread; i++){
    a1 = fgetc(fp);
    a2 = fgetc(fp);
    a3 = fgetc(fp);
    b1 = fgetc(fp);
    b2 = fgetc(fp);
    b3 = fgetc(fp);

    *ts1++ = (65536.0*a3 + 256.0*a2 + (double)a1)/8388608.0;
    *ts2++ = (65536.0*b3 + 256.0*b2 + (double)b1)/8388608.0;
  }
}
 

/*h#f*/ void wavsummary()
/*h# This command is waiting for further documentation.*/
{ char    c;
  Long    i;
  int     ifdata;
  char    fname[KSTR],S[KSTR];

  get(fname); pop(); /*h#i(string:fname)*/

  if((fp=fopen(fname,"rb"))==NULL){
     printf("Unable to open file (%s)\n",fname);
  }
  readWavHeader(fp);

  printf("----------------------------\n"        );
  printf("ChunkSize       = %ld\n",ChunkSize     );
  printf("----------------------------\n"        );
  printf("Subchunk1Size   = %ld\n",Subchunk1Size );
  printf("AudioFormat     = %ld\n",AudioFormat   );
  printf("NumChannels     = %ld\n",NumChannels   );
  printf("SampleRate      = %ld\n",SampleRate    );
  printf("ByteRate        = %ld\n",ByteRate      );
  printf("BlockAlign      = %ld\n",BlockAlign    );
  printf("BitsPerSample   = %ld\n",BitsPerSample );
  printf("ExtraParamSize  = %ld\n",ExtraParamSize);
  printf("----------------------------\n"        );
  printf("Subchunk2Size   = %ld\n",Subchunk2Size );
  printf("NumSamples      = %ld\n",NumSamples    );
  printf("----------------------------\n"        );
  printf("BytesPerSample  = %ld\n",BytesPerSample);
  printf("duration        = %lf\n",duration      );

  fclose(fp);
  Resultpr(doreal,&duration);     /*h#o(real:cal)ncal cal factors*/
}

/*h#f*/ void wavread()
/*h# This command is waiting for further documentation.*/
{ SignalP s1,s2;
  char    c;
  Long    i;
  Long    i1,i2,i3,i4,i5,i6,i7,i8,i9,ia,ib,idata;
  short   i91,i92;
  short   dat;
  Long    mp,nstart,nread,maxread;
  Long    nchannels;
  char    fname[KSTR];
  double  t1,dt;
  DoubleP ts1,ts2;
  int     ifdata;

  if (AssertStack(3,dostr,dosignal,dosignal)) StackError("signal","wavread");
  if (!notstopped) return;

  get(&s2);   pop(); /*h#i(signal:s2)*/
  get(&s1);   pop(); /*h#i(signal:s1)*/
  get(fname); pop(); /*h#i(string:fname)*/

  if((fp=fopen(fname,"rb"))==NULL) return;

  readWavHeader(fp);

  dt = 1./SampleRate;
  mp = s1->mp;
  if((NumChannels==2)&&(mp>s2->mp)) mp = s2->mp;
  nread = mp;

  if (!geti1i2(&nstart,&nread,&t1,dt,mp)){ dostop(); return;} 

  /*
  printf("# samples per second = %.2lf\n",SampleRate    );
  printf("# bytes per sample   = %ld\n"  ,BytesPerSample);
  printf("# channels           = %ld\n"  ,NumChannels   );
  printf("# samples            = %ld\n"  ,NumSamples    );
  printf("Total time           = %.3lf\n",duration      );
  */

  maxread = NumSamples-nstart;
  if(nread>maxread) nread=maxread;

  fseek(fp,(nstart*BytesPerSample*NumChannels),1);

  s1->t1   = nstart*dt;
  s1->dt   = dt;
  s1->type = 0;
  s1->np   = nread;
  ts1      = s1->data;

  if(NumChannels==1){
    s2->np = 0;
         if(BytesPerSample==1) wavread_11(ts1,nread);
    else if(BytesPerSample==2) wavread_12(ts1,nread);
    else if(BytesPerSample==3) wavread_13(ts1,nread);
  }
  else{
     s2->t1   = nstart*dt;
     s2->dt   = dt;
     s2->type = 0;
     s2->np   = nread;
     ts2      = s2->data;

         if(BytesPerSample==1) wavread_21(ts1,ts2,nread);
    else if(BytesPerSample==2) wavread_22(ts1,ts2,nread);
    else if(BytesPerSample==3) wavread_23(ts1,ts2,nread);
  }

  if(fp){ fclose(fp); fp=NULL; }

  Result(dosignal,s1);
  if (s1->np == 0){
    if(Readcheck){
      printm("Unsuccessful read - the resulting signal is empty.\n");
      dostop();
    }
    return;
  }

}

/*h#f*/ void wavwrite()
/*h# This command is waiting for further documentation.*/
{ SignalP  s1,s2;
  char     c;
  Long     i;
  Long     i1,i2,i3,i4,i5,i6,i7,i8,i9,ia,ib,idata;
  short    i91,i92;
  short    dat;
  Long     d;
  Long     mp,np,start,nread;
  Long     nchannels;
  double   xmin,ymin,xmax,ymax,factor;

  Long     nbps; /* # bytes per sample   */
  Long     nbpc; /* # bytes per channel  */
  double   sr1 ; /* # samples per second */
  double   sr2 ; /* # bytes per second   */

  char     fname[KSTR];
  double   t1,dt,rx,ry;
  DoubleP  ts1,ts2;
  short int ds1,ds2;

  if (AssertStack(3,dostr,dosignal,dosignal)) StackError("signal","wavwrite");
  if (!notstopped) return;

  get(&s2);   pop(); /*h#i(signal:s2)   */
  get(&s1);   pop(); /*h#i(signal:s1)   */
  get(fname); pop(); /*h#i(string:fname)*/

  np = s1->np;
  if(np > s2->np) np = s2->np;

  if((fp=fopen(fname,"wb"))==NULL) return;

  c = 0x52; fwrite(&c,1,1,fp); /* R */
  c = 0x49; fwrite(&c,1,1,fp); /* I */
  c = 0x46; fwrite(&c,1,1,fp); /* F */
  c = 0x46; fwrite(&c,1,1,fp); /* F */

  d = 36 + (np*4); if(!ifswab) d = swap4b(d);       /* File size */
  fwrite(&d,4,1,fp);

  c = 0x57; fwrite(&c,1,1,fp); /* W */
  c = 0x41; fwrite(&c,1,1,fp); /* A */
  c = 0x56; fwrite(&c,1,1,fp); /* V */
  c = 0x45; fwrite(&c,1,1,fp); /* E */

  c = 0x66; fwrite(&c,1,1,fp); /* f */
  c = 0x6d; fwrite(&c,1,1,fp); /* m */
  c = 0x74; fwrite(&c,1,1,fp); /* t */
  c = 0x20; fwrite(&c,1,1,fp); /*   */

  c = 0x10; fwrite(&c,1,1,fp);
  c = 0x00; fwrite(&c,1,1,fp);
  c = 0x00; fwrite(&c,1,1,fp);
  c = 0x00; fwrite(&c,1,1,fp);

  c = 0x01; fwrite(&c,1,1,fp); /* PCM - no compression */
  c = 0x00; fwrite(&c,1,1,fp);
  c = 0x02; fwrite(&c,1,1,fp); /* 2 channels - stereo */
  c = 0x00; fwrite(&c,1,1,fp);

  sr1 = 1.0/(s1->dt);

  d =   (Long)sr1; if(!ifswab) d = swap4b(d); fwrite(&d,4,1,fp); /*  sample rate*/
  d = 4*(Long)sr1; if(!ifswab) d = swap4b(d); fwrite(&d,4,1,fp); /*4*sample rate*/

  c = 0x04; fwrite(&c,1,1,fp); /* block align # bytes / sample */
  c = 0x00; fwrite(&c,1,1,fp);
  c = 0x10; fwrite(&c,1,1,fp); /* bits per sample */
  c = 0x00; fwrite(&c,1,1,fp);

  c = 0x64; fwrite(&c,1,1,fp); /* d */
  c = 0x61; fwrite(&c,1,1,fp); /* a */
  c = 0x74; fwrite(&c,1,1,fp); /* t */
  c = 0x61; fwrite(&c,1,1,fp); /* a */

  d = (Long)(4*np); if(!ifswab) d = swap4b(d); fwrite(&d,4,1,fp); /* 4 * # samples */

  xmax = ymax = -1.0e20;
  xmin = ymin =  1.0e20;

  ts1 = s1->data;
  ts2 = s2->data;
  for(i=0; i<np; i++){
    rx = *ts1++;
    ry = *ts2++;
    if(rx>xmax) xmax = rx;
    if(ry>ymax) ymax = ry;
    if(rx<xmin) xmin = rx;
    if(ry<ymin) ymin = ry;
  }
  xmin = fabs(xmin);
  ymin = fabs(ymin);
  if(xmin>xmax) xmax = xmin;
  if(ymin>ymax) ymax = ymin;
  if(ymax>xmax) xmax = ymax;

  factor = 32767. / xmax;

  ts1 = s1->data;
  ts2 = s2->data;

  if(!ifswab){
    for(i=0; i<np; i++){
      rx  = *ts1++;
      ry  = *ts2++;
      ds1 = swap2b((short int)(rx*factor));
      ds2 = swap2b((short int)(ry*factor));
      fwrite(&ds1,2,1,fp);
      fwrite(&ds2,2,1,fp);
    }
  }
  else{
    for(i=0; i<np; i++){
      rx  = *ts1++;
      ry  = *ts2++;
      ds1 = (short int)(rx*factor) ;
      ds2 = (short int)(ry*factor) ;
      fwrite(&ds1,2,1,fp);
      fwrite(&ds2,2,1,fp);
    }
  }

  if(fp){ fclose(fp); fp=NULL; }
}
