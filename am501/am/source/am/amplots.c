/***************************************
 Copyright 2015, by Greg Lobser as an
 unpublished work. All rights reserved.
 ***************************************/

#include <stdio.h>
#include <string.h>
#include <math.h>

#include "errormsg.h"
#include "global.h"
#include "ClassReal.h"
#include "ClassInt.h"
#include "ClassOMatrix.h"
#include "ClassSignal.h"
#include "ClassVector.h"
#include "ClassRoot.h"

#define NPLOT 1000000
#define pi    3.141592653589793
#define pltcheck  \
   if (pltf==NULL){ printa("Error:  Plot file has not been opened.\n"); \
                    dostop(); return; }

extern int notstopped;

FILE *pltf;

/*h#f*/ void pltfile()
/*h# This command is waiting for further documentation.*/
{ char s1[KSTR],s2[KSTR];

  get(s2); pop(); /*h#i(string:fname)*/

  strcpy(s1,"amplotfile.");
  strcat(s1,s2);
  if ((pltf = fopen(s1,"wb"))==NULL) {
     printa("Unable to open plot file.\n");
     dostop(); return;
  }
}

/*h#f*/ void plt()
/*h# This command is waiting for further documentation.*/
{ char s[KSTR];

  pltcheck;
  get(s); pop(); /*h#i(string:s)*/

  fprintf(pltf,"%s\n",s);
} 

/*h#f*/ void plttitle()
/*h# This command is waiting for further documentation.*/
{ char s[KSTR];

  pltcheck;
  get(s); pop(); /*h#i(string:title)*/

  fprintf(pltf,"\"%s\" title\n",s);
} 

/*h#f*/ void pltxname()
/*h# This command is waiting for further documentation.*/
{ char s[KSTR];

  pltcheck;
  get(s); pop(); /*h#i(string:s)*/

  fprintf(pltf,"\"%s\" xname\n",s);
} 

/*h#f*/ void pltyname()
/*h# This command is waiting for further documentation.*/
{ char s[KSTR];

  pltcheck;
  get(s); pop(); /*h#i(string:s)*/

  fprintf(pltf,"\"%s\" yname\n",s);
} 

/*h#f*/ void pltclose()
/*h# This command is waiting for further documentation.*/
{ if(pltf){ fclose(pltf); pltf=NULL; }
  pltf = NULL;
}

/*h#f*/ void pltport()
/*h# This command is waiting for further documentation.*/
{ pltcheck;
  fprintf(pltf,"port\n");
}

/*h#f*/ void pltland()
/*h# This command is waiting for further documentation.*/
{ fprintf(pltf,"land\n");
}

/*h#f*/ void pltendplot()
/*h# This command is waiting for further documentation.*/
{ pltcheck;
  fprintf(pltf,"endplot\n");
}

/*h#f*/ void pltendpage()
/*h# This command is waiting for further documentation.*/
{ char Host[KSTR],Date[KSTR];

  pltcheck;

  getDate(); get(Date); pop();

  if(ifAftermathTag){
     fprintf(pltf,"PlotDict begin pagecoord end\n");
     fprintf(pltf,"-1 -1 -1 setjustify\n");
     fprintf(pltf,"0.05 0.0 setbox\n");
     fprintf(pltf,"[ [ 8\n");
     if ((version1<0)||(version2<0)||(version3<0)) {
       if(EditsWereOff){
          fprintf(pltf,"(Aftermath v%d.%d%dx ",
                        version1,version2,-version3);
          fprintf(pltf,"%s) /Tr\n",Date);
       }
       else{
          fprintf(pltf,"(Aftermath v%d.%d%dx ",
                        version1,version2,-version3);
          fprintf(pltf,"%s) /Tr\n",Date);
       }
     }
     else{
       if(EditsWereOff){
          fprintf(pltf,"(Aftermath v%d.%d%d ",
                        version1,version2,version3);
          fprintf(pltf,"%s) /Tr\n",Date);
       }
       else{
          fprintf(pltf,"(Aftermath v%d.%d%d ",
                        version1,version2,version3);
          fprintf(pltf,"%s) /Tr\n",Date);
       }
     }
     fprintf(pltf,"] ] .2 .2 textbox\n");
  }

  fprintf(pltf,"endpage\n");
}

