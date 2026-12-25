/***************************************
 Copyright 2015, by Greg Lobser as an
 unpublished work. All rights reserved.
 ***************************************/

#include <stdio.h>
#include <string.h>
#include "lex.h"
#include "error.h"
#include "global.h"
#include "am.h"
#include "ClassString.h"
#include "ClassRoot.h"
#include "ClassP.h"

char Token[KSTR],Prev[KSTR],*tp;
char quotechar;
int  finished;
int  iflex;

#define pushname				\
   if (exc==exci){				\
      n = lookup(wrd+1,names);			\
      if (n==NULL) confusedword(wrd);		\
      push(doname,n);				\
   } else push(doname,install(wrd+1,&names));

/*--------------------------------------------------------------------
  Some definitions:

     AddToken:  Append the next character to the Token
     ClrToken:  Empty the Token
     SetToken:  Empty the Token and then update 

  These are designed to append the ';' when used, e.g. AddToken;
  --------------------------------------------------------------------*/

#define AddToken *tp++ = *c;  *tp=0
#define ClrToken  tp = Token; *tp=0
#define SetToken  tp = Token; *tp++ = *c; *tp=0

/*--------------------------------------------------------------------
  This code does the basic lexical analysis. The sequence of
  characters in the input stream is transformed into tokens, numbers,
  or whatever, that can then be interpreted. It is implemented with
  jump tables - each character causes a small function to be executed,
  depending on the current state (word, number, comment, etc.).
  --------------------------------------------------------------------*/

char *str_letter      = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz";
char *str_number      = "0123456789";
char *str_single      = "#!@`,{}()[]\\";
char *str_special     = ":;$%&*+-/<=>~^";
char *str_quote       = "\"'" ;
char *str_whitespace  = "	 ";
char *str_extras      = "?_|.";            // Include characters here that can be part of new words
                                           // The str1_ strings should follow the str_ strings.
char *str1_exp        = "eE"  ;            // Also in str_letter
char *str1_sign       = "+-"  ;            // Also in str_special
char *str1_dot        = "."   ;            // Also in str_extras

void  (**state  )(char*);
void  (**state1 )(char*);

/*--------------------------------------------------------------
  A different jump table for each state in the lexical analysis.
  --------------------------------------------------------------*/

void  (*state_new     [256])(char*); // Beginning state at the start of each new line
void  (*state_word    [256])(char*); // Building a word
void  (*state_aword   [256])(char*); // Building a word starting with a single special character
void  (*state_sword   [256])(char*); // Building a word with special characters
void  (*state_quote   [256])(char*); // Building a stement within quotes
void  (*state_sign    [256])(char*); // Building an integer (so far)
void  (*state_int     [256])(char*); // Building an integer (so far)
void  (*state_real    [256])(char*); // Building a real after having encountered a period
void  (*state_realword[256])(char*); // Building a word or a real starting with a period
void  (*state_reale   [256])(char*); // Building a real immediately after an "e"
void  (*state_reales  [256])(char*); // Building a real immediately after an "e" and a sign.
void  (*state_single  [256])(char*); // Executable function for each single character command.

/*-----------------------------------------------------
  Initialization function to construct the jump tables.
  -----------------------------------------------------*/

