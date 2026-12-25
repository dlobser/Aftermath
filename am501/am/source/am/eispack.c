/***************************************
 Copyright 2015, by Greg Lobser as an
 unpublished work. All rights reserved.
 ***************************************/

#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
// #include <malloc.h>
#include <math.h>
#include "errormsg.h"
#include "global.h"
#include "ClassMatrix.h"
#include "ClassRoot.h"
#include "eispack.h"

void display_mat(str,ar,nr,nc)
char *str;
double **ar;
Long     nr,nc;
{ Long i,j;
  printf("----- Matrix: %s -----\n",str);
  for(i=1; i<=nr; i++){
     printf("%2ld:  ",i);
     for(j=1; j<=nc; j++){
        printf("%12.3le",ar[i][j]);
     }
     printf("\n");
  }
  printf("---------------\n");
}

void display_vec(str,ar,nc)
char *str;
double *ar;
Long     nc;
{ Long i;
  printf("----- Vector: %s -----\n",str);
  for(i=1; i<=nc; i++){
     printf("%12.3le",ar[i]);
  }
  printf("\n");
  printf("---------------\n");
}

double*  create_vect(n)
Long n;
{ double* av;

  av = (double*)malloc((n+1)*sizeof(double));
  return(av);
}

double** create_mat(nr,nc)
Long nr,nc;
{ static double** ar;
  Long i,j;

  ar = (double**)malloc((nr+1)*sizeof(double*));
  for(i=1; i<=nr; i++){
    ar[i] = (double*)malloc((nc+1)*sizeof(double));
  }
  return(ar);
}

void free_vect(a)
double*a;
{ free(a);
}

void free_mat(a,n)
double**a;
Long n;
{ Long i;
  for(i=n; i>=1; i--){
     free(a[i]);
  }
  free(a);
}

void copy_mat(a,ar)
MatrixP a;
double** ar;
{ Long    i,j,nr,nc;
  DoubleP mp;

  nr = a->nr;
  nc = a->nc;
  mp = a->data;

  for(i=1; i<=nr; i++){
     for(j=1; j<=nc; j++){
        ar[i][j] = *mptr(mp,i-1,j-1,nr);
     }
  }
}
 
void get_mat(a,ar,nr,nc)
MatrixP  a;
double** ar;
Long     nr,nc;
{ Long    i,j;
  DoubleP mp;

  a->nr = nr;
  a->nc = nc;
  mp = a->data;

  for(i=1; i<=nr; i++){
     for(j=1; j<=nc; j++){
        *mptr(mp,i-1,j-1,nr) = ar[i][j];
     }
  }
}
 
void get_vect(a,ar,n)
MatrixP a;
double*  ar;
Long     n;
{ Long    i,j;
  DoubleP mp;

  a->nr = 1;
  a->nc = n;
  mp    = a->data;

  for(i=1; i<=n; i++){
     *mptr(mp,0,i-1,1) = ar[i];
  }
}
 
double dsign(x,y)
double x,y;
{ static double z;
  if(     y<0.0) z = -fabs(x);
  else if(y>0.0) z =  fabs(x);
  else           z = 0.0; 
  return(z);
}
 

Long min0(i,j)
Long i,j;
{ static Long k;

  if(i<j) k=i; else k=j;
  return(k);
}

void eis_cdiv(ar,ai,br,bi,cr,ci)
double ar,ai,br,bi,*cr,*ci;
{ double s,ars,ais,brs,bis;
  s = fabs(br) + fabs(bi);
  ars = ar/s;
  ais = ai/s;
  brs = br/s;
  bis = bi/s;
  s   = (brs*brs)+(bis*bis);
  *cr = (ars*brs + ais*bis)/s;
  *ci = (ais*brs - ars*bis)/s;
}