#define dstr(x,s)                                \
  if (nfix>=0) sprintf(form,"%%.%.0ldf",nfix);    \
  else         sprintf(form,"%%.%.0lde",-nfix);   \
  sprintf(s,form,x);

/*h#f*/ void pltsdraw()
/*h# This command is waiting for further documentation.*/
{ SignalP s;
  DoubleP t;
  double t1,a,b;
  char sx[40],sy[40],form[20];
  Long i1,i2,i,k1,k2,k;

  pltcheck;
  get(&s); pop();                /*h#ia2b2(signal:s)*/
  if (test(0,doreal)){
     get(&t1);  pop();           /*h#ia1(real:t1)*/
     i1 = (t1-(s->t1))/(s->dt);
  }
  else { 
     if (test(0,doint)){         /*h#ib1(int:i1)*/
        get(&i1);  pop();
     }
     else i1 = 0; 
  }

  t  = s->data;
  i2 = s->np;
  if (((s->type)&1)==0){
     if (i2>(s->np)) i2 = (s->np);
     k1 = i1;
     for (k=k1; k<i2; k+=NPLOT){
        k2 = min(k1+NPLOT,i2);
        a = k*(s->dt)+(s->t1);
        b = *(t+k);
        dstr(a,sx); dstr(b,sy);
        fprintf(pltf,"%s %s DF\n",sx,sy);
        for (i=(k1+1); i<(k2-1); i++){
           a = i*(s->dt)+(s->t1);
           b = *(t+i);
           dstr(a,sx); dstr(b,sy);
           fprintf(pltf,"%s %s D\n",sx,sy);
        }
        a = (k2-1)*(s->dt)+(s->t1);
        b = *(t+k2-1);
        dstr(a,sx); dstr(b,sy);
        fprintf(pltf,"%s %s DL\n",sx,sy);
     }
  } 
}

/*h#f*/ void pltspline()
/*h# This command is waiting for further documentation.*/
{ VectorP v0,v2;
  DoubleP vx0,vy0,vx2,vy2;
  double x0,x1,xp0,xp1;
  double y0,y1,yp0,yp1;
  double ax,bx,cx,ay,by,cy;
  double cx1,cx2,cx3,cy1,cy2,cy3;
  Long   i,n;

  get(&v2); pop(); /*h#i(vector:v2)*/
  get(&v0); pop(); /*h#i(vector:v0)*/
  
  vx0 = v0->x;
  vy0 = v0->y;
  vx2 = v2->x;
  vy2 = v2->y;

  n = v0->np;

  fprintf(pltf,"%10.3le %10.3le moveto\n",*vx0,*vy0);
  for(i=1; i<n; i++){
    x0  = *vx0;        y0  = *vy0;
    x1  = *(vx0+1);    y1  = *(vy0+1);
    xp0 = *vx2;        yp0 = *vy2;
    xp1 = *(vx2+1);    yp1 = *(vy2+1);

    ax = (xp1-xp0)/6;
    bx = xp0/2;
    cx = (6*x1 - 6*x0 - xp1 - 2*xp0)/6;

    ay = (yp1-yp0)/6;
    by = yp0/2;
    cy = (6*y1 - 6*y0 - yp1 - 2*yp0)/6;

    cx1 =  x0 + cx/3;
    cx2 = cx1 + (bx+cx)/3;
    cx3 =  x1;

    cy1 =  y0 + cy/3;
    cy2 = cy1 + (by+cy)/3;
    cy3 =  y1;
    
    fprintf(pltf,"%10.3le %10.3le %10.3le %10.3le %10.3le %10.3le curveto\n",
            cx1,cy1,cx2,cy2,cx3,cy3);

    vx0++; vx2++; vy0++; vy2++;
  } 
}

