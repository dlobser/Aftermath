/***************************************
 Copyright 2015, by Greg Lobser as an
 unpublished work. All rights reserved.
 ***************************************/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
// #include <malloc.h>
#include "amtypes.h"
#include "global.h"

// extern BtabP lookupt();
// extern CharP lookup();
// extern BtabP tabobject();
// extern CharP cpy();

extern CharP install(CharP,BtabP*);
extern CharP cpy(CharP s);

       BtabP btabroot;

BtabP tabobject(CharP namein)
{ BtabP p;
  p=(BtabP)(malloc(sizeof(*p)));
  if (p!=NULL){
     p->name    = cpy(namein);
     p->red     = 1;
     p->left    = NULL;
     p->right   = NULL;
  }
  return(p);
}

CharP cpy(CharP s)
{ CharP p;
  if ((p=malloc(strlen(s)+1))!=NULL) strcpy(p,s);
  return(p);
}

CharP lookup(CharP namein, BtabP tab)
{ Long cmp;
  if (!(cmp=strcmp(namein,tab->name))) return(tab->name);
  else if (cmp<0&&(tab->left !=NULL)) return(lookup(namein,tab->left ));
  else if (cmp>0&&(tab->right!=NULL)) return(lookup(namein,tab->right));
  return(nul);
}

void rotate(gg,g,f,s)
BtabP *gg,*g,*f,*s;
{ BtabP dumleft,dumright;
  Long  n1,n2,n3;
  n1 = strcmp(((*f)->name),((*s)->name));
  n2 = strcmp(((*f)->name),((*g)->name));
  if ((n1*n2)>0){
     if (*g==btabroot) btabroot = *s;
     if (*gg!=NULL){
        if ((*gg)->left == *g) (*gg)->left  = *s;
        else                   (*gg)->right = *s;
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
     *f  = *gg;
     *g  = NULL;
     *gg = NULL;
  }
  else {
     if (*g==btabroot) btabroot = *f;
     if (*gg!=NULL){
        if ((*gg)->left == *g) (*gg)->left  = *f;
        else                 (*gg)->right = *f;
     }
     (*f)->red=1;
     n3 = strcmp(((*s)->name),((*g)->name));
     if (n3>0){
        dumleft     = (*f)->left;
        (*f)->left  = *g; 
        (*f)->right = *s;
        (*g)->right = dumleft;
     }
     else{
        dumright = (*f)->right;
        (*f)->left  = *s; 
        (*f)->right = *g;
        (*g)->left  = dumright;
     }
     (*s)->red=0; (*g)->red=0;
     *g  = *gg;
     *gg = NULL;
  }
}

#define rleft(x)  (((x->left) !=NULL)  ? ((x->left)->red)   : (0) )
#define rright(x) (((x->right)!=NULL)  ? ((x->right)->red)  : (0) )

BtabP lookupt(namein,gg,g,f,s)
CharP namein;
BtabP gg,g,f,s;
{ Long cmp;

  if ((g!=NULL)&&(f!=NULL)){
     if (rleft(f)&&rright(f)){
        f->left->red  = 0;
        f->right->red = 0;
        f->red        = 1;
        return(NULL);
     }
     if ((s->red)&&(f->red)){
        rotate(&gg,&g,&f,&s);
        return(NULL);
     }
  }
  
  if (!(cmp=strcmp(namein,s->name))) return(s);

  if (cmp<0&&(s->left !=NULL)) {
           s = lookupt(namein,g,f,s,s->left);
  }
  else if (cmp>0&&(s->right!=NULL)) {
           s = lookupt(namein,g,f,s,s->right);
  }
  
  return(s);
}

CharP install(CharP namein,BtabP *tab)
{ Long n;
  BtabP t;
  
  btabroot = *tab;
  do {
     t=lookupt(namein,NULL,NULL,NULL,btabroot);
     btabroot->red=0;
  } while(t==NULL);
  n = strcmp(namein,t->name);
  *tab = btabroot;
  if (!n) return(t->name);
  else{ 
     if (n<0) (t->left)  = tabobject(namein);
     else     (t->right) = tabobject(namein); 
  }
  do {
     t=lookupt(namein,NULL,NULL,NULL,btabroot);
     btabroot->red=0;
  } while(t==NULL);
  *tab = btabroot;
  return(t->name);
}
/*------
  if (t!=NULL){
     treee[n] = c;
     prtab(t->left,'L',n+1);
       for (i=0; i<=n; i++) putchar(treee[i]);
       for (i=n; i<20; i++) putchar(' ');
       printf(" %10s",t->name);
       if (t->red) printf(" *\n"); else printf("\n");
     prtab(t->right,'R',n+1);
  }
------*/

char treee[80];
void prtab(t,c,n)
BtabP t;
Long n;
char c;
{ Long i;
  char st[KSTR],st2[KSTR];
  if (t!=NULL){
     treee[n] = c;
     prtab(t->left,'L',n+1);
       for (i=1; i<=n; i++) st[i-1] = treee[i];
       for (i=n+1; i<=20; i++) st[i-1] = ' '; st[20] = '\0';
       sprintf(st2," %10s",t->name);
       strcat(st,st2);
       if (t->red) strcat(st," *");
       if (printm(st)) dostop();
     prtab(t->right,'R',n+1);
  }
}

/*h#f*/ void prtree()
/*h# This command is waiting for further documentation.*/
{ prtab(btabroot,'\0',0); }

