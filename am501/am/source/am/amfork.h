/***************************************
 Copyright 2015, by Greg Lobser as an
 unpublished work. All rights reserved.
 ***************************************/

#ifndef AMFORKH
#define AMFORKH

extern int maxJobs;
extern int nJobs;
extern Long parentid,mprocesses,nprocesses;

extern void ForkInit();
extern void doFork();
extern void addJob();
extern void executeJobs();
extern void clearJobs();
extern void killJob();
extern void varmprocesses();
extern void varnprocesses();

#endif