/*h#f*/ void pltvdraw()
/*h# This command is waiting for further documentation.*/
{ VectorP v;
  DoubleP x,y;
  double  a,b;
  char sx[40],sy[40],form[20];
  Long i,k1,k2,k,np;

  pltcheck;
  get(&v); pop(); /*h#i(vector:v)*/

  x  = v->x;
  y  = v->y;
  np = v->np;
  k1 = 0;
  for (k=k1; k<np; k+=NPLOT){
     k2 = min(k+NPLOT,(np-1));
     a  = *(x+k);
     b  = *(y+k);
     dstr(a,sx); dstr(b,sy);
     fprintf(pltf,"%s %s DF\n",sx,sy);
     for (i=k+1; i<k2; i++){
        a = *(x+i);
        b = *(y+i);
        dstr(a,sx); dstr(b,sy);
        fprintf(pltf,"%s %s D\n",sx,sy);
     }
     a = *(x+k2);
     b = *(y+k2);
     dstr(a,sx); dstr(b,sy);
     fprintf(pltf,"%s %s DL\n",sx,sy);
  }
}

OMatrixP mat;
DoubleP  xp,yp,mp;
double   xx,yy,zz;
double   xo,xd,xm;
double   yo,yd,ym;
double   zo,zd,zm;
double   xt,yt;
double   xframe,yframe;
double   x,y,z,xw,yw,zw;
double   xsize,ysize,angle;
Long     x1,x2,x3,x4;
Long     Y1,y2,y3,y4;
int      Linx,Liny,Linz;

void xyz(x,y,xx,yy,zz)
LongP x,y;
double xx,yy,zz;
{ double Xo,Yo,Zo;
  double Xm,Ym,Zm;

  if (zz>zm) zz=zm; else if (zz<zo) zz=zo;

  Xo = xo;
  Yo = yo;
  Zo = zo;
  Xm = xm;
  Ym = ym;
  Zm = zm;

  if (!Linx){ xx=log(xx); Xo=log(xo); Xm=log(xm); }
  if (!Liny){ yy=log(yy); Yo=log(yo); Ym=log(ym); }
  if (!Linz){ zz=log(zz); Zo=log(zo); Zm=log(zm); }

  xw =    xsize *(xx-Xo)/(Xm-Xo);
  yw = (1-ysize)*(yy-Yo)/(Ym-Yo);
  zw =    ysize *(zz-Zo)/(Zm-Zo);
  xt = 1-xsize+xw-(yw*(1-xsize)/(1-ysize));
  yt = yw + zw;
  *x = xt * xframe * dpi;
  *y = yt * yframe * dpi;
}

#define Xlabel(x,x1) fprintf(pltf,"%ld %.2le XL\n",x1,x);
#define Ylabel(y,x1,Y1) fprintf(pltf,"%ld %ld %.2le YL\n",x1,Y1,y);
#define Zlabel(y,x1) fprintf(pltf,"%ld %.2le ZL\n",x1,y);