void eis_csroot(xr,xi,yr,yi)
double xr,xi,*yr,*yi;
{ double s,tr,ti;
  tr = xr;
  ti = xi;
  s  = sqrt(0.5*(eis_pythag(tr,ti)+fabs(tr)));
  if(tr>=0.0) *yr =  s;
  if(ti< 0.0)  s  = -s; 
  if(tr<=0.0) *yi =  s;
  if(tr< 0.0) *yr = 0.5*(ti/(*yi));
  if(tr> 0.0) *yi = 0.5*(ti/(*yr));
}


double eis_pythag(a,b)
double a,b;
{ static double pyth;
  double p,r,s,t,u,am,bm;

  am = fabs(a);
  bm = fabs(b);
  if(am>bm) p=am; else p=bm;

  if(p==0.0){
     pyth = 0.0;
     return(pyth);
  }
  if(am<bm) r=am; else r=bm;
  r /= p;
  r *= r;
  t = 4.0 + r;
  while(t!=4.0){
     s  = r/t;
     u  = 1.0 + 2.0*s;
     p *= u;
     r = (s*s*r)/(u*u);
     t = 4.0 + r;
  }
  pyth = p;
  return(pyth);
}

void cbabk2(nm,n,low,igh,scale,m,zr,zi)
Long    nm,n,low,igh,m;
double *scale,**zr,**zi;
{ Long   i,j,k,ii;
  double s;

  if(m==0) return;
  if(igh!=low){
     for(i=low; i<=igh; i++){
         s = scale[i];
         for(j=1; j<=m; j++){
            zr[i][j] *= s;
            zi[i][j] *= s;
         }
     }
  }
  for(ii=1; ii<=n; ii++){
     i = ii;
     if((i<low)||(i>igh)){
         if(i<low) i = low-ii;
         k = scale[i];
         if(k!=i){
            for(j=1; j<=m; j++){
               s        = zr[i][j];
               zr[i][j] = zr[k][j];
               zr[k][j] = s;
               s        = zi[i][j];
               zi[i][j] = zi[k][j];
               zi[k][j] = s;
            }
         }
     }
  }
}

void cbal(nm,n,ar,ai,low,igh,scale)
Long   nm,n,*low,*igh;
double **ar,**ai,*scale;
{ double c,f,g,r,s,b2,radix;
  Long   i,j,k,l,m,jj,iexc;
  int    noconv;

       radix = 16.0;
       b2    = radix*radix;
       k     = 1;
       l     = n;
       goto L100;

L20:   scale[m] = j;
       if(j==m) goto L50; 
       for(i=1; i<=l; i++){
          f        = ar[i][j];
          ar[i][j] = ar[i][m];
          ar[i][m] = f;
          f        = ai[i][j];
          ai[i][j] = ai[i][m];
          ai[i][m] = f;
       }
       for(i=k; i<=n; i++){
          f        = ar[j][i];
          ar[j][i] = ar[m][i];
          ar[m][i] = f;
          f        = ai[j][i];
          ai[j][i] = ai[m][i];
          ai[m][i] = f;
       }

L50:   if(iexc==1) goto L80; else if(iexc==2) goto L130;

L80:   if(l==1) goto L280;
       l--;
L100:  for(jj=1; jj<=l; jj++){
          j = l+1-jj;
          for(i=1; i<=l; i++){
             if(i!=j){
                if((ar[j][i]!=0.0)||(ai[j][i]!=0.0)) goto L120;
             }
          }
          m    = l;
          iexc = 1;
          goto L20;
L120:     ;
       }
       goto L140;
L130:  k++;
L140:  for(j=k; j<=l; j++){
          for(i=k; i<=l; i++){
             if(i!=j){
                if((ar[i][j]!=0.0)||(ai[i][j]!=0.0)) goto L170;
             }
          }
          m    = k;
          iexc = 2;
          goto L20;
L170:     ;
       }

       for(i=k; i<=l; i++){
          scale[i] = 1.0;
       }

L190:  noconv = 0;

       for(i=k; i<=l; i++){
          c = r = 0.0;
          for(j=k; j<=l; j++){
             if(j!=i){
                c += fabs(ar[j][i]) + fabs(ai[j][i]);
                r += fabs(ar[i][j]) + fabs(ai[i][j]);
             }
          }
          if((c!=0.0)&&(r!=0.0)){
              g = r/radix;
              f = 1.0;
              s = c + r;
              while(c<g){
                 f *= radix;
                 c *= b2;
              }
              g = r*radix;
              while(c>=g){
                 f /= radix;
                 c /= b2;
              }
              if(((c+r)/f)<(.95*s)){
                 g = 1/f;
                 scale[i] *= f;
                 noconv = 1;
                 for(j=k; j<=n; j++){
                    ar[i][j] *= g;
                    ai[i][j] *= g;
                 }
                 for(j=1; j<=l; j++){
                    ar[j][i] *= f;
                    ai[j][i] *= f;
                 }
              }
          }
       }

       if(noconv) goto L190;
L280:  *low = k;
       *igh = l;
}

