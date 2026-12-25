/***************************************
 Copyright 2015, by Greg Lobser as an
 unpublished work. All rights reserved.
 ***************************************/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
// #include <malloc.h>
#include <math.h>
#include "errormsg.h"
#include "ClassRoot.h"
#include "ClassListP.h"
#include "ClassOMatrix.h"

DictP    dictoary;
MessageP dooary;

void ClassListInit()
{ dooary    = (MessageP)malloc(sizeof(*dooary));

  dooary->get    = getoary;
  dooary->put    = putoary;
  dooary->prn    = prnoary;
  dooary->id     = idoary;
  dooary->exc    = excoary;
  dooary->ctx    = ctxoary;
  dooary->cmp    = cmpoary;

  dictoary = dcobj1(NULL,NULL,NULL);

  dcinstall("*"           ,doexec,mtrxlistmul  ,dictoary);
  dcinstall("+"           ,doexec,addlist      ,dictoary);
  dcinstall("-"           ,doexec,listsubtract ,dictoary); /*==HELP*/
  dcinstall("case"        ,doexec,docase       ,dictoary);
  dcinstall("clear"       ,doexec,clearlist    ,dictoary);
  dcinstall("cnvfunction" ,doexec,cnvxary      ,dictoary);
  dcinstall("copyml"      ,doexec,copyml       ,dictoary); /*==HELP*/
  dcinstall("copymlc"     ,doexec,copymlc      ,dictoary); /*==HELP*/
  dcinstall("find"        ,doexec,dofind       ,dictoary);
  dcinstall("findindex"   ,doexec,dofindindex  ,dictoary);
  dcinstall("fpop"        ,doexec,fpoplist     ,dictoary); /*==HELP*/
  dcinstall("fpush"       ,doexec,fpushlist    ,dictoary); /*==HELP*/
  dcinstall("get"         ,doexec,doget        ,dictoary); /*==HELP*/
  dcinstall("index"       ,doexec,doindex      ,dictoary); /*==HELP*/
  dcinstall("intersect"   ,doexec,listintersect,dictoary); /*==HELP*/
  dcinstall("length"      ,doexec,oasize       ,dictoary); /*==HELP*/
  dcinstall("pltlist"     ,doexec,listwrite    ,dictoary); /*==HELP*/
  dcinstall("pop"         ,doexec,poplist      ,dictoary); /*==HELP*/
  dcinstall("push"        ,doexec,pushlist     ,dictoary); /*==HELP*/
  dcinstall("remove"      ,doexec,removelist   ,dictoary); /*==HELP*/
  dcinstall("replace"     ,doexec,replacelist  ,dictoary); /*==HELP*/
  dcinstall("reverse"     ,doexec,listreverse  ,dictoary); /*==HELP*/
  dcinstall("sort"        ,doexec,listsort     ,dictoary); /*==HELP*/
  dcinstall("switch"      ,doexec,doswitch     ,dictoary); /*==HELP*/
  dcinstall("union"       ,doexec,listunion    ,dictoary); /*==HELP*/
  dcinstall("write"       ,doexec,listwrite    ,dictoary); /*==HELP*/
}

/********** Class Methods **********/

void getoary(d)
ppointer *d;
{ *d = (ppointer)(spd(sp));}

void putoary()
{ }

CharP prnoary()
{ static char card[2*KSTR];
  ListP     L;
  Long      sps;
  MessageP  c;
  ppointer *d;

  get(&L);

  strcpy(card,"[ ");
  while((strlen(card)<(KSTR-3))&&(L!=NULL)){
     if (L->c!=NULL){
        if(L->c == dooary)      strcat(card,"[_] ");
        else if(L->c == doxary) strcat(card,"{_} ");
        else{
           sps  = sp;
           sp   = 19000;       /* 1000 from the end of the stack*/
           push(L->c,L->d);
           strcat(card,prn());
           strcat(card," ");
           sp     = sps;
        }
        L = L->n;
     }
     else L = NULL;
  }
  if(strlen(card)>(KSTR-8)){ card[(KSTR-8)] = '\0'; strcat(card," ... "); }
  strcat(card,"]");
  return(card);
}

CharP idoary()
{ return("list"); }

void excoary(c,d)
MessageP  c;
ppointer *d;
{ MessageP  cc;
  ppointer *dd;
  ListP     L,Lnew;

  if (storing){
     L = (struct list *)d;
     MakeObject(&cc,&dd,0);
     if (L->c!=NULL){
        while(L->n!=NULL) { L=L->n; };
        Lnew = (struct list *)(malloc(sizeof(*L)));
        L = L->n  = Lnew;
     }
     L->c = cc;
     L->d = dd;
     L->n = NULL;
     pop();
     if(rstoring) push(c,d);
  }
  else push(c,d);
  storing  = 0;
  rstoring = 0;
}

DictP ctxoary()
{ return(dictoary); }

Long  cmpoary()
{ 
  LongP i1,i2;
  Long t1,t2;
  t1 = ( spd(sp) ==  spd(spi(1,sp)));
  i1 = (Long *)(spc(sp));
  i2 = (Long *)(spc(spi(1,sp)));
  t2 = (*i1 == *i2);
  pop(); pop();
  if (t1&&t2) return(0); else return(1);
}