void initLex()
{ int i;

  finished = 0;
  iflex    = 0;

  ClrToken;

  /*-----------------------------------------------------------------
    state_new = initial state. This should be the state at the start
                of each new line. Quotes end at line's end. Also,
                index brackets () must be on the same line. Lists ([])
                and functions ({}) can extend across multiple lines.
    -----------------------------------------------------------------*/

//                          Function
//                          executed for     Characters that
//                          each character   call the function
//                          ---------------  ---------------------- 

  initStatec(state_new     ,lexnop                          );
   setStatec(state_new     ,new_word        ,str_letter     );
   setStatec(state_new     ,new_word        ,str_extras     );
   setStatec(state_new     ,new_sword       ,str_special    );
   setStatec(state_new     ,new_int         ,str_number     );
   setStatec(state_new     ,new_single      ,str_single     );
   setStatec(state_new     ,new_quote       ,str_quote      );
   setStatec(state_new     ,new_sign        ,str1_sign      );
   setStatec(state_new     ,new_realword    ,str1_dot       );

  /*-----------------------------------------------------------------
    state_single = These are functions that are driven by a single 
                   character.
    -----------------------------------------------------------------*/

  initStatec(state_single  ,lexnop                          );
   setStatec(state_single  ,doopenfunc      ,"{"            );
   setStatec(state_single  ,doclosefunc     ,"}"            );
   setStatec(state_single  ,doopenindex     ,"("            );
   setStatec(state_single  ,docloseindex    ,")"            );
   setStatec(state_single  ,doopenbracket   ,"["            );
   setStatec(state_single  ,doclosebracket  ,"]"            );
   setStatec(state_single  ,dodrop          ,"!"            );
   setStatec(state_single  ,dodup           ,"@"            );
   setStatec(state_single  ,docomment       ,"\\"           );
   setStatec(state_single  ,docomment       ,"#"             );
   setStatec(state_single  ,dotranspose     ,"`"            );

  /*-----------------------------------------------------------------
    state_word = collecting letters into a word. Remain here until
                 either white space or another special character is
                 encountered.
    -----------------------------------------------------------------*/

  initStatec(state_word    ,word_end                        );
   setStatec(state_word    ,addToken        ,str_letter     );
   setStatec(state_word    ,addToken        ,str_number     );
   setStatec(state_word    ,addToken        ,str_extras     );
   setStatec(state_word    ,word_sword      ,str_special    );
   setStatec(state_word    ,word_single     ,str_single     );

  initStatec(state_sword   ,word_end                        );
   setStatec(state_sword   ,addToken        ,str_special    );
   setStatec(state_sword   ,addToken        ,str_letter     );
   setStatec(state_sword   ,addToken        ,str_number     );
   setStatec(state_sword   ,addToken        ,str_extras     );
   setStatec(state_sword   ,word_single     ,str_single     );

  /*-----------------------------------------------------------------
    state_aword = Called by "execWord", words that start with a
                  single special character, e.g. ":mat", are
                  processed with their own special function,
                  depending on the extra character. Otherwise, they
                  are processed normally with the "doword" function.
    -----------------------------------------------------------------*/

  initStatew(state_aword   ,doword                          );
   setStatew(state_aword   ,defineword      ,":"            );
   setStatew(state_aword   ,explainword     ,"?"            );
   setStatew(state_aword   ,makename        ,"$"            );
   setStatew(state_aword   ,execarrowright  ,">"            );
   setStatew(state_aword   ,execarrowleft   ,"<"            );
   setStatew(state_aword   ,execarrowup     ,"^"            );

  /*-----------------------------------------------------------------
    state_quote = Quoted text is being accumulated, until a closing
                  quote character (") is encountered.
    -----------------------------------------------------------------*/

  initStatec(state_quote   ,quote_end                       );
   setStatec(state_quote   ,addToken        ,str_letter     );
   setStatec(state_quote   ,addToken        ,str_number     );
   setStatec(state_quote   ,addToken        ,str_special    );
   setStatec(state_quote   ,addToken        ,str_extras     );
   setStatec(state_quote   ,addToken        ,str_single     );
   setStatec(state_quote   ,addToken        ,str_whitespace );
   setStatec(state_quote   ,quote_end       ,str_quote      );

  /*-----------------------------------------------------------------
    state_sign = A plus or minus (+-) is potentially the start of a
                 number. But it could be the start of a word built
                 from special characters. Or it could be a short word
                 by itself.
    -----------------------------------------------------------------*/

  initStatec(state_sign    ,sign_end                        );
   setStatec(state_sign    ,sign_int        ,str_number     );
   setStatec(state_sign    ,sign_word       ,str_extras     );
   setStatec(state_sign    ,sign_sword      ,str_special    );
   setStatec(state_sign    ,sign_real       ,str1_dot       );
   setStatec(state_sign    ,sign_single     ,str_single     );

  /*-----------------------------------------------------------------
    state_int = Building an integer. If a dot (.) is encountered,
                then we'll be building a real.
    -----------------------------------------------------------------*/

  initStatec(state_int     ,int_end                         );
   setStatec(state_int     ,addToken        ,str_number     );
   setStatec(state_int     ,int_real        ,str1_dot       );
   setStatec(state_int     ,int_single      ,str_single     );

  /*-----------------------------------------------------------------
    state_real = Building a real. The real will include a decimal
                 point (.).
    -----------------------------------------------------------------*/

  initStatec(state_real    ,real_end                        );
   setStatec(state_real    ,addToken        ,str_number     );
   setStatec(state_real    ,real_reale      ,str1_exp       );
   setStatec(state_real    ,real_single     ,str_single     );

  /*-----------------------------------------------------------------
    state_reale = Building a real with an exponent, e.g. 5.e9 is
                  5 * 10^9, or 5 billion.
    -----------------------------------------------------------------*/

  initStatec(state_reale   ,real_end                        );
   setStatec(state_reale   ,reale_reales    ,str1_sign      );
   setStatec(state_reale   ,reale_reales    ,str_number     );
   setStatec(state_reale   ,real_single     ,str_single     );

  /*-----------------------------------------------------------------
    state_reales = Building a real after an exponent and a sign,
                   e.g. 5.e-1 is  equal to 0.5.
    -----------------------------------------------------------------*/

  initStatec(state_reales  ,real_end                        );
   setStatec(state_reales  ,addToken        ,str_number     );
   setStatec(state_reales  ,real_single     ,str_single     );

  /*-----------------------------------------------------------------
    state_realword = After an initial period we can have a word or a real.
                   e.g. .5 or .dot
    -----------------------------------------------------------------*/

  initStatec(state_realword  ,real_end                        );
   setStatec(state_realword  ,rw_real         ,str_number     );
   setStatec(state_realword  ,rw_word         ,str_letter     );

  /*-----------------------------------------------------------------*/

  state = state_new;
  
  ClrToken;
  strcpy(Prev,"");
}