void corth(nm,n,low,igh,ar,ai,ortr,orti)
Long nm,n,low,igh;
double **ar,**ai,*ortr,*orti;
{ Long i,j,m,ii,jj,la,mp,kp1;
  double f,g,h,fi,fr,scale;

       la  = igh-1;
       kp1 = low+1;
       if(la<kp1) return;

       for(m=kp1; m<=la; m++){
          h = 0.0;
          ortr[m] = 0.0;
          orti[m] = 0.0;
          scale   = 0.0;
          for(i=m; i<=igh; i++){
             scale += fabs(ar[i][m-1]) + fabs(ai[i][m-1]);
          }
          if(scale==0.0) goto L180;
          mp = m + igh;
          for(ii=m; ii<=igh; ii++){
             i = mp-ii;
             ortr[i] = ar[i][m-1]/scale;
             orti[i] = ai[i][m-1]/scale;
             h += (ortr[i]*ortr[i])+(orti[i]*orti[i]);
          }
          g = sqrt(h);
          f = eis_pythag(ortr[m],orti[m]);
          if(f!=0.0){
             h += f*g;
             g /= f;
             ortr[m] = (1+g)*ortr[m];
             orti[m] = (1+g)*orti[m];
          }
          else{
             ortr[m]    = g;
             ar[m][m-1] = scale;
          }
          for(j=m; j<=n; j++){
             fr = 0.0;
             fi = 0.0;
             for(ii=m; ii<=igh; ii++){
                i = mp-ii;
                fr += (ortr[i]*ar[i][j])+(orti[i]*ai[i][j]);
                fi += (ortr[i]*ai[i][j])-(orti[i]*ar[i][j]);
             }
             fr /= h;
             fi /= h;
             for(i=m; i<=igh; i++){
                ar[i][j] = ar[i][j] - (fr*ortr[i]) + (fi*orti[i]);
                ai[i][j] = ai[i][j] - (fr*orti[i]) - (fi*ortr[i]);
             }
          }
          for(i=1; i<=igh; i++){
             fr = 0.0;
             fi = 0.0;
             for(jj=m; jj<=igh; jj++){
                j  = mp-jj;
                fr += (ortr[j]*ar[i][j])-(orti[j]*ai[i][j]);
                fi += (ortr[j]*ai[i][j])+(orti[j]*ar[i][j]);
             }
             fr /= h;
             fi /= h;
             for(j=m; j<=igh; j++){
                ar[i][j] = ar[i][j] - (fr*ortr[j]) - (fi*orti[j]);
                ai[i][j] = ai[i][j] + (fr*orti[j]) - (fi*ortr[j]);
             }
          }
          ortr[m]    = scale * ortr[m];
          orti[m]    = scale * orti[m];
          ar[m][m-1] = -g * ar[m][m-1];
          ai[m][m-1] = -g * ai[m][m-1];
L180:;
       }
}