/********** Local Functions **********/
/********** Installed Functions **********/

/*h#f*/ void addlist()
/*h# Append the contents of L2 to L1. The list L1 is modified in the
  h# process, while L2 is left unchanged.
  h#
  h# Example: [ 1 2 3 ] [ 4 5 6 ] + (returns [ 1 2 3 4 5 6 ] )*/

{ ListP L1,L2,L;

  if (AssertStack(2,dooary,dooary)) StackError("list","+");

  get(&L2); pop(); /*h#i(list:L2)*/
  get(&L1); pop(); /*h#i(list:L1)*/

  if (L1->c==NULL){
     L1->c = L2->c;
     L1->d = L2->d;
     L1->n = L2->n;
  }
  else{
     L = L1;
     while((L->n)!=NULL) L = L->n;
     L->n = L2;
  } 
  Result(dooary,L1); /*h#=(list:L1)L1 now has the contents of both lists.*/
}

void freelist(L)
ListP L;
{ ListP LN;

  if(L!=NULL){
     if((L->c)!=NULL){
        LN   = L->n;
        if((L->c)!=dooary){
                if((L->c)==dostr)    free(L->d);
           else if((L->c)==doreal)   free(L->d);
           else if((L->c)==doint)    free(L->d);
           else if((L->c)==doboolean)free(L->d);
           L->c = NULL;
           L->d = NULL;
           L->n = NULL;
        }
        freelist(LN);
        free(LN);
     }
  }
}

/*h#f*/ void clearlist()
/*h# The contents of a list are removed, leaving an empty list. Also, the
  h# memory that was allocated to each of the items in the list is freed
  h# up, with the exception of any composite objects. In other words, if
  h# objects in the list are other lists, strings, reals, integers,
  h# numbers, or boolean values, then memory is recovered. If objects are
  h# signals, vectors, or matrices, then memory is not recovered, since
  h# this operation does not destroy these compositie objects.*/

{ ListP L;

  get(&L); pop();  /*h#i(list:L)List to be cleared*/

  freelist(L);
  L->n = NULL;
  L->d = NULL;
  L->c = NULL;

  Result(dooary,L);
}

/*h#f*/ void cnvxary()
/*h# Convert an object list to an executable list (i.e. function).*/
{ ListP L;
  get(&L); pop();    /*h#i(list:L)*/
  Resultp(doxary,L); /*h#o(xlist:XL)*/
}
 
/*h#f*/ void docase()
/*h# Case statement. Each element of the list 'L' is itself a list with two
  h# elements, the first to make a comparison, and the second to provide a
  h# result if the comparison is true. If the comparison element is an
  h# executable list (a function), then it needs to accept the top element
  h# from the stack, and produce a true or false. If it is anything other
  h# than an executable, then the top element on the stack is tested for
  h# equality.  When the first element tests true, the associated result
  h# element is executed, and no further tests are made in the case list.
  h# 
  h# Note: The case statement is typically used within a function. It is
  h# generally a good idea to first create the case statement list outside
  h# the function. This way, the list is created only once. Otherwise, if
  h# the list is defined within the function, it will be created anew each
  h# time the function is executed. The following example demonstrates
  h# this.
  h#
  h# Example:  [
  h#           [ { 0 lt } { "Negative" view } ]
  h#           [   0      { "Zero"     view } ]
  h#           [ { 0 gt }   "Positive"        ]
  h#           ] :CaseList
  h# 
  h#           { CaseList case } :test
  h# 
  h#           -1 test   - displays "Negative"
  h#            0 test   - displays "Zero"
  h#            1 test   - produces "Positive" on the stack*/

{ MessageP cc;
  ListP    L,LS;
  Long t,done,cmpare;

  get(&L); pop(); /*h#i(list:L)Case statement list*/
                  /*h#i(any:a)Data object to be tested*/

  done=0;
  if(L->d != NULL)
  do{
     LS = (struct list *)L->d;
     if (LS->c!=NULL){
        cc = LS->c;
        if (cc!=doboolean) Dup();
        (cc->exc)(cc,LS->d,NULL);
        if (AssertStack(1,doboolean)) {
           cmpare = cmp();
           cmpare = (cmpare==0);
           Resultpi(doboolean,&cmpare);
        }
        get(&t); pop();
        if (t){
           drop();
           if ((LS->n)!=NULL){
              cc = LS->n->c;
              (cc->exc)(cc,LS->n->d,NULL);
           }
           done=1;
        }
     }
     L = L->n;
  } while((L!=NULL)&&(!done));
  /*h#o(any:??)The result of what gets executed in the case list*/
}

int ListFind(ListP L)
{ MessageP cc;
  int done,cmpare,nf;

  done = 0;
  nf   = 0;
  do{
     if (L->c!=NULL){
        Dup();
        cc = L->c;
        (cc->exc)(cc,L->d,NULL);
        cmpare = cmp();
        cmpare = (cmpare==0);
        if (cmpare) done=1;
     }
     L = L->n;
     nf++;
  } while((L!=NULL)&&(!done));
  if(done) return(nf); else return(done);
}

/*h#f*/ void dofind()
/*h# Test the existence of a data object in a list. Testing is
     applied at the top level of the list only.*/
{ ListP    L;
  Long  cmpare,b;

  get(&L); pop();           /*h#i(list:L)*/
  cmpare = ListFind(L);     /*h#i(any:cmpare)*/
  b      = cmpare != 0;
  drop();
  Resultpi(doboolean,&b);   /*h#o(boolean:b)*/
}