/*h#f*/ void pltgrid3d()
/*h# This command is waiting for documentation.*/
{ Long   i,j;

  pltcheck;

  if (AssertStack(13,doreal,doreal,
                     doreal,doreal,doreal,
                     doreal,doreal,doreal,
                     doreal,doreal,doreal,
                     doreal,doreal       )) StackError("real","grid3d");

  get(&angle);  pop(); /*h#i(real:angle)*/
  get(&ysize);  pop(); /*h#i(real:ysize)*/
  get(&zm);     pop(); /*h#i(real:zm)*/
  get(&zd);     pop(); /*h#i(real:zd)*/
  get(&zo);     pop(); /*h#i(real:zo)*/
  get(&ym);     pop(); /*h#i(real:ym)*/
  get(&yd);     pop(); /*h#i(real:yd)*/
  get(&yo);     pop(); /*h#i(real:yo)*/
  get(&xm);     pop(); /*h#i(real:xm)*/
  get(&xd);     pop(); /*h#i(real:xd)*/
  get(&xo);     pop(); /*h#i(real:xo)*/
  get(&yframe); pop(); /*h#i(real:yframe)*/
  get(&xframe); pop(); /*h#i(real:xframe)*/

  Linx = (xd!=0.0);
  Liny = (yd!=0.0);
  Linz = (zd!=0.0);
  
  xsize = (xframe-((1-ysize)*yframe/tan(angle*pi/180.)))/xframe;

  fprintf(pltf,".02 0 0 0 0 0 setline\n");
  xyz(&x1,&Y1,xo,yo,zo); fprintf(pltf,"%ld %ld DF\n",x1,Y1);
  xyz(&x1,&Y1,xo,ym,zo); fprintf(pltf,"%ld %ld DL\n",x1,Y1);
  xyz(&x1,&Y1,xo,ym,zo); fprintf(pltf,"%ld %ld DF\n",x1,Y1);
  xyz(&x1,&Y1,xo,ym,zm); fprintf(pltf,"%ld %ld DL\n",x1,Y1);
  xyz(&x1,&Y1,xm,yo,zo); fprintf(pltf,"%ld %ld DF\n",x1,Y1);
  xyz(&x1,&Y1,xm,ym,zo); fprintf(pltf,"%ld %ld DL\n",x1,Y1);
  xyz(&x1,&Y1,xm,ym,zo); fprintf(pltf,"%ld %ld DF\n",x1,Y1);
  xyz(&x1,&Y1,xm,ym,zm); fprintf(pltf,"%ld %ld DL\n",x1,Y1);

  xyz(&x1,&Y1,xo,yo,zo); fprintf(pltf,"%ld %ld DF\n",x1,Y1);
  xyz(&x1,&Y1,xm,yo,zo); fprintf(pltf,"%ld %ld DL\n",x1,Y1);
  xyz(&x1,&Y1,xm,yo,zo); fprintf(pltf,"%ld %ld DF\n",x1,Y1);
  xyz(&x1,&Y1,xm,yo,zm); fprintf(pltf,"%ld %ld DL\n",x1,Y1);
  xyz(&x1,&Y1,xo,ym,zo); fprintf(pltf,"%ld %ld DF\n",x1,Y1);
  xyz(&x1,&Y1,xm,ym,zo); fprintf(pltf,"%ld %ld DL\n",x1,Y1);
  xyz(&x1,&Y1,xm,ym,zo); fprintf(pltf,"%ld %ld DF\n",x1,Y1);
  xyz(&x1,&Y1,xm,ym,zm); fprintf(pltf,"%ld %ld DL\n",x1,Y1);

  xyz(&x1,&Y1,xo,ym,zo); fprintf(pltf,"%ld %ld DF\n",x1,Y1);
  xyz(&x1,&Y1,xm,ym,zo); fprintf(pltf,"%ld %ld DL\n",x1,Y1);
  xyz(&x1,&Y1,xm,yo,zo); fprintf(pltf,"%ld %ld DF\n",x1,Y1);
  xyz(&x1,&Y1,xm,ym,zo); fprintf(pltf,"%ld %ld DL\n",x1,Y1);
  xyz(&x1,&Y1,xo,ym,zm); fprintf(pltf,"%ld %ld DF\n",x1,Y1);
  xyz(&x1,&Y1,xm,ym,zm); fprintf(pltf,"%ld %ld DL\n",x1,Y1);
  xyz(&x1,&Y1,xm,yo,zm); fprintf(pltf,"%ld %ld DF\n",x1,Y1);
  xyz(&x1,&Y1,xm,ym,zm); fprintf(pltf,"%ld %ld DL\n",x1,Y1);

  fprintf(pltf,"0 0 0 0 0 0 setline\n");

  if(Linx) for (x=xo+xd; x<(xm-(xd/2.)); x+=xd){
     xyz(&x2,&y2,x,yo,zo); fprintf(pltf,"%ld %ld DF\n",x2,y2);
     xyz(&x1,&Y1,x,ym,zo); fprintf(pltf,"%ld %ld DL\n",x1,Y1);
     xyz(&x1,&Y1,x,ym,zo); fprintf(pltf,"%ld %ld DF\n",x1,Y1);
     xyz(&x1,&Y1,x,ym,zm); fprintf(pltf,"%ld %ld DL\n",x1,Y1);
  }
  else for (x=xo*10; x<xm; x*=10){
     xyz(&x2,&y2,x,yo,zo); fprintf(pltf,"%ld %ld DF\n",x2,y2);
     xyz(&x1,&Y1,x,ym,zo); fprintf(pltf,"%ld %ld DL\n",x1,Y1);
     xyz(&x1,&Y1,x,ym,zo); fprintf(pltf,"%ld %ld DF\n",x1,Y1);
     xyz(&x1,&Y1,x,ym,zm); fprintf(pltf,"%ld %ld DL\n",x1,Y1);
  }
  if (Liny) for (y=yo+yd; y<(ym-(yd/2.)); y+=yd){
     xyz(&x2,&y2,xo,y,zo); fprintf(pltf,"%ld %ld DF\n",x2,y2);
     xyz(&x1,&Y1,xm,y,zo); fprintf(pltf,"%ld %ld DL\n",x1,Y1);
     xyz(&x1,&Y1,xm,y,zo); fprintf(pltf,"%ld %ld DF\n",x1,Y1);
     xyz(&x1,&Y1,xm,y,zm); fprintf(pltf,"%ld %ld DL\n",x1,Y1);
  }
  else for (y=yo*10; y<ym; y*=10){
     xyz(&x2,&y2,xo,y,zo); fprintf(pltf,"%ld %ld DF\n",x2,y2);
     xyz(&x1,&Y1,xm,y,zo); fprintf(pltf,"%ld %ld DL\n",x1,Y1);
     xyz(&x1,&Y1,xm,y,zo); fprintf(pltf,"%ld %ld DF\n",x1,Y1);
     xyz(&x1,&Y1,xm,y,zm); fprintf(pltf,"%ld %ld DL\n",x1,Y1);
  }

  if (Linz) for (z=zo+zd; z<(zm-(zd/2.)); z+=zd){
     xyz(&x2,&y2,xo,ym,z); fprintf(pltf,"%ld %ld DF\n",x2,y2);
     xyz(&x1,&Y1,xm,ym,z); fprintf(pltf,"%ld %ld DL\n",x1,Y1);
     xyz(&x1,&Y1,xm,yo,z); fprintf(pltf,"%ld %ld DF\n",x1,Y1);
     xyz(&x1,&Y1,xm,ym,z); fprintf(pltf,"%ld %ld DL\n",x1,Y1);
  }
  else for (z=zo*10; z<zm; z*=10){
     xyz(&x2,&y2,xo,ym,z); fprintf(pltf,"%ld %ld DF\n",x2,y2);
     xyz(&x1,&Y1,xm,ym,z); fprintf(pltf,"%ld %ld DL\n",x1,Y1);
     xyz(&x1,&Y1,xm,yo,z); fprintf(pltf,"%ld %ld DF\n",x1,Y1);
     xyz(&x1,&Y1,xm,ym,z); fprintf(pltf,"%ld %ld DL\n",x1,Y1);
  }

  if (Linx) for (x=xo; x<=xm; x+=xd){
     xyz(&x1,&Y1,x,yo,zo); Xlabel(x,x1);
  }
  else{
     for (x=xo; x<xm; x*=10){ xyz(&x1,&Y1,x,yo,zo); Xlabel(x,x1); }
     xyz(&x1,&Y1,xm,yo,zo); Xlabel(xm,x1);
  }

  xyz(&x1,&Y1,xo,yo,zo);
  if (Liny){ 
     xyz(&x2,&y2,xo,yo+yd,zo);
  }
  else{
     if ((10*yo)<=ym){
        xyz(&x2,&y2,xo,yo*10,zo);
     }
     else{
        xyz(&x2,&y2,xo,ym,zo);
     }
  }
     
  if((y2-Y1)>50){
     if (Liny) for (y=yo; y<(ym-(yd/2.)); y+=yd){ 
        xyz(&x1,&Y1,xo,y,zo); 
        if (fabs(y)<(1.e-10)) y=0.0;
        Ylabel(y,x1,Y1); 
     }
     else for (y=yo; y<ym; y*=10){ 
        xyz(&x1,&Y1,xo,y,zo); 
        Ylabel(y,x1,Y1); 
     }
  }
  else{
     xyz(&x1,&Y1,xo,yo,zo); Ylabel(yo,x1,Y1);
  }

  xyz(&x1,&Y1,xo,ym,zo); Ylabel(ym,x1,Y1-15);
  xyz(&x1,&Y1,xo,ym,zo); Zlabel(zo,Y1+15);

  if (Linz){ 
     xyz(&x2,&y2,xo,ym,zo+zd);
  }
  else{
     if ((10*zo)<=zm){
        xyz(&x2,&y2,xo,ym,zo*10);
     }
     else{
        xyz(&x2,&y2,xo,ym,zm);
     }
  }
     
  if((y2-Y1)>50){
     if (Linz) for (z=zo+zd; z<=zm; z+=zd){ 
        xyz(&x1,&Y1,xo,ym,z); 
        if (fabs(z)<(1.e-10)) z=0.0;
        Zlabel(z,Y1); 
     }
     else for (z=zo*10; z<=zm; z*=10){ 
        xyz(&x1,&Y1,xo,ym,z); 
        Zlabel(z,Y1); 
     }
  }
  else{
     xyz(&x1,&Y1,xo,ym,zm); Zlabel(zm,Y1);
  }
}
     
