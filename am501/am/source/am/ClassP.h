/***************************************
 Copyright 2015, by Greg Lobser as an
 unpublished work. All rights reserved.
 ***************************************/

#ifndef Class
#define Class
#include "global.h"

/********************************************/

extern char      tag[KSTR],tagparse[KSTR],*tagfield[50];
extern int       sizereal,reading;
extern double    bandbref,bandfref,epsilon,dpi;
extern Long      nfix,sp,storing,rstoring,amoeba_nmax;
extern ppointer  stk;
extern char      tag[KSTR];
extern char     *(*newline)();
extern char     *knewline();
extern char     *fnewline();
extern MessageP *JobsC[20];
extern ppointer  JobsD[20];
extern int       nJobs;

extern DictP sysdict();
extern DictP dclookup(CharP, DictP);
//extern DictP dcinstall(CharP, MessageP, ppointer*, DictP);
extern DictP dcinstall(CharP, MessageP, void*, DictP);
extern DictP dcobject(CharP, MessageP, ppointer*);
extern DictP dcobj1(CharP, MessageP, ppointer*);
extern CharP cpy();
extern DictP dcroot;

//extern struct dict *dclookup();
//extern struct dict *dcinstall();
//extern struct dict *dcobj1();

extern struct dict *find();

extern struct message **spc(); 
extern ppointer        spd();

/********************************************/

extern struct message *doboolean;
extern struct message *doclass;
extern struct message *doobj;
extern struct message *doreal;
extern struct message *doexec;
extern struct message *doint;
extern struct message *docomplex;
extern struct message *dostr;
extern struct message *doname;
extern struct message *doexname;
extern struct message *domark;
extern struct message *docmmatrix;
extern struct message *doxary;
extern struct message *dooary;
extern struct message *dosignal;
extern struct message *docsignal;
extern struct message *dovector;
extern struct message *domatrix;
extern struct message *dobfile;

extern void  get();
extern void  pop();
extern void  dostop();
extern char *prn();
extern char *id();
extern struct dict *ctx();
extern Long (*exc)(char*, struct dict*);
extern struct dict *ctx();

#endif