/*h#f*/ void dofindindex()
/*h#Test the existence of a data object in a list. If successful
    then also return the corresponding index into the list to the
    first occurrence.*/
{ ListP    L;
  Long  cmpare;

  get(&L); pop();            /*h#i(list:L)*/
  cmpare = ListFind(L) - 1;  /*h#i(any:a)*/
  drop();
  Resultpi(doint,&cmpare);   /*h#o(int:cmpare)*/
}

/*h#f*/ void doget()
/*h# This command is waiting for further documentation.*/
{ ListP  L;
  MessageP cc;
  Long i,n;

  if (AssertStack(2,doint,dooary)) StackError("list","get");

  get(&L); pop(); /*h#iA3b2(list:L)*/
  get(&n); pop(); /*h#iA2b1(int:n)*/
                  /*h#iA1(any:a)*/
                  /*h#ob1(any:a)*/

  for (i=0; i<n; i++) {
     L = L->n;
     if (L==NULL){
        printa("Requested index value is out of range.\n");
        dostop(); return;
     }
  }

  if(L->c != NULL) if(L->d != NULL) push(L->c,L->d);

}

void doindexn()
{ ListP  L;
  MessageP cc;
  Long i,n,len;

  get(&L); pop();
  get(&n); pop();

  if(n<0){
     Resultp(dooary,L);
     oasize();
     get(&len); pop();
     n += len;
  }

  for (i=0; i<n; i++) {
     L = L->n;
     if (L==NULL){
        printa("Requested index value is out of range.\n");
        dostop(); return;
     }
  }

  if (L->c==doxary){
     if (storing){
        cc   = (MessageP)(*spc(sp));
        if (cc!=doxary){
           printm("Attempting to write an incompatible");
           printm("value into an executable!");
           dostop(); return;
        }
        L->c = cc;
        L->d =(ppointer *)(spd(sp));
        pop();
        storing=0;
     }
     else (L->c->exc)(L->c,L->d,NULL);
  }
  else{
     if(L->d != NULL) (L->c->exc)(L->c,L->d);
  }
}

void doindexs()
{ MessageP cc,cc1;
  ListP    L,LS;
  Long     t,done,cmpare;
  char     S[KSTR];
  int      Storing;
  

  get(&L); pop();

  Storing = storing;
  storing = 0;

  t    = 0;
  done = 0;
  if(L->d != NULL)
  do{
     LS = (struct list *)L->d;
     if (LS->c!=NULL){
        cc = LS->c;
        Dup();
        (cc->exc)(cc,LS->d,NULL);
        if((LS->c == doname)&&(!strcmp((char*)(LS->d),"default"))){
           drop(); drop();
           t=1;
           Resultpi(doboolean,&t);
        }
        else if(LS->c != doxary){
           cmpare = cmp();
           cmpare = (cmpare==0);
           Resultpi(doboolean,&cmpare);
        }
        get(&t); pop();

        if (t){
           drop();
           if ((LS->n)!=NULL){
              storing=Storing;
              cc = LS->n->c;
              (cc->exc)(cc,LS->n->d,NULL);
           }
           done=1;
        }
     }
     L = L->n;
  } while((L!=NULL)&&(!done));
  if(!done) drop();
  if(!t) push(dostr,"nul");
  Result(doboolean,&t); /*h#o(boolean:b)*/
  
}

/*h#f*/ void doindex()
/*h# Read or write to an indexed element of a list. The index*/
/*h# can be in the form of an integer or a string.*/
/*h# --------------------*/
/*h# Examples:         3 L index      -- same as --  L[3]*/
/*h#           "hello" 3 L --> index  -- same as --  "hello" --> L[3]*/
/*h#             "three" L index      -- same as --  L["three"]*/
/*h#     "hello" "three" L --> index  -- same as --  "hello" --> L["three"]*/
/*h# --------------------*/
/*h# For a numerical index the list is a simple list of values: [ 1 2.0 "three" ... ]*/
/*h# For a string index the list contains lists with two entries, e.g.*/
/*h#      [*/
/*h#      [ "one"  1 ]*/
/*h#      [ "two"  2 ]*/
/*h#      [ "three 3 ]*/
/*h#      ]*/

{ 

                       /*h#ia2b2A3B3(list:L)*/
                       /*h#ia1A2(string:S)keyword into the list*/
                       /*h#ib1B2(int:n)integer index into the list*/
                       /*h#iA1B1(any:a)replacement value needs to be of the same type*/
                       /*h#oa1b1(any:a)return value from the list*/

       if(!AssertStack(2,doint,dooary)) doindexn();
  else if(!AssertStack(2,dostr,dooary)) doindexs();

  else StackError("list","index");
}