void comqr2(nm,n,low,igh,ortr,orti,hr,hi,wr,wi,zr,zi,ierr)
Long nm,n,low,igh,*ierr;
double *ortr,*orti,**hr,**hi,*wr,*wi,**zr,**zi;
{ Long i,j,k,l,m,en,ii,jj,ll,nn,ip1;
  Long itn,its,lp1,enm1,iend;
  double si,sr,ti,tr,xi,xr,yi,yr,zzi,zzr,norm,tst1,tst2;

       *ierr = 0;
       for(j=1; j<=n; j++){
          for(i=1; i<=n; i++){
             zr[i][j] = 0.0;
             zi[i][j] = 0.0;
          }
          zr[j][j] = 1.0;
       }

       iend = igh - low - 1;
       if(iend<0) goto L180; else if(iend==0) goto L150; else goto L105;

L105:  for(ii=1; ii<=iend; ii++){
          i = igh - ii;
          if((ortr[i]!=0.0)||(orti[i]!=0.0)){
             if((hr[i][i-1]!=0.0)||(hi[i][i-1]!=0.0)){
                norm = hr[i][i-1]*ortr[i] + hi[i][i-1]*orti[i];
                ip1 = i+1;
                for(k=ip1; k<=igh; k++){
                   ortr[k] = hr[k][i-1];
                   orti[k] = hi[k][i-1];
                }
                for(j=i; j<=igh; j++){
                   sr = 0.0;
                   si = 0.0;
                   for(k=i; k<=igh; k++){
                      sr += (ortr[k]*zr[k][j])+(orti[k]*zi[k][j]);
                      si += (ortr[k]*zi[k][j])-(orti[k]*zr[k][j]);
                   }
                   sr /= norm;
                   si /= norm;
                   for(k=i; k<=igh; k++){
                      zr[k][j] += (sr*ortr[k])-(si*orti[k]);
                      zi[k][j] += (sr*orti[k])+(si*ortr[k]);
                   }
                }
             }
          }
       }

L150:  l = low+1;
       for(i=l; i<=igh; i++){
          ll = min0(i+1,igh);
          if(hi[i][i-1]!=0.0){
             norm = eis_pythag(hr[i][i-1],hi[i][i-1]);
             yr         = hr[i][i-1]/norm;
             yi         = hi[i][i-1]/norm;
             hr[i][i-1] = norm;
             hi[i][i-1] = 0.0;
             for(j=i; j<=n; j++){
                si       = yr*hi[i][j] - yi*hr[i][j];
                hr[i][j] = yr*hr[i][j] + yi*hi[i][j];
                hi[i][j] = si;
             }
             for(j=1; j<=ll; j++){
                si       = yr*hi[j][i] + yi*hr[j][i];
                hr[j][i] = yr*hr[j][i] - yi*hi[j][i];
                hi[j][i] = si;
             }
             for(j=low; j<=igh; j++){
                si       = yr*zi[j][i] + yi*zr[j][i];
                zr[j][i] = yr*zr[j][i] - yi*zi[j][i];
                zi[j][i] = si;
             }
          }
       }

L180:  for(i=1; i<=n; i++){
          if((i<low)||(i>igh)){
             wr[i] = hr[i][i];
             wi[i] = hi[i][i];
          }
       }
       en  = igh;
       tr  = 0.0;
       ti  = 0.0;
       itn = 30*n;

L220:  if(en<low) goto L680;
       its  = 0;
       enm1 = en-1;
L240:  for(ll=low; ll<=en; ll++){
          l = en + low - ll;
          if(l==low) goto L300;
          tst1 = fabs(hr[l-1][l-1]) + fabs(hi[l-1][l-1])
               + fabs(hr[l  ][l  ]) + fabs(hi[l  ][l  ]);
          tst2 = tst1 + fabs(hr[l][l-1]);
          if(tst2==tst1) goto L300;
       }

L300:  if(l==en) goto L660;
       if(itn == 0){
          *ierr = en;
          return;
       }
       if((its==10)||(its==20)) goto L320;
       sr = hr[en][en];
       si = hi[en][en];
       xr = hr[enm1][en] * hr[en][enm1];
       xi = hi[enm1][en] * hr[en][enm1];
       if((xr==0.0)&&(xi==0.0)) goto L340;
       yr = (hr[enm1][enm1]-sr)/2;
       yi = (hi[enm1][enm1]-si)/2;
       eis_csroot(yr*yr-yi*yi+xr,2*yr*yi+xi,&zzr,&zzi);
       if(yr*zzr+yi*zzi < 0.0){
          zzr = -zzr;
          zzi = -zzi;
       }
       eis_cdiv(xr,xi,yr+zzr,yi+zzi,&xr,&xi);
       sr -= xr;
       si -= xi;
       goto L340;
L320:  sr = fabs(hr[en][enm1]) + fabs(hr[enm1][en-2]);
       si = 0.0;
L340:  for(i=low; i<=en; i++){
          hr[i][i] -= sr;
          hi[i][i] -= si;
       }
       tr += sr;
       ti += si;
       its++;
       itn--;

       lp1 = l+1;
       for(i=lp1; i<=en; i++){
          sr           = hr[i][i-1];
          hr[i][i-1]   = 0.0;
          norm         = eis_pythag(eis_pythag(hr[i-1][i-1],hi[i-1][i-1]),sr);
          xr           = hr[i-1][i-1]/norm;
          wr[i-1]      = xr;
          xi           = hi[i-1][i-1]/norm;
          wi[i-1]      = xi;
          hr[i-1][i-1] = norm;
          hi[i-1][i-1] = 0.0;
          hi[i][i-1]   = sr/norm;
          for(j=i; j<=n; j++){
             yr = hr[i-1][j];
             yi = hi[i-1][j];
             zzr = hr[i][j];
             zzi = hi[i][j];
             hr[i-1][j] = xr*yr  + xi*yi  + hi[i][i-1]*zzr;
             hi[i-1][j] = xr*yi  - xi*yr  + hi[i][i-1]*zzi;
             hr[i][j]   = xr*zzr - xi*zzi - hi[i][i-1]*yr;
             hi[i][j]   = xr*zzi + xi*zzr - hi[i][i-1]*yi;
          }
       }

       si = hi[en][en];
       if(si!=0.0){
          norm = eis_pythag(hr[en][en],si);
          sr = hr[en][en]/norm;
          si /= norm;
          hr[en][en] = norm;
          hi[en][en] = 0.0;
          if(en!=n){
             ip1 = en+1;
             for(j=ip1; j<=n; j++){
                yr = hr[en][j];
                yi = hi[en][j];
                hr[en][j] = sr*yr + si*yi;
                hi[en][j] = sr*yi - si*yr;
             }
          }
       }
       
       for(j=lp1; j<=en; j++){
          xr = wr[j-1];
          xi = wi[j-1];
          for(i=1; i<=j; i++){
             yr = hr[i][j-1];
             yi = 0.0;
             zzr = hr[i][j];
             zzi = hi[i][j];
             if (i!=j){
                yi         = hi[i][j-1];
                hi[i][j-1] = xr*yi + xi*yr + hi[j][j-1]*zzi;
             } 
             hr[i][j-1] = xr*yr  - xi*yi  + hi[j][j-1]*zzr;
             hr[i][j]   = xr*zzr + xi*zzi - hi[j][j-1]*yr;
             hi[i][j]   = xr*zzi - xi*zzr - hi[j][j-1]*yi;
          }
          for(i=low; i<=igh; i++){
             yr         = zr[i][j-1];
             yi         = zi[i][j-1];
             zzr        = zr[i][j];
             zzi        = zi[i][j];
             zr[i][j-1] = xr*yr  - xi*yi  + hi[j][j-1]*zzr;
             zi[i][j-1] = xr*yi  + xi*yr  + hi[j][j-1]*zzi;
             zr[i][j]   = xr*zzr + xi*zzi - hi[j][j-1]*yr;
             zi[i][j]   = xr*zzi - xi*zzr - hi[j][j-1]*yi;
          }
       }

       if(si==0.0) goto L240;

       for(i=1; i<=en; i++){
          yr        = hr[i][en];
          yi        = hi[i][en];
          hr[i][en] = sr*yr - si*yi;
          hi[i][en] = sr*yi + si*yr;
       }

       for(i=low; i<=igh; i++){
          yr        = zr[i][en];
          yi        = zi[i][en];
          zr[i][en] = sr*yr - si*yi;
          zi[i][en] = sr*yi + si*yr;
       }

       goto L240;

L660:  hr[en][en] = hr[en][en] + tr;
       wr[en]     = hr[en][en];
       hi[en][en] = hi[en][en] + ti;
       wi[en]     = hi[en][en];
       en = enm1;
       goto L220;

L680:  norm = 0.0;

       for(i=1; i<=n; i++){
          for(j=i; j<=n; j++){
             tr = fabs(hr[i][j]) + fabs(hi[i][j]);
             if (tr>norm) norm = tr;
          }
       }

       if((n==1)||(norm==0.0)) return;

       for(nn=2; nn<=n; nn++){
          en         = n + 2 - nn;
          xr         = wr[en];
          xi         = wi[en];
          hr[en][en] = 1.0;
          hi[en][en] = 0.0;
          enm1 = en - 1;
          for(ii=1; ii<=enm1; ii++){
             i   = en-ii;
             zzr = 0.0;
             zzi = 0.0;
             ip1 = i + 1;
             for(j=ip1; j<=en; j++){
                zzr += hr[i][j] * hr[j][en] - hi[i][j] * hi[j][en];
                zzi += hr[i][j] * hi[j][en] + hi[i][j] * hr[j][en];
             }
             yr = xr - wr[i];
             yi = xi - wi[i];
             if((yr==0.0)&&(yi==0.0)){
                tst1 = norm;
                yr   = tst1;
                do{
                   yr   = 0.01 * yr;
                   tst2 = norm + yr;
                }while(tst2>tst1);
             }
             eis_cdiv(zzr,zzi,yr,yi,&(hr[i][en]),&(hi[i][en]));
             tr = fabs(hr[i][en]) + fabs(hi[i][en]);
             if(tr!=0.0){
                tst1 = tr;
                tst2 = tst1 + 1.0/tst1;
                if(tst2<=tst1){
                   for(j=i; j<=en; j++){
                      hr[j][en] /= tr;
                      hi[j][en] /= tr;
                   }
                }
             }
          }
       }

       enm1 = n-1;

       for(i=1; i<=enm1; i++){
          if((i<low)||(i>igh)){
             ip1 = i + 1;
             for(j=ip1; j<=n; j++){
                zr[i][j] = hr[i][j];
                zi[i][j] = hi[i][j];
             }
          }
       }

       for(jj=low; jj<=enm1; jj++){
          j = n + low - jj;
          m = min0(j,igh);
          for(i=low; i<=igh; i++){
             zzr = 0.0;
             zzi = 0.0;
             for(k=low; k<=m; k++){
                zzr += zr[i][k]*hr[k][j] - zi[i][k]*hi[k][j];
                zzi += zr[i][k]*hi[k][j] + zi[i][k]*hr[k][j];
             }
             zr[i][j] = zzr;
             zi[i][j] = zzi;
          }
       }
}

