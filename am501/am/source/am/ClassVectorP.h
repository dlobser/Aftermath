/***************************************
 Copyright 2015, by Greg Lobser as an
 unpublished work. All rights reserved.
 ***************************************/

#ifndef ClassVectorP
#define ClassVectorP

#include "ClassP.h"
#include "ClassVector.h"
#include "global.h"

/********************************************/
extern void mtrxVcopycx();
extern void mtrxVcopycxy();
extern void mtrxVcopycy();
extern void mtrxVcopyrx();
extern void mtrxVcopyrxy();
extern void mtrxVcopyry();
extern void pltbackwall3d();
extern void pltrightwall3d();
extern void pltvdraw();

extern void pltspline();
extern void rangemax();
extern void rangemin();
/********************************************/

extern void   getvector();
extern void   putvector();
extern CharP  prnvector();
extern CharP  idvector();
extern void   excvector();
extern DictP  ctxvector();
extern Long   cmpvector();

extern void PKvctor_rtape();
extern void PKvctor_wtape();
extern void avread();
extern void avwrite();
extern void getHist();
extern void getvtag();
extern void getvtagfield();
extern void nvtagfields();
extern void shock();
extern void shock1();
extern void shock2();
extern void spline();
extern void vctor();
extern void vctorCompatible();
extern void vctoracclength();
extern void vctoradd();
extern void vctoraddone();
extern void vctoramax();
extern void vctoramin();
extern void vctorangles();
extern void vctoranglesinv();
extern void vctorappend();
extern void vctorarea();
extern void vctorbands();
extern void vctorclear();
extern void vctorcleartag();
extern void vctorcopyx();
extern void vctorcopyy();
extern void vctorcpy();
extern void vctorcwpsdbands();
extern void vctordirections();
extern void vctordiv();
extern void vctoredit();
extern void vctorenvelope();
extern void vctorextremes1();
extern void vctorextremes2();
extern void vctorfetch();
extern void vctorfitxy();
extern void vctorgetnp();
extern void vgnuwrite();
extern void vctorhistogram();
extern void vctorimax();
extern void vctorimin();
extern void vctorindex();
extern void vctorinterpxy();
extern void vctorinterpxY();
extern void vctorinterpXy();
extern void vctorinterpXY();
extern void vctorintersect1();
extern void vctorintersect2();
extern void vctorinsert();
extern void vctorispl();
extern void vctorlookup();
extern void vctormax();
extern void vctormin();
extern void vctormul();
extern void vctornorm();
extern void vctorpsdbands();
extern void vctorput();
extern void vctorrainflow();
extern void vctorreservoir();
extern void vctorremove();
extern void vctorreset();
extern void vctorresolve();
extern void vctorreverse();
extern void vctorrotate();
extern void vctorshow();
extern void vctorsort();
extern void vctorspl();
extern void vctorspline();
extern void vctorsplinexy();
extern void vctorsplint();
extern void vctorsplint_mono();
extern void vctorsqrt();
extern void vctorsub();
extern void vctorsubset();
extern void vctorsum();
extern void vctorswapxy();
extern void vctortmax();
extern void vctortmin();
extern void vctortruncate();
extern void vctorxmax();
extern void vctorxmin();
extern void vfunctionx();
extern void vfunctionxy();
extern void vfunctiony();
extern void vpack();

#endif