/*h#f*/ void doswitch()
/*h# This command is waiting for further documentation.*/
{ MessageP cc;
  ListP    L,LS;
  Long t,done,cmpare;

  get(&L); pop(); /*h#i(list:L)*/
                  /*h#i(any:a)*/

  t    = 0;
  done = 0;
  if(L->d != NULL)
  do{
     LS = (struct list *)L->d;
     if (LS->c!=NULL){
        cc = LS->c;
        Dup();
        (cc->exc)(cc,LS->d,NULL);
        if((LS->c == doname)&&(!strcmp((char*)(LS->d),"default"))){
           drop(); drop();
           t=1;
           Resultpi(doboolean,&t);
        }
        else if(LS->c != doxary){
           cmpare = cmp();
           cmpare = (cmpare==0);
           Resultpi(doboolean,&cmpare);
        }
        get(&t); pop();
        if (t){
           drop();
           if ((LS->n)!=NULL){
              cc = LS->n->c;
              (cc->exc)(cc,LS->n->d,NULL);
           }
           done=1;
        }
     }
     L = L->n;
  } while((L!=NULL)&&(!done));
  if(!done) drop();
  Resultpi(doboolean,&t); /*h#o(boolean:b)*/
}

/*h#f*/ void fpoplist()
/*h# Remove the first item in a list and place it on the stack.*/
{ ListP L;

  get(&L); pop(); /*h#i(list:L)*/

  if (L->c == NULL) return;
  if (L->c==doxary) (L->c->exc)(L->c,L->d,NULL);
  else if (L->c!=NULL) (L->c->exc)(L->c,L->d);
  if (L->n != NULL){
          if((L->c)==dostr)    free(L->d);
     else if((L->c)==doreal)   free(L->d);
     else if((L->c)==doint)    free(L->d);
     else if((L->c)==doboolean)free(L->d);

     L->c = L->n->c;
     L->d = L->n->d;
     L->n = L->n->n;
  }
  else{
          if((L->c)==dostr)    free(L->d);
     else if((L->c)==doreal)   free(L->d);
     else if((L->c)==doint)    free(L->d);
     else if((L->c)==doboolean)free(L->d);

     L->c = NULL;
     L->d = NULL;
  }
  /*h#o(any:a)The first element in L*/
}

/*h#f*/ void fpushlist()
/*h# Push a new entry to the beginning of a list.*/
{ MessageP  cc;
  ppointer *dd;
  ListP     L1,L2,Lnew;

  get(&L2); pop(); /*h#i(list:L2)*/
  L1 = L2;

  MakeObject(&cc,&dd,0);
  Lnew = NULL;
  if(L2->c!=NULL){
     Lnew = (struct list *)(malloc(sizeof(*L2)));

     Lnew->c = L2->c;
     Lnew->d = L2->d;
     Lnew->n = L2->n;
  }

  L2->c   = cc;
  L2->d   = dd;
  L2->n   = Lnew;

  pop();           /*h#i(any:a)*/

  Result(dooary,L2); /*h#=(list:L2)*/

}

/*h#f*/ void listwrite()
/*h# Write an ascii form of a list to a plot file.*/
{ ListP L;
  char  c;

  get(&L);    pop(); /*h#i(list:L)*/

  fprintf(pltf,"["); ccount=1;
  while((c=WriteNext(&L))>0);
  fprintf(pltf,"\n");

}

/*h#f*/ void listintersect()
/*h# This command is waiting for documentation.*/
{ ListP Lout,L,L1,L2,L3;
  int   found;

  Lout = (ListP)(malloc(sizeof(*L)));
  Lout->c = NULL;
  Lout->d = NULL;
  Lout->n = NULL;

  get(&L); pop();  /*h#i(list:L)*/


  if(L!=NULL){ L1=(ListP)L->d; L2=L3=L->n; } else return;

  while(L1!=NULL){
     found=1;
     if (L1->c==doxary)   (L1->c->exc)(L1->c,L1->d,NULL);
     else{ if (L1->c!=NULL)(L1->c->exc)(L1->c,L1->d); else found=0; }
     while(L2!=NULL){
        if(stksize()>0){
           if((L2->c)==dooary) if(!ListFind((ListP)L2->d)) found=0;
        }else found=0;
        L2 = L2->n;
     }
     if(found){
        if(!ListFind(Lout)){
           storing=1;
           (dooary->exc)(dooary,Lout);
        }
        else drop();
     }
     else drop();
     L1 = L1->n;
     L2 = L3;
  }
  Result(dooary,Lout); /*h#o(list:Lout)*/
}

/*h#f*/ void listsubtract()
/*h# Return a list with the contents of L1 that are not in L2.*/
{ ListP Lout,L,L1,L2,L3;
  int   found;

  Lout = (ListP)(malloc(sizeof(*L)));
  Lout->c = NULL;
  Lout->d = NULL;
  Lout->n = NULL;

  get(&L); pop();  /*h#i(list:L2)*/

  if(L!=NULL){L1=(ListP)L->d; L2=L3=L->n; } else return;

  while(L1!=NULL){ /*h#i(list:L1)*/
     if (L1->c==doxary)   (L1->c->exc)(L1->c,L1->d,NULL);
     else                 (L1->c->exc)(L1->c,L1->d);
     found=1;
     while(L2!=NULL){
        if((L2->c)==dooary) if(!ListFind((ListP)L2->d)) found=0;
        L2 = L2->n;
     }
     if(!found){
        if(!ListFind(Lout)){
           storing=1;
           (dooary->exc)(dooary,Lout);
        }
        else drop();
     }
     else drop();
     L1 = L1->n;
     L2 = L3;
  }
  Result(dooary,Lout); /*h#o(list:Lout)*/
}