/*-------------------------
  new_ functions
  -------------------------*/

                            // Comments for this function are typical
                            // for following similar functions.

void new_realword (char *c) // Function to change from the "new" state to the "word" state
{ SetToken;                 // The Token is set to be the "c" character.
  state = state_realword; } // Change the jump table to that for the word state.
                            // Not all of these functions change the state.

void new_word (char *c)     // Function to change from the "new" state to the "word" state
{ SetToken;                 // The Token is set to be the "c" character.
  state = state_word; }     // Change the jump table to that for the word state.
                            // Not all of these functions change the state.

void new_sword(char *c)
{ SetToken;
  state = state_sword; }

void new_sign(char *c)
{ SetToken;
  state = state_sign; }

void new_int(char *c)
{ SetToken;
  state = state_int; }

void new_real(char *c)
{ SetToken;
  state = state_realword; }

void new_single(char *c)
{ SetToken;
  execSingle(Token);
  state = state_new; }

void new_quote(char *c)
{ ClrToken;
  quotechar = *c;
  state     = state_quote; }

/*-------------------------
  word_ functions
  -------------------------*/

void word_end(char *c)
{ state = state_new;
  execWord(Token);
  SetToken;
  state_new[*c](c);
 }

void word_sword(char *c)
{ execWord(Token);
  ClrToken;
  AddToken;
}

void word_single(char *c)
{ char S[KSTR];

  if(strchr(str_single,*c)){
     if(*c=='('){
        strcpy(Prev,Token);
        ClrToken;
        execWord("putstore");
        state = state_new;
        return;
     }
     else if(*c==','){
        strcpy(S,"<");
        strcat(S,Token);
        ClrToken;
        execWord(S);
        state = state_new;
        return;
     }
  }

  execWord(Token);
  ClrToken;
  AddToken;
  execSingle(Token);
  state = state_new;

}
 
void rw_real(char *c)
{ char S[KSTR];

  AddToken;
  state = state_real;
}

void rw_word(char *c)
{ char S[KSTR];

  AddToken;
  state = state_word;
}

/*-------------------------
  quote_ functions
  -------------------------*/

void quote_end(char *c)
{ if((*c==quotechar)||(*c==0)){
    execQuote(Token);
    state = state_new;
    ClrToken;
  }
  else{
    AddToken;
  }
}

/*-------------------------
  sign_ functions
  -------------------------*/

void sign_end(char *c)
{ state = state_new;
  execWord(Token);
  SetToken;
  state_new[*c](c);
}

void sign_int(char *c)
{ AddToken;
  state = state_int; }

void sign_real(char *c)
{ AddToken;
  state = state_real; }

void sign_word(char *c)
{ AddToken;
  state = state_word; }

void sign_sword(char *c)
{ AddToken;
  state = state_sword; }

void sign_single(char *c)
{
  execWord(Token); ClrToken;
  AddToken;
  execSingle(Token);
  state = state_new; }

/*-------------------------
  int_ functions
  -------------------------*/

void int_end(char *c)
{ state = state_new;
  execInt(Token);
  SetToken;
  state_new[*c](c);
}

void int_real(char *c)
{ AddToken;
  state = state_real; }

void int_single(char *c)
{
  execInt(Token); ClrToken;
  AddToken;
  execSingle(Token);
  state = state_new; }

/*-------------------------
  real_ functions
  -------------------------*/

void real_end(char *c)
{ execReal(Token);
  state = state_new;
  SetToken;
  state_new[*c](c);
}

void real_reale(char *c)
{ AddToken;
  state = state_reale; }

void real_single(char *c)
{ execReal(Token);
  state = state_new;
  SetToken;
  execSingle(Token);
}

/*-------------------------
  reale_ functions
  -------------------------*/

void reale_end(char *c)
{ execReal(Token);
  state = state_new;
  SetToken;
  state_new[*c](c);
}

void reale_reales(char *c)
{ AddToken;
  state = state_reales; }

/*-------------------------
  exec functions
  -------------------------*/