void normalize_vecs(zr,zi,nr,nc)
double **zr,**zi;
Long nr,nc;
{ Long   i,j;
  double sum,r;

  for(j=1; j<=nc; j++){
     sum = 0.0;
     for(i=1; i<=nr; i++){
        r = eis_pythag(zr[i][j],zi[i][j]);
        sum += r*r;
     }
     if((sum!=1.0)&&(sum!=0.0)){
        sum = sqrt(sum);
        for(i=1; i<=nr; i++){
           zr[i][j] /= sum;
           zi[i][j] /= sum;
        }
     }
  }
}

/***********************************************/

void htridi(nm,n,ar,ai,d,e,e2,tau)
Long     nm,n;
double **ar,**ai,*d,*e,*e2,**tau;
{ Long   i,j,k,l,ii,jp1;
  double f,g,h,fi,gi,hh,si,scale;

      tau[1][n] = 1.0;
      tau[2][n] = 0.0;

      for(i=1; i<=n; i++){
         d[i] = ar[i][i];
      }

      for(ii=1; ii<=n; ii++){
         i     = n + 1 - ii;
         l     = i - 1;
         h     = 0.0;
         scale = 0.0;
         if (l>=1){
            for(k=1; k<=l; k++){
               scale = scale + fabs(ar[i][k]) + fabs(ai[i][k]);
            }
            if (scale != 0.0) goto L140;
            tau[1][l] = 1.0;
            tau[2][l] = 0.0;
         }
         e[i]  = 0.0;
         e2[i] = 0.0;
         goto L290;

L140:    for(k=1; k<=l; k++){
            ar[i][k] = ar[i][k] / scale;
            ai[i][k] = ai[i][k] / scale;
            h = h + (ar[i][k]*ar[i][k]) + (ai[i][k]*ai[i][k]);
         }

         e2[i] = scale * scale * h;
         g     = sqrt(h);
         e[i]  = scale * g;
         f     = eis_pythag(ar[i][l],ai[i][l]);

         if (f != 0.0){
            tau[1][l] = ((ai[i][l]*tau[2][i]) - (ar[i][l]*tau[1][i]))/f;
            si        = ((ar[i][l]*tau[2][i]) + (ai[i][l]*tau[1][i]))/f;
            h         = h   + (f*g);
            g         = 1.0 + (g/f);
            ar[i][l]  = g * ar[i][l];
            ai[i][l]  = g * ai[i][l];
            if (l == 1) goto L270;
         }
         else{
            tau[1][l] = (-tau[1][i]);
            si        =   tau[2][i];
            ar[i][l]  = g;
         }

         f = 0.0;
         for(j=1; j<=l; j++){
            g  = 0.0;
            gi = 0.0;

            for(k=1; k<=j; k++){
               g  = g  + (ar[j][k]*ar[i][k]) + (ai[j][k]*ai[i][k]);
               gi = gi - (ar[j][k]*ai[i][k]) + (ai[j][k]*ar[i][k]);
            }

            jp1 = j + 1;
            if(l >= jp1){
               for(k=jp1; k<=l; k++){
                  g  = g  + (ar[k][j]*ar[i][k]) - (ai[k][j]*ai[i][k]);
                  gi = gi - (ar[k][j]*ai[i][k]) - (ai[k][j]*ar[i][k]);
               }
            }
            e[j]      = g  / h;
            tau[2][j] = gi / h;
            f         = f + (e[j]*ar[i][j]) - (tau[2][j]*ai[i][j]);
         }

         hh = f / (h+h);

         for(j=1; j<=l; j++){
            f         = ar[i][j];
            g         = e[j] - (hh*f);
            e[j]      = g;
            fi        = (-ai[i][j]);
            gi        = tau[2][j] - (hh*fi);
            tau[2][j] = (-gi);

            for(k=1; k<=j; k++){
               ar[j][k] = ar[j][k] - (f *e[k]     ) - (g  * ar[i][k])
                                   + (fi*tau[2][k]) + (gi * ai[i][k]);
               ai[j][k] = ai[j][k] - (f *tau[2][k]) - (g  * ai[i][k])
                                   - (fi*e[k]     ) - (gi * ar[i][k]);
            }
         }

L270:    for(k=1; k<=l; k++){
            ar[i][k] = scale * ar[i][k];
            ai[i][k] = scale * ai[i][k];
         }

         tau[2][l] = (-si);
L290:    hh        = d[i];
         d[i]      = ar[i][i];
         ar[i][i]  = hh;
         ai[i][i]  = scale * sqrt(h);
      }
}