/*h#f*/ void listunion()
/*h# This command is waiting for further documentation.*/
{ ListP Lout,L,L1;

  Lout = (ListP)(malloc(sizeof(*L)));
  Lout->c = NULL;
  Lout->d = NULL;
  Lout->n = NULL;

  get(&L); pop(); /*h#i(list:L)*/

  while(L!=NULL){
     if((L->c)==dooary){
        L1 = (ListP)L->d;
        while(L1!=NULL){
           if((L1->c)!=NULL){
              if (L1->c==doxary)   (L1->c->exc)(L1->c,L1->d,NULL);
              else                 (L1->c->exc)(L1->c,L1->d);
              if(!ListFind(Lout)) {
                 storing=1;
                 (dooary->exc)(dooary,Lout);
              }
              else drop();
           }
           L1 = L1->n;
        }
     }  
     L = L->n;
  }
  Result(dooary,Lout); /*h#=(dooary,Lout)*/
}

int comparelist(Lin1,Lin2)
ListP *Lin1,*Lin2;
{ ListP L1,L2;
  int i;

  L1 = *Lin1;
  L2 = *Lin2;
 
  while(L1->c == dooary) L1 = (ListP)L1->d;
  while(L2->c == dooary) L2 = (ListP)L2->d;

  push(L1->c,L1->d);
  push(L2->c,L2->d);

  i = cmp();

  return(i);
}

/*h#f*/ void listsort()
/*h# This command is waiting for further documentation.*/
{ ListP L,Lin;
  Long  count,i,i2;
  ListP *A;
  ppointer d1,d2;

  get(&Lin); pop(); /*h#i(list:L)*/

  L = Lin;

  count=0;
  if(L->c!=NULL) while(L!=NULL) { L=L->n; count++; }

  if(count>1){
     A = (ListP*)malloc(count*sizeof(ListP));

     L = Lin;
     for(i=0; i<count; i++){
        A[i] = L;
        L = L->n;
     }

     qsort(A,count,sizeof(ListP),comparelist);

     i2 = 0;
     for(i=1; i<count; i++){
        if(A[i] == Lin) i2=i;
        A[i-1]->n = A[i];
     }
     A[count-1]->n = NULL;

     d1 = (ppointer)A[0]->d;
     d2 = (ppointer)A[i2]->d;

     L     = A[0];
     A[0]  = A[i2];
     A[i2] = L;

     if(i2>0){
        if(i2==(count-1)) A[i2]->n = NULL;
        else              A[i2]->n = A[i2+1];
        A[0]->n    = A[1];
        A[0]->d    = (ppointer*)d1;
        A[i2-1]->n = A[i2];
        A[i2]->d   = (ppointer*)d2;
     }

     Lin = A[0];
     free(A);
  }
  Result(dooary,Lin); /*h#o(list:L)*/
}

/*h#f*/ void listreverse()
/*h# This command is waiting for further documentation.*/
{ ListP L,Lin;
  Long  n,n1,n2,i;
  ppointer d1,d2;

  get(&Lin);

  // pop(); /*h#i(list:L)*/

  L = (struct list *)(malloc(sizeof(*L)));
  L->c = NULL;
  L->d = NULL;
  L->n = NULL;

//  Resultp(dooary,Lin);
  oasize();
  get(&n); pop();

  for(i=0; i<n; i++){
     Resultp(dooary,Lin);
     poplist();
     Resultp(dooary,L);
     pushlist();     
  }
  for(i=0; i<n; i++){
     Resultp(dooary,L);
     fpoplist();
     Resultp(dooary,Lin);
     pushlist();     
  }
  free(L);
  Result(dooary,Lin); /*h#=(list:Lin)*/
}

/*h#f*/ void copyml()
/*h# This command is waiting for further documentation.*/
{ OMatrixP m1;
  ListP   L1,Li,Lj;
  SignalP s;
  DoubleP sp;
  Long    i,j,k,nr,nc,ncold;
  double *m1p;

  if (AssertStack(3,doint,doomatrix,dooary)) StackError("list","copyml");

  get(&L1); pop(); /*h#i(list:L1)*/
  get(&m1); pop(); /*h#i(matrix:m1)*/
  get(&k ); pop(); /*h#i(int:k)*/

  Li    = L1;
  nr    = 0;
  ncold = 0;
  if(Li->c != NULL) while(Li != NULL){
     Lj = (ListP)Li->d;
     nc = 0;
     while(Lj!=NULL) { 
       if (Lj->c!=dosignal){
          printa("This list must consist entirely of signals in copylm!\n");
          dostop(); return;
       }
       Lj=Lj->n; 
       nc++; 
     }
     if((ncold>0)&&(nc!=ncold)){
        printa("The number of columns is not consistent in copylm!\n");
        dostop();
        return;
     }
     ncold = nc;
     Li = Li->n;
     nr++;
  }

  if((nr != m1->nr)||(nc != m1->nc)){
     printa("Matrix inconsistent with list matrix in copyml!\n");
     dostop();
     return;
  }

  m1p = m1->data;
  Li = L1;
  for(i=0; i<nr; i++){
     Lj = (ListP)Li->d;
     for(j=0; j<nc; j++){
        s  = (SignalP)Lj->d;
        sp = s->data;
        sp[k] = *mptr(m1p,i,j,nr);
        Lj = Lj->n;
     }
     Li = Li->n;
  }
  Result(dooary,L1); /*h#=(list:L1)*/
}