void addToken(char *c){ AddToken; } // Just a function that runs the "AddToken" define.

void lexnop(char *c) { }

void defineword(char *wrd)
{ dodefine(wrd+1); }

void explainword(char *wrd)
{ char *n;
  pushname;
  if(n!=NULL) exc(lookup((CharP)"explain",names),NULL);
}

void makename(char *wrd)
{ char *n;
  push(doname,install(wrd+1,&names));
}

void execarrowright(char *wrd)
{ char *n;
  pushname;
  if(n!=NULL) exc(lookup((CharP)"doarrowright",names),NULL);
}

void execarrowleft(char *wrd)
{ char *n;
  pushname;
  if(n!=NULL) exc(lookup((CharP)"doarrowleft",names),NULL);
}

void execarrowup(char *wrd)
{ char *n;
  pushname;
  if(n!=NULL) exc(lookup((CharP)"doarrowup",names),NULL);
}

void doword(char *wrd)
{ char *n;
  Long  b;

  if(exc==exci){                          // Executing a word
     n = lookup(wrd,names);
     if (n==NULL){ confusedword(wrd); }
     else        { b=exc(n,NULL);     }
  }
  else{
     b = exc(install(wrd,&names),NULL);   // Defining a word
  }
}

void execWord(char *wrd)
{ char *n;
  Long  b;

  state_aword[*wrd](wrd);
  ClrToken;
}

void execInt(char *wrd)
{ long n;
  sscanf(wrd,"%ld",&n);
  Resultpi(doint,&n); 
  ClrToken;
}

void execReal(char *wrd)
{ double r;
  sscanf(wrd,"%le",&r);
  Resultpr(doreal,&r);
  ClrToken;
}

void execSingle(char *wrd)
{ char c;
  c = *wrd;
  state_single[c](&c);
  ClrToken;
}

void execQuote(char *wrd)
{ push(dostr,wrd);
  ClrToken;
}

/*----------------------------------------------------------
  The function "interpretLine" does the lexical analysis and
  interpretation for a single line from the input stream.
  ----------------------------------------------------------*/

/*h#f*/ void dolex()
/*h# Test the lex function*/
{ char s1[512],s2[512];
  int  n;

  printf("Go Lex!!\n");
  get(s1); pop();             /*h#i(string:s1)*/
  printf("Input = (%s)\n",s1);
  printf("------------------------------\n");
  lexExecString(s1);
} 

int lexExecString(char *cptr)
{ char c,c0;

  state1  = state;
  state   = state_new;

  c0       = 0;
  finished = 0;
  ClrToken;
  while((c = *cptr++)&&(!finished)&&notstopped) state[c](&c);
  state[c0](&c0);
  state = state1;
  return(0);
}

/*----------------------------------------------------------
  The following "exec" functions take the appropriate action
  for a single token or number.
  ----------------------------------------------------------*/

void execToken(char *type, char *val)
{ char *hspace = "     ";
  printf("%sExec: (%10s) %s\n",hspace,type,val);
  ClrToken; }

void initStatec(void(*state[])(char*),void(*func)(char*))
{ int  i;
  for(i=0; i<256; i++){
    state[i] = func;
  }
}

void setStatec(void(*state[])(char*),void(*func)(char*),char*str)
{ int  i;
  char c;
  for(i=0; i<strlen(str); i++){
    c = str[i];
    state[c] = func;
  }
}

void initStatew(void(*state[])(char*),void(*func)(char*))
{ int  i;
  for(i=0; i<256; i++){
    state[i] = func;
  }
}

void setStatew(void(*state[])(char*),void(*func)(char*),char*str)
{ int  i;
  char c;
  for(i=0; i<strlen(str); i++){
    c = str[i];
    state[c] = func;
  }
}

void doopenfunc(char *c)
{
  push(domark,Token);
  npush++; 
  exc = excc;
}

void doclosefunc(char *c)
{ group();
  if (npush)  npush--;
  if (!npush) exc = exci;
}

void dodup(char *c)
{ execWord("dup"); }

void dodrop(char *c)
{ execWord("drop"); }

void dotranspose(char *c)
{ execWord("transpose"); }

void dodefine(char *wrd)
{
  push(doname,install(wrd,&names));
  exc(lookup((CharP)"docolon",names),NULL);
}

void doopenbracket(char *c)
{ execWord("["); }

void doclosebracket(char *c)
{ execWord("]"); }

void doopenindex(char *c)
{ execWord("("); }

void docloseindex(char *c)
{ ClrToken;
  execWord(Prev);
  *Prev = '\0';
  execWord("getstore");
  execWord("index");
}

void docomment(char *c)
{ finished = 1; }

/*-------------------------------------------------------*/



