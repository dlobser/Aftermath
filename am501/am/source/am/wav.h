/***************************************
 Copyright 2015, by Greg Lobser as an
 unpublished work. All rights reserved.
 ***************************************/

#ifndef WAV
#define WAV

extern void   clearWavParameters();
extern int    positionstr(char *str,FILE *fp);
extern void   wavread();
extern void   wavsummary();
extern void   wavwrite();
extern void   wavInit();

#endif