/*h#f*/ void copymlc()
/*h# This command is waiting for further documentation.*/
{ OMatrixP m1;
  ListP   L1,Li,Lj;
  SignalP s;
  DoubleP sp;
  Long    i,j,k,nr,nc,ncold,mr,mc,np;
  double *m1p,re,im;
  int     dr,dc;

  if (AssertStack(3,doint,doomatrix,dooary)) StackError("list","copyml");

  get(&L1); pop(); /*h#i(list:L1)*/
  get(&m1); pop(); /*h#i(matrix:m1)*/
  get(&k ); pop(); /*h#i(int:k)*/

  Li    = L1;
  nr    = 0;
  ncold = 0;
  dr    = 0;
  dc    = 0;
  if(Li->c != NULL) while(Li != NULL){
     Lj = (ListP)Li->d;
     nc = 0;
     while(Lj!=NULL) { 
       if (Lj->c!=dosignal){
          printa("This list must consist entirely of signals in copylmc!\n");
          dostop(); return;
       }
       s = (SignalP)Lj->d;
       if(s->type != 1){
          printa("Signals must be complex in copymlc!\n");
          dostop(); return;
       }
       Lj=Lj->n; 
       nc++; 
     }
     if((ncold>0)&&(nc!=ncold)){
        printa("The number of columns is not consistent in copymlc!\n");
        dostop();
        return;
     }
     ncold = nc;
     Li = Li->n;
     nr++;
  }

  if(nr>1) dr = 1;
  if(nc>1) dc = 1;
  mr = nr;
  mc = nc;
  if(dr) mr = (m1->nr)/2; else mr = m1->nr;
  if(dc) mc = (m1->nc)/2; else mc = m1->nc;

  if((nr!=mr)||(nc!=mc)){
     printa("Matrix inconsistent with list matrix in copyml!\n");
     dostop();
     return;
  }

  m1p = m1->data;
  Li = L1;
  for(i=0; i<mr; i++){
     Lj = (ListP)Li->d;
     for(j=0; j<mc; j++){
        s  = (SignalP)Lj->d;
        sp = s->data;

                    re =   *mptr(m1p,i   ,j   ,m1->nr);
             if(dr) im = -(*mptr(m1p,i+mr,j   ,m1->nr));
        else if(dc) im =   *mptr(m1p,i   ,j+mc,m1->nr);

        if(k==0){
           sp[0] = re;
        }else if(k==(np/2)){
           sp[1] = re;
        }else{
           sp[2*k  ] = re;
           sp[2*k+1] = im;
        }
        Lj = Lj->n;
     }
     Li = Li->n;
  }
  Result(dooary,L1); /*h#=(dooary,L1)*/
}

/*h#f*/ void mtrxlistmul()
/*h# Apply a linear transformation (defined by T) to a list of signals. The
  h# list L1 must contain signals of equal length. At each time point, an
  h# input vector (v1) is formed by extracting one value from each of the
  h# signals in L1. The vector is transformed via the matrix product v2 =
  h# T*v1. The values in the vector v2 are then placed in the signals
  h# contained in the list L2. The signals in L2 can be the same as in L1,
  h# or if they are different, their only requirement is that they be large
  h# enough to contain the data. They don't need to be initialized
  h# first. The dimensions of T must match the numbers of signals in L1 and
  h# L2. For, example if L1 contains 6 signals and L2 contains 3 signals,
  h# then T must be a 3x6 matrix.*/