void coord(x,y,i,j)
LongP x,y;
Long i,j;
{ double Xo,Yo,Zo;
  double Xm,Ym,Zm;

  xx = *(xp+(i));
  yy = *(yp+(j));
  zz = *omptr(mp,(i),(j),mat->nr);

  if (zz>zm) zz=zm; else if (zz<zo) zz=zo;

  Xo = xo;
  Yo = yo;
  Zo = zo;
  Xm = xm;
  Ym = ym;
  Zm = zm;

  if (!Linx){ xx=log(xx); Xo=log(xo); Xm=log(xm); }
  if (!Liny){ yy=log(yy); Yo=log(yo); Ym=log(ym); }
  if (!Linz){ zz=log(zz); Zo=log(zo); Zm=log(zm); }

  xw =    xsize *(xx-Xo)/(Xm-Xo);
  yw = (1-ysize)*(yy-Yo)/(Ym-Yo);
  zw =    ysize *(zz-Zo)/(Zm-Zo);
  xx = 1-xsize+xw-(yw*(1-xsize)/(1-ysize));
  yy = yw + zw;
  *x = xx * xframe * dpi;
  *y = yy * yframe * dpi;
}

/*h#f*/ void pltdraw3d()
/*h# This command is waiting for further documentation.*/
{ VectorP vx,vy;
  Long   nx,ny,m,n;
  Long   i,j,i1,j1,k,mn,a,b,aa,bb;
  double lthick;

  pltcheck;

  Linx = (xd!=0.0);
  Liny = (yd!=0.0);
  Linz = (zd!=0.0);

  if (AssertStack(17,doreal,  doreal,  doreal,
                     doreal,  doreal,  doreal,
                     doreal,  doreal,  doreal,
                     doreal,  doreal,  doreal,
                     doreal,  doreal,
                     dovector,dovector,
                     doomatrix           )) StackError("real","draw3d");

  get(&mat);    pop(); /*h#i(matrix:mat)*/
  get(&vy);     pop(); /*h#i(vector:vy)*/
  get(&vx);     pop(); /*h#i(vector:vx)*/
  get(&angle);  pop(); /*h#i(real:angle)*/
  get(&ysize);  pop(); /*h#i(real:ysize)*/
  get(&zm);     pop(); /*h#i(real:zm)*/
  get(&zd);     pop(); /*h#i(real:zd)*/
  get(&zo);     pop(); /*h#i(real:zo)*/
  get(&ym);     pop(); /*h#i(real:ym)*/
  get(&yd);     pop(); /*h#i(real:yd)*/
  get(&yo);     pop(); /*h#i(real:yo)*/
  get(&xm);     pop(); /*h#i(real:xm)*/
  get(&xd);     pop(); /*h#i(real:xd)*/
  get(&xo);     pop(); /*h#i(real:xo)*/
  get(&yframe); pop(); /*h#i(real:yframe)*/
  get(&xframe); pop(); /*h#i(real:xframe)*/
  get(&lthick); pop(); /*h#i(real:lthick)*/

  xsize = (xframe-((1-ysize)*yframe/tan(angle*pi/180.)))/xframe;

  xp = vx->y;
  yp = vy->y;
  mp = mat->data;
  nx = vx->np;
  ny = vy->np;

  if ((ny!=mat->nc)||(nx!=mat->nr)){
     printm(
        "draw3d:  Vector dimensions are incompatible with matrix dimensions"
     );
     dostop(); return;
  }

  m  = nx-2;
  n  = ny-2;
  mn = m+n;

  fprintf(pltf,"%lf 0 0 0 0 0 setline\n",lthick);

  for(k=0; k<=mn; k++){
     aa = max((n-k),0);
     j  = mn-k;
     bb = min(j,n);
     i  = m-min(k,m);
     for(a=bb; a>=aa; a--){
        j  = a;
        i1 = i+1;
        j1 = j+1;
        coord(&x1,&Y1,i ,j ); fprintf(pltf,"%ld %ld "   ,x1,Y1);
        coord(&x2,&y2,i1,j ); fprintf(pltf,"%ld %ld "   ,x2,y2);
        coord(&x3,&y3,i1,j1); fprintf(pltf,"%ld %ld "   ,x3,y3);
        coord(&x4,&y4,i ,j1); fprintf(pltf,"%ld %ld Q\n",x4,y4);
        i++;
     }
  }
}

