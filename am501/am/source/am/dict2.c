/***************************************
 Copyright 2015, by Greg Lobser as an
 unpublished work. All rights reserved.
 ***************************************/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
// #include <malloc.h>
#include "ClassP.h"
#include "global.h"
#include "ClassRoot.h"
#include "ClassName.h"

// extern DictP sysdict();
// extern DictP dclookup(CharP, DictP);
// extern DictP dcinstall(CharP, MessageP, ppointer*, DictP);
// extern DictP dcobject(CharP, MessageP, ppointer*);
// extern DictP dcobj1(CharP, MessageP, ppointer*);
// extern CharP cpy();
       DictP dcroot;

DictP dcobject(CharP name, MessageP family, ppointer *data)
{ DictP p;
  if ((p=(DictP)(malloc(sizeof(*p))))!=NULL) {
     p->name    = name;
     p->red     = 1;
     p->visible = visibility;
     p->left    = NULL;
     p->right   = NULL;
     p->family  = family;
     p->data    = data;
//printf("dcobject-1 p = %ld\n",p);
     return(p);
  }
  else{
//printf("dcobject-2 p = %ld\n",p);
     return(NULL);
  }
}

DictP dcobj1(CharP name, MessageP family, ppointer *data)
{ DictP p;
  if ((p=dcobject(name,family,data))!=NULL){
     p->right = dcobject(name,family,data);
     p->left  = NULL;
//printf("dcobj1-1 p = %ld\n",p);
     return(p);
  }
  else{
//printf("dcobj1-2 p = %ld\n",p);
     return(NULL);
  }
}

DictP dclookup(CharP namein, DictP tab)
{ Long cmp;
 
  if(tab<(DictP)100) return(NULL);
  if (!(cmp=(namein-(tab->name))))return(tab);
  else if ((cmp<0)&&(tab->left )) return(dclookup(namein,tab->left ));
  else if ((cmp>0)&&(tab->right)) return(dclookup(namein,tab->right));
  return(NULL);
}

void dcrotate(DictP *gg, DictP *g, DictP *f, DictP *s)
{ DictP dumleft,dumright;
  Long  n1,n2;
  n1 = ((*f)->name)-((*s)->name);
  n2 = ((*f)->name)-((*g)->name);

  if ( ((n1<0)&&(n2<0))||((n1>0)&&(n2>0))){
     if (*g==dcroot) dcroot = *s;
     if (*gg!=NULL){
        if (((*gg)->left)==(*g)) (*gg)->left  = *s;
        else                     (*gg)->right = *s;
     }
     (*s)->red=1;
     if (n2>0){
        dumleft     = (*s)->left;
        dumright    = (*s)->right;
        (*s)->left  = *g; 
        (*s)->right = *f;
        (*g)->right = dumleft;
        (*f)->left  = dumright;
     }
     else {
        dumleft     = (*s)->left;
        dumright    = (*s)->right;
        (*s)->left  = *f; 
        (*s)->right = *g;
        (*g)->left  = dumright;
        (*f)->right = dumleft;
     }
     (*g)->red=0; (*f)->red=0;
  }
  else if ( ((n1<0)&&(n2>0))||((n1>0)&&(n2<0))){
     if (*g==dcroot) dcroot = *f;
     if (*gg!=NULL){
        if (((*gg)->left)==(*g)) (*gg)->left  = *f;
        else                     (*gg)->right = *f;
     }
     (*f)->red=1;
     if (n2>0){
        dumleft     = (*f)->left;
        (*f)->left  = *g; 
        (*g)->right = dumleft;
     }
     else{
        dumright = (*f)->right;
        (*f)->right = *g;
        (*g)->left  = dumright;
     }
     (*s)->red=0; (*g)->red=0;
  }
}

#define rleft(x)   (((x->left)  !=NULL) ? ((x->left)->red)  : (0) )
#define rright(x)  (((x->right) !=NULL) ? ((x->right)->red)  : (0) )