{ OMatrixP m1;
  ListP   L1,L2,L1bak,L2bak;
  SignalP s;
  VectorP v;
  DoubleP *a,*b,ax,bx,bb;
  Long i,j,k,nr,nc,np;
  Long size1,size2;
  double *m1p,sum;
  double t1,dt;

  if (AssertStack(3,doomatrix,dooary,dooary)) StackError("list","*");

  get(&L2); pop();  /*h#i(list:L2)Contains output signals */
  get(&L1); pop();  /*h#i(list:L1)Contains input signals  */
  get(&m1); pop();  /*h#i(matrix:T)Transformation matrix  */

  push(doomatrix,m1);
  push(dooary,L1);
  Resultp(dooary,L2);

  L1bak=L1;
  L2bak=L2;
  size1=0;
  size2=0;

  if(L1->c == dosignal){
     if(L1->c!=NULL) while(L1!=NULL) { 
        if (L1->c!=dosignal){
           printa("This list must consist entirely of signals!\n");
           dostop(); return;
        }
        L1=L1->n; 
        size1++; 
     }
     if(L2->c!=NULL) while(L2!=NULL) { 
        if (L2->c!=dosignal){
           printa("This list must consist entirely of signals!\n");
           dostop(); return;
        }
        L2=L2->n; 
        size2++; 
     }

     L1 = L1bak;
     L2 = L2bak;

     nr = m1->nr;
     nc = m1->nc;
     m1p = m1->data;

     if (nr>size2){
        printa("Not enough output signals in the list.\n");
        dostop(); return;
     }
     if (nc>size1){
        printa("Not enough input signals in the list.\n");
        dostop(); return;
     }

     a = (double **) malloc((unsigned)((nc+1)*sizeof(double)));
     s = (struct signal *)(L1->d);
     t1 = s->t1;
     dt = s->dt;
     np = s->np;
     for (i=0; i<nc; i++){
        s = (struct signal *)(L1->d);
        a[i]=s->data;
        L1=L1->n; 
     }

     b  = (double **) malloc((unsigned)((nr+1)*sizeof(double)));
     bb = (double *)  malloc((unsigned)((nr+1)*sizeof(double)));
     for (i=0; i<nr; i++){
        s = (struct signal *)(L2->d);
        s->np = np;
        s->t1 = t1;
        s->dt = dt;
        s->type = 0;
        b[i]=s->data;
        L2=L2->n; 
     }
     pop();
     pop();
     pop();

     L1 = L1bak;
     L2 = L2bak;

     s = (struct signal *)(L1->d);
     for (j=0; j<(s->np); j++){
        for (i=0; i<nr; i++){
           sum=0.0;
           for (k=0; k<(m1->nc); k++){
              sum += (*mptr(m1p,i,k,nr))*(*a[k]);
           }
           *(bb+i) = sum;
        }
        for (k=0; k<(m1->nc); k++) a[k]++;
        for (i=0; i<nr; i++) *b[i]++ = *(bb+i);
     }
     Result(dooary,L2);
     free(bb);
     free(b);
     free(a);
  }
  else if(L1->c == dovector){
     if(L1->c!=NULL) while(L1!=NULL) { 
        if (L1->c!=dovector){
           printa("This list must consist entirely of vectors!\n");
           dostop(); return;
        }
        L1=L1->n; 
        size1++; 
     }
     if(L2->c!=NULL) while(L2!=NULL) { 
        if (L2->c!=dovector){
           printa("This list must consist entirely of vectors!\n");
           dostop(); return;
        }
        L2=L2->n; 
        size2++; 
     }

     L1 = L1bak;
     L2 = L2bak;

     nr  = m1->nr;
     nc  = m1->nc;
     m1p = m1->data;

     if (nr>size2){
        printa("Not enough output vectors in the list.\n");
        dostop(); return;
     }
     if (nc>size1){
        printa("Not enough input vectors in the list.\n");
        dostop(); return;
     }

     a = (double **) malloc((unsigned)((nc+1)*sizeof(double)));
     v = (struct vector *)(L1->d);

     np = v->np;
     ax = v->x;
     for (i=0; i<nc; i++){
        v = (struct vector *)(L1->d);
        a[i]=v->y;
        L1=L1->n; 
     }

     b  = (double **) malloc((unsigned)((nr+1)*sizeof(double)));
     bb = (double *)  malloc((unsigned)((nr+1)*sizeof(double)));
     for (i=0; i<nr; i++){
        v     = (struct vector *)(L2->d);
        v->np = np;
        b[i]  = v->y;
        bx    = v->x;
        for(j=0; j<np; j++) bx[j] = ax[j];
        L2=L2->n; 
     }
     pop();
     pop();
     pop();

     L1 = L1bak;
     L2 = L2bak;

     v = (struct vector *)(L1->d);
     for (j=0; j<(v->np); j++){
        for (i=0; i<nr; i++){
           sum=0.0;
           for (k=0; k<(m1->nc); k++){
              sum += (*mptr(m1p,i,k,nr))*(*a[k]);
           }
           *(bb+i) = sum;
        }
        for (k=0; k<(m1->nc); k++) a[k]++;
        for (i=0; i<nr; i++) *b[i]++ = *(bb+i);
     }
     Result(dooary,L2);  /* h#=(list:L2)The signals in L2 have been overwritten.*/
     free(bb);
     free(b);
     free(a);
  }

}

/*h#f*/ void oasize()
/*h# This command is waiting for documentation.*/
{ ListP    L;
  Long     count;

  get(&L); pop(); /*h#i(list:L)*/

  count=0;

  if(L->d != NULL){
     if(L->c!=NULL) while(L!=NULL) { L=L->n; count++; }
  }
  Resultpi(doint,&count); /*h#o(int:count)*/

}

/*h#f*/ void poplist()
/*h# This command is waiting for further documentation.*/
{ ListP L,L2;

  get(&L); pop(); /*h#i(list:L)*/
                  /*h#o(any:a)The last element in L*/

  if (L->n == NULL){
     if (L->c==doxary) (L->c->exc)(L->c,L->d,NULL);
     else if (L->c!=NULL) (L->c->exc)(L->c,L->d);

          if((L->c)==dostr)    free(L->d);
     else if((L->c)==doreal)   free(L->d);
     else if((L->c)==doint)    free(L->d);
     else if((L->c)==doboolean)free(L->d);
     L->c = NULL;
     L->d = NULL;
     L->n = NULL;

  }
  else{
     while((L->n)->n !=NULL) L=L->n; 
     L2 = L->n;
     if (L2->c==doxary) (L2->c->exc)(L2->c,L2->d,NULL);
     else (L2->c->exc)(L2->c,L2->d);

          if((L2->c)==dostr)    free(L2->d);
     else if((L2->c)==doreal)   free(L2->d);
     else if((L2->c)==doint)    free(L2->d);
     else if((L2->c)==doboolean)free(L2->d);
     L2->c = NULL;
     L2->d = NULL;
     L2->n = NULL;
     L->n  = NULL;
  }
}