void tql2(nm,n,d,e,z,ierr)
Long    nm,n,*ierr;
double *d,*e,**z;
{ Long   i,j,k,l,m,ii,l1,l2,mml;
  double c,c2,c3,dl1,el1,f,g,h,p,r,s,s2,tst1,tst2;
  double t;

      *ierr = 0;
      if (n == 1) return;

      for(i=2; i<=n; i++){
         e[i-1] = e[i];
      }

      f    = 0.0;
      tst1 = 0.0;
      e[n] = 0.0;

      for(l=1; l<=n; l++){
         j = 0;
         h = fabs(d[l]) + fabs(e[l]);
         if (tst1 < h) tst1 = h;

         for(m=l; m<=n; m++){
            tst2 = tst1 + fabs(e[m]);
            if (tst2 == tst1) goto L120;
         }

L120:    if(m ==  l) goto L220;
L130:    if(j == 30){
            *ierr = l;
            return;
         }
         j     = j + 1;
         l1    = l + 1;
         l2    = l1 + 1;
         g     = d[l];
         p     = (d[l1] - g) / (2.0 * e[l]);
         r     = eis_pythag(p,1.0);
         d[l]  = e[l] / (p + dsign(r,p));
         d[l1] = e[l] * (p + dsign(r,p));
         dl1   = d[l1];
         h     = g - d[l];

         if(l2<=n){
            for(i=l2; i<=n; i++){
               d[i] = d[i] - h;
            }
         }

         f     = f + h;
         p     = d[m];
         c     = 1.0;
         c2    = c;
         el1   = e[l1];
         s     = 0.0;
         mml   = m - l;

         for(ii=1; ii<=mml; ii++){
            c3     = c2;
            c2     = c;
            s2     = s;
            i      = m - ii;
            g      = c * e[i];
            h      = c * p;
            r      = eis_pythag(p,e[i]);
            e[i+1] = s * r;
            s      = e[i] / r;
            c      = p / r;
            p      = (c*d[i]) - (s*g);
            d[i+1] = h + (s*((c*g) + (s*d[i])));
            for(k=1; k<=n; k++){
               h         = z[k][i+1];
               z[k][i+1] = (s*z[k][i]) + (c*h);
               z[k][i]   = (c*z[k][i]) - (s*h);
            }
         }

         p    = (-s) * s2 * c3 * el1 * e[l] / dl1;
         e[l] = s * p;
         d[l] = c * p;
         tst2 = tst1 + fabs(e[l]);
         if(tst2 > tst1) goto L130;
L220:    d[l] = d[l] + f;
      }

      for(ii=2; ii<=n; ii++){
         i = ii - 1;
         k = i;
         p = d[i];

         for(j=ii; j<=n; j++){
            if(d[j] > p){
               k = j;
               p = d[j];
            }
         }

         if(k != i){
            d[k] = d[i];
            d[i] = p;

            for(j=1; j<=n; j++){
               p       = z[j][i];
               z[j][i] = z[j][k];
               z[j][k] = p;
            }
         }
      }
}