DictP dclookt(CharP namein, DictP gg, DictP g, DictP f, DictP s)
{ Long cmp;
  if ((g!=NULL)&&(f!=NULL)){
     if (rleft(f)&&rright(f)){
        f->left->red  = 0;
        f->right->red = 0;
        f->red        = 1;
        return(NULL);
     }
     if ((s->red)&&(f->red)){
        dcrotate(&gg,&g,&f,&s);
        return(NULL);
     }
  }
  
  if (!(cmp=(namein-(s->name)))) return(s);

  if ((cmp<0)&&(s->left !=NULL)) {
           s = dclookt(namein,g,f,s,s->left);
  }
  else if ((cmp>0)&&(s->right!=NULL)) {
           s = dclookt(namein,g,f,s,s->right);
  }
  return(s);
}

DictP dcinstall(CharP namein, MessageP family, void *data, DictP tab)
{ Long n;
  int  force;
  CharP name;
  DictP t;
  char st[KSTR];

  if (*namein==':') {
     force=1; 
     namein++;
  }
  else force=0;

  dcroot = tab->right;
  name   = install(namein,&names);
  do { t = dclookt(name,NULL,NULL,NULL,dcroot); 
  } while (t==NULL);
  tab->left = tab->right = dcroot;
  n = (name-(t->name));
  if (!n) {
     if (force){
        t->family = family;
        t->data   = data;
        return(t);
     }
     else{
        sprintf(st,"\"%s\" has already been defined!\n",namein);
        printa(st);
        return(NULL);
     }
  }
  else{
     if (n<0) {
        (t->left)  = dcobject(name,family,data);
     }
     else {
        (t->right) = dcobject(name,family,data);
     }
  }
  return(t);
}

DictP find(CharP namein, DictP *thisobj)
{ DictP s,table,t;
  CharP name;
  Long test1,test2,test3;
  int count;

  count = 0;

  if (namein==NULL) return(NULL);

  table = current;
  if (current!=dictexec) {
     if ((s=dclookup(namein,table->right))!=NULL){
        return(s);
     }
     count++;
  }

  name=namein;
  s = NULL;
  if (s==NULL){
     test1 = 0;
     test3 = 0;
     if ((*thisobj)!=NULL) {
        t = table = *thisobj; 
        while (table!=NULL) {
           if ((s=dclookup(name,table->right))!=NULL) table = NULL;
           else t = table = (struct dict *)(table->name);
           count++;
        }
     }
  }

  if (s==NULL){
     t = table = *thisobj  = ctx(0,&test1); 
     while (table!=NULL) {
        if ((s=dclookup(name,table->right))!=NULL) table = NULL;
        else table = t = (struct dict *)(table->name);
        count++;
     }
     test3 = (t>dictname);
  }

  test2 = (s!=NULL);
  if (test1&&test2&&test3) pop();
  return(s);
}

DictP simpleFind(CharP namein, DictP *thisobj)
{ DictP s,table,t;
  CharP name;
  Long test1,test2,test3;
  int count;

  count = 0;

  if (namein==NULL) return(NULL);

  table = current;
  if (current!=dictexec) {
     if ((s=dclookup(namein,table->right))!=NULL){
        return(s);
     }
     count++;
  }

  name=namein;
  s = NULL;
  if (s==NULL){
     test1 = 0;
     test3 = 0;
     if ((*thisobj)!=NULL) {
        t = table = *thisobj; 
        while (table!=NULL) {
           if ((s=dclookup(name,table->right))!=NULL) table = NULL;
           else t = table = (struct dict *)(table->name);
           count++;
        }
     }
  }

  if (s==NULL){
     t = table = *thisobj  = ctx(0,&test1); 
     while (table!=NULL) {
        if ((s=dclookup(name,table->right))!=NULL) table = NULL;
        else table = t = (struct dict *)(table->name);
        count++;
     }
     test3 = (t>dictname);
  }

  test2 = (s!=NULL);
  return(s);
}

char dctree[80];
void dcprtab(DictP t, Long c, char n)
{ Long i;
  char st[KSTR];
  if (t!=NULL){
     dctree[n] = c;
     dcprtab(t->left,'L',n+1);
       for (i=0; i<=n; i++) putchar(dctree[i]);
       for (i=n; i<20; i++) putchar(' ');
       sprintf(st," %10s",t->name);
       if (t->red) strcat(st," *");
       printm(st);
     dcprtab(t->right,'R',n+1);
  }
}

/*h#f*/ void dcprtree()
/*h# This command is waiting for documentation.*/
{ DictP t;
  Long test1,z=0;
  t = ctx(z,&test1);
  pop();
  dcprtab(t->right,'\0',0);
}