/*h#f*/ void pushlist()
/*h# This command is waiting for further documentation.*/
{ MessageP  cc;
  ppointer *dd;
  ListP     L1,L2,Lnew;

  get(&L2); pop();  /*h#i(list:L)*/
                    /*h#i(any:a)*/
  L1 = L2;

  MakeObject(&cc,&dd,0);
  if (L2->c!=NULL){
     while(L2->n!=NULL) { L2=L2->n; };
     Lnew = (struct list *)(malloc(sizeof(*L2)));
     L2 = L2->n  = Lnew;
  }
  L2->c = cc;
  L2->d = dd;
  L2->n = NULL;

  pop();

  Result(dooary,L1); /*h#o(list:Lout)*/

}

/*h#f*/ void removelist()
/*h# This command is waiting for further documentation.*/
{ ListP L,L2;
  Long  i,n;

  get(&L); pop(); /*h#i(list:L)*/
  get(&n); pop(); /*h#i(int:n)*/
                  /*h#o(any:a)The n-th element of L is removed from L*/

  if(n>0){
     for (i=0; i<(n-1); i++) {
        L = L->n;
        if (L==NULL){
           printa("Requested index value is out of range.\n");
           dostop(); return;
        }
     }
     L2 = L->n;
     if (L2==NULL){
        printa("Requested index value is out of range.\n");
        dostop(); return;
     }
     if      (L2->c==doxary) (L2->c->exc)(L2->c,L2->d,NULL);
     else if (L2->c!=NULL  ) (L2->c->exc)(L2->c,L2->d     );
     L->n = L->n->n;
  }
  else{
     if (L->c == NULL) return;
     if (L->c==doxary) (L->c->exc)(L->c,L->d,NULL);
     else if (L->c!=NULL) (L->c->exc)(L->c,L->d);
     if (L->n != NULL){
        L->c = L->n->c;
        L->d = L->n->d;
        L->n = L->n->n;
     }
     else{
        L->c = NULL;
        L->d = NULL;
     }
  }

}

/*h#f*/ void replacelist()
/*h# This command is waiting for further documentation.*/
{ ListP L1,L2;

  if (AssertStack(2,dooary,dooary)) StackError("list","replace");

  get(&L2); pop(); /*h#i(list:L2)*/
  get(&L1); pop(); /*h#i(list:L1)*/

  L2->c = L1->c;
  L2->d = L1->d;
  L2->n = L1->n;

  Result(dooary,L2); /*h#o(list:L2)*/
}

int ccount;

char WriteNext(LL)
ListP *LL;
{ char c;
  Long   i,b;
  double r;
  char s[KSTR];
  ListP L,L1;
 
  L = *LL;

  if(L == NULL) return(0);


  if(L->c == doreal   ){
     memcpy(&r,L->d,sizeof(r));
     sprintf(s," %le",r); ccount += strlen(s);
     fprintf(pltf,"%s",s);
  }
  else if(L->c == doint    ){
     memcpy(&i,L->d,sizeof(i));
     sprintf(s," %ld",i); ccount += strlen(s);
     fprintf(pltf,"%s",s);
  }
  else if(L->c == dostr    ){
     strcpy(s,(char*)(L->d));
     ccount += strlen(s)+2;
     if(ccount>70){
        fprintf(pltf,"\n"); 
        ccount = strlen(s)+2;
     }
     fprintf(pltf,"(%s)",s);
  }
  else if(L->c == doname   ){
     strcpy(s,(char*)(L->d));
     ccount += strlen(s)+1;
     fprintf(pltf," %s",s);
  }
  else if(L->c == doboolean){
     memcpy(&b,L->d,sizeof(b));
     if(b) c=1; else c=0;
     if(c) sprintf(s," true"); else sprintf(s," false");
     ccount += strlen(s);
     fprintf(pltf,"%s",s);
  }
  else if(L->c == dooary   ){
     ccount++;
     fprintf(pltf,"[");
  }
  else if(L->c == doxary   ){
     fencepush();
     (L->c->exc)(L->c,L->d,NULL);
     strcpy(s,(char*)(prn()));
     if(*s == '"'){
        strcpy(s,(char*)(prn()+1));
        s[strlen(s)-1] = '\0';
     }
     sp = fence();
     fencepop();
     ccount += strlen(s)+2;
     if(ccount>70){
        fprintf(pltf,"\n"); 
        ccount = strlen(s)+2;
     }
     fprintf(pltf,"(%s)",s);
  }
  else if(L->c == NULL){ }
  else                      {
/*
     printf("List: class not found!");
     printf("Pointer = %u\n",L->c);
*/
     c = -1;
     *LL = L->n;
     return(c);
  }

  if(L->c == dooary){ 
     L1 = (struct list *)L->d;
     while((c=WriteNext(&L1))>0); 

     if(c<0) return(c);

  }
  if(L->n == NULL) {
     ccount++;
     fprintf(pltf,"]");
  }

  if(ccount>60){ fprintf(pltf,"\n"); ccount = 0; }

  *LL = L->n;
  if(*LL == NULL) c=0; else c=1;
  return(c);
}