void htribk(nm,n,ar,ai,tau,m,zr,zi)
Long nm,m,n;
double **ar,**ai,**tau,**zr,**zi;
{ Long   i,j,k,l;
  double h,s,si;

  if(m == 0) return;

  for(k=1; k<=n; k++){
     for(j=1; j<=m; j++){
        zi[k][j] = (-zr[k][j]) * tau[2][k];
        zr[k][j] =   zr[k][j]  * tau[1][k];
     }
  }

  if(n==1) return;

  for(i=2; i<=n; i++){
     l = i - 1;
     h = ai[i][i];
     if (h != 0.0){
        for(j=1; j<=m; j++){
           s  = 0.0;
           si = 0.0;

           for(k=1; k<=l; k++){
              s  = s  + (ar[i][k]*zr[k][j]) - (ai[i][k]*zi[k][j]);
              si = si + (ar[i][k]*zi[k][j]) + (ai[i][k]*zr[k][j]);
           }

           s  = (s /h)/h;
           si = (si/h)/h;

           for(k=1; k<=l; k++){
              zr[k][j] = zr[k][j] - (s *ar[i][k]) - (si*ai[i][k]);
              zi[k][j] = zi[k][j] - (si*ar[i][k]) + (s *ai[i][k]);
           }
        }
     }
  }
}






