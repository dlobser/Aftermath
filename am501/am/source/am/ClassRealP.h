/***************************************
 Copyright 2015, by Greg Lobser as an
 unpublished work. All rights reserved.
 ***************************************/

#ifndef ClassRealP
#define ClassRealP

#include "ClassP.h"
#include "ClassReal.h"

#define ITMAX 400
#define EPS   3.0e-7
#define ex10 2.302585092994046

extern void   getreal();
extern void   putreal();
extern CharP  prnreal();
extern CharP  idreal();
extern void   excreal();
extern DictP  ctxreal();
extern Long   cmpreal();

extern void dogcf();
extern void gser();

/********************************************/
/********************************************/

extern void addr();
extern void amax();
extern void amin();
extern void centerband();
extern void divr();
extern double dobetacf();
extern double dobetai();
extern void betai();
extern void doerf();
extern void doerfc();
extern double dogammln();
extern void dohms();
extern void doswab8();
extern void gammap();
extern void gammaq();
extern void gammln();
extern void mulr();
extern void nearestint();
extern void power();
extern void realabs();
extern void realacos();
extern void realasin();
extern void realatan();
extern void realatan2();
extern void realcos();
extern void realexp();
extern void realexp10();
extern void realln();
extern void reallog();
extern void realmax();
extern void realmin();
extern void realmod();
extern void realneg();
extern void realsin();
extern void realtan();
extern void Spl();
extern void splinv();
extern void sqrtr();
extern void subr();

#endif