/*h#f*/ void pltbackwall3d()
/*h# This command is waiting for further documentation.*/
{ VectorP vx;
  Long    nx;
  Long    i,j,i1,j1,k,a,b,aa,bb;

  pltcheck;

  if (AssertStack(14,doreal,  doreal,
                     doreal,  doreal,  doreal,
                     doreal,  doreal,  doreal,
                     doreal,  doreal,  doreal,
                     doreal,  doreal,
                     dovector )
  ) StackError("vector","backwall");

  get(&vx);     pop(); /*h#i(vector:vx)*/
  get(&angle);  pop(); /*h#i(real:angle)*/
  get(&ysize);  pop(); /*h#i(real:ysize)*/
  get(&zm);     pop(); /*h#i(real:zm)*/
  get(&zd);     pop(); /*h#i(real:zd)*/
  get(&zo);     pop(); /*h#i(real:zo)*/
  get(&ym);     pop(); /*h#i(real:ym)*/
  get(&yd);     pop(); /*h#i(real:yd)*/
  get(&yo);     pop(); /*h#i(real:yo)*/
  get(&xm);     pop(); /*h#i(real:xm)*/
  get(&xd);     pop(); /*h#i(real:xd)*/
  get(&xo);     pop(); /*h#i(real:xo)*/
  get(&yframe); pop(); /*h#i(real:yframe)*/
  get(&xframe); pop(); /*h#i(real:xframe)*/

  Linx = (xd!=0.0);
  Liny = (yd!=0.0);
  Linz = (zd!=0.0);

  xsize = (xframe-((1-ysize)*yframe/tan(angle*pi/180.)))/xframe;

  xp = vx->x;
  yp = vx->y;
  nx = vx->np;
  fprintf(pltf,"polygons\n");
  xyz(&x1,&Y1,*xp,ym,zo); fprintf(pltf,"%ld %ld DF\n",x1,Y1);
  for(k=0; k<nx; k++){
     xyz(&x1,&Y1,*xp++,ym,*yp++); fprintf(pltf,"%ld %ld D\n",x1,Y1);
  }
  xp--;
  xyz(&x1,&Y1,*xp,ym,zo); fprintf(pltf,"%ld %ld DL\n",x1,Y1);

  xp = vx->x;
  yp = vx->y;
  nx = vx->np;
  fprintf(pltf,"ptlines\n");
  xyz(&x1,&Y1,*xp++,ym,*yp++); fprintf(pltf,"%ld %ld DF\n",x1,Y1);
  for(k=1; k<(nx-1); k++){
     xyz(&x1,&Y1,*xp++,ym,*yp++); fprintf(pltf,"%ld %ld D\n",x1,Y1);
  }
  xyz(&x1,&Y1,*xp,ym,*yp); fprintf(pltf,"%ld %ld DL\n",x1,Y1);
}

