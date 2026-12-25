/***************************************
 Copyright 2015, by Greg Lobser as an
 unpublished work. All rights reserved.
 ***************************************/

#ifndef MFILE
#define MFILE

/* #define NMRECS  64 */

#define NMRECS      64
#define NMSTR       43
#define NMAGIC      10
#define MAX_MFILE 100000

struct mrec{
   char Mname[NMSTR];
   char type;
   Int nr;
   Int nc;
   Int mptr;
   Int msize;
   Int ksize;
};

struct mheader{
   Int  next;
   struct mrec mrecs[NMRECS];
};

extern struct mheader mh;
extern Int  header_first_pos,header_current_pos;
extern Int  mh_next;
extern int  ifmswab;

extern short int Nmrecs;
extern short int Nmstr;

extern void mfileInit   ();
extern void m_mheader   ();
extern void m_mwritedm ();
extern void m_mwritedom ();
extern void m_mwritefm ();
extern void m_mwritefom ();
extern void m_mwritefx  ();
extern void m_mwritedx  ();
extern void m_mwritefv  ();
extern void m_mwritedv  ();
extern void m_mlist     ();
extern void m_mread     ();
extern void m_omread    ();
extern void m_vread     ();
extern void m_xread     ();

extern Int  get_imatrix(FILE *fp,Int msize,char *Mname);
extern void write_newHeader(char *Mname,Int nr,Int nc,char Type,Int msize,FILE *fp);
extern void mDread(double *dp,int size,Int n,FILE *fp);
extern void mFread(double *dp,Int size,Int n,FILE *fp);
extern void mwriteHeader(FILE *fp);

extern void (*mPuts)();
extern void (*mPutc)();
extern void (*mPuti)();
extern void (*mPutl)();
extern void (*mPutf)();
extern void (*mPutd)();
extern void (*mGets)();
extern void (*mGetc)();
extern void (*mGeti)();
extern void (*mGetl)();
extern void (*mGetf)();
extern void (*mGetd)();

extern void fwdPuts(char*c,int n   ,FILE *fp);
extern void fwdPutc(char      *c   ,FILE *fp);
extern void fwdPuti(short int *i   ,FILE *fp);
extern void fwdPutl(Int       *i   ,FILE *fp);
extern void fwdPutf(float     *r   ,FILE *fp);
extern void fwdPutd(double    *r   ,FILE *fp);
extern void revPuts(char*c,int n   ,FILE *fp);
extern void revPutc(char      *c   ,FILE *fp);
extern void revPuti(short int *k   ,FILE *fp);
extern void revPutl(Int  *k        ,FILE *fp);
extern void revPutf(float *r       ,FILE *fp);
extern void revPutd(double *r      ,FILE *fp);
extern void fwdGets(char *c,int n  ,FILE *fp);
extern void fwdGetc(char       *c  ,FILE *fp);
extern void fwdGeti(short int  *i  ,FILE *fp);
extern void fwdGetl(Int        *i  ,FILE *fp);
extern void fwdGetf(float      *r  ,FILE *fp);
extern void fwdGetd(double     *r  ,FILE *fp);
extern void revGets(char *c,int n  ,FILE *fp);
extern void revGetc(char       *c  ,FILE *fp);
extern void revGeti(short int *k   ,FILE *fp);
extern void revGetl(Int  *k        ,FILE *fp);
extern void revGetf(float *r       ,FILE *fp);
extern void revGetd(double *r      ,FILE *fp);

#endif
