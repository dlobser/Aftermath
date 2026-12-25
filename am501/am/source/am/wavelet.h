/***************************************
 Copyright 2015, by Greg Lobser as an
 unpublished work. All rights reserved.
 ***************************************/

#ifndef WAVELET
#define WAVELET

extern void wt1   ();
extern void daub4 ();
extern void pwtset();
extern void pwt   ();
extern void (*wtstep)();


extern double *vector      ();
extern void    free_vector ();

#endif