/*h#f*/ void pltrightwall3d()
/*h# This command is waiting for further documentation.*/
{ VectorP vy;
  Long   nx;
  Long   i,j,i1,j1,k,a,b,aa,bb;

  pltcheck;

  if (AssertStack(14,doreal,  doreal,
                     doreal,  doreal,  doreal,
                     doreal,  doreal,  doreal,
                     doreal,  doreal,  doreal,
                     doreal,  doreal,
                     dovector )
  ) StackError("vector","rightwall");

  get(&vy);     pop(); /*h#i(vector:vy)*/
  get(&angle);  pop(); /*h#i(real:angle)*/
  get(&ysize);  pop(); /*h#i(real:ysize)*/
  get(&zm);     pop(); /*h#i(real:zm)*/
  get(&zd);     pop(); /*h#i(real:zd)*/
  get(&zo);     pop(); /*h#i(real:zo)*/
  get(&ym);     pop(); /*h#i(real:ym)*/
  get(&yd);     pop(); /*h#i(real:yd)*/
  get(&yo);     pop(); /*h#i(real:yo)*/
  get(&xm);     pop(); /*h#i(real:xm)*/
  get(&xd);     pop(); /*h#i(real:xd)*/
  get(&xo);     pop(); /*h#i(real:xo)*/
  get(&yframe); pop(); /*h#i(real:yframe)*/
  get(&xframe); pop(); /*h#i(real:xframe)*/

  Linx = (xd!=0.0);
  Liny = (yd!=0.0);
  Linz = (zd!=0.0);

  xsize = (xframe-((1-ysize)*yframe/tan(angle*pi/180.)))/xframe;

  xp = vy->x;
  yp = vy->y;
  nx = vy->np;
  fprintf(pltf,"polygons\n");
  xyz(&x1,&Y1,xm,*xp,zo); fprintf(pltf,"%ld %ld DF\n",x1,Y1);
  for(k=0; k<nx; k++){
     xyz(&x1,&Y1,xm,*xp++,*yp++); fprintf(pltf,"%ld %ld D\n",x1,Y1);
  }
  xp--;
  xyz(&x1,&Y1,xm,*xp,zo); fprintf(pltf,"%ld %ld DL\n",x1,Y1);

  xp = vy->x;
  yp = vy->y;
  nx = vy->np;
  fprintf(pltf,"ptlines\n");
  xyz(&x1,&Y1,xm,*xp++,*yp++); fprintf(pltf,"%ld %ld DF\n",x1,Y1);
  for(k=1; k<(nx-1); k++){
     xyz(&x1,&Y1,xm,*xp++,*yp++); fprintf(pltf,"%ld %ld D\n",x1,Y1);
  }
  xyz(&x1,&Y1,xm,*xp,*yp); fprintf(pltf,"%ld %ld DL\n",x1,Y1);
}
