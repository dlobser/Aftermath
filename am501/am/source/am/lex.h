/***************************************
 Copyright 2015, by Greg Lobser as an
 unpublished work. All rights reserved.
 ***************************************/

#ifndef LEXH
#define LEXH
#include <stdio.h>
#include <ctype.h>
// #include "dictionary.h"

#define SIZEWSTACK 10
extern char *wstack[];
extern int   iwstack;
extern int   nwstack;

extern int   wstkp;
extern int   iflex;

extern char *cardp;

extern int  funcStop();
extern int  lexExecString(char*);

extern void initLex();
extern void initStatec(void(*state[])(char*),void(*func)(char*));
extern void initStatew(void(*state[])(char*),void(*func)(char*));
extern void setStatec (void(*state[])(char*),void(*func)(char*),char*);
extern void setStatew (void(*state[])(char*),void(*func)(char*),char*);
extern void dolex();
extern void addToken(char*);
extern void execToken(char*,char*);
extern void execWord(char*);
extern void execInt(char*);
extern void execReal(char*);
extern void execSingle(char*);
extern void execQuote(char*);

extern void doopenfunc(char*);
extern void doclosefunc(char*);
extern void dodup(char*);
extern void dodrop(char*);
extern void doopenbracket(char*);
extern void doclosebracket(char*);
extern void doopenindex(char*);
extern void docloseindex(char*);
extern void dotranspose(char*);
extern void docomment(char*);

extern void dodefine(char*);
extern void doword(char*);
extern void defineword(char*);
extern void explainword(char*);
extern void makename(char*);
extern void execarrowright(char*);
extern void execarrowleft(char*);
extern void execarrowup(char*);

extern void lexnop           (char*);

extern void new_new          (char*);
extern void new_wordu        (char*);
extern void new_word         (char*);
extern void new_sword        (char*);
extern void new_sign         (char*);
extern void new_int          (char*);
extern void new_real         (char*);
extern void new_quote        (char*);
extern void new_single       (char*);
extern void new_openlist     (char*);
extern void new_closelist    (char*);
extern void new_openfunc     (char*);
extern void new_closefunc    (char*);
extern void new_openmatrix   (char*);
extern void new_closematrix  (char*);
extern void new_comment      (char*);
extern void new_under        (char*);
extern void new_number1      (char*);
extern void new_numberdot    (char*);
extern void new_openindex    (char*);
extern void new_realword     (char*);

extern void new_math         (char*);

extern void rw_real          (char*);
extern void rw_word          (char*);

extern void word_end         (char*);
extern void word_wordu       (char*);
extern void word_word        (char*);
extern void word_sword       (char*);
extern void word_quote       (char*);
extern void word_single      (char*);
extern void word_openlist    (char*);
extern void word_closelist   (char*);
extern void word_openmatrix  (char*);
extern void word_closematrix (char*);
extern void word_openfunc    (char*);
extern void word_closefunc   (char*);
extern void word_comment     (char*);
extern void word_period      (char*);
extern void word_openindex   (char*);
extern void word_endline     (char*);

extern void sword_end        (char*);
extern void sword_single     (char*);

extern void wordw_endline    (char*);
extern void wordw_wordu      (char*);
extern void wordw_word       (char*);
extern void wordw_number     (char*);
extern void wordw_quote      (char*);
extern void wordw_single     (char*);
extern void wordw_openlist   (char*);
extern void wordw_closelist  (char*);
extern void wordw_openmatrix (char*);
extern void wordw_closematrix(char*);
extern void wordw_openfunc   (char*);
extern void wordw_closefunc  (char*);
extern void wordw_comment    (char*);
extern void wordw_under      (char*);
extern void wordw_number1    (char*);
extern void wordw_numberdot  (char*);
extern void wordw_openindex  (char*);
extern void wordw_math       (char*);

extern void number1_wordu    (char*);
extern void number1_word     (char*);
extern void number1_dotword  (char*);
extern void number1_number   (char*);
extern void number1_zero     (char*);
extern void number1_closelist(char*);

extern void math_closelist   (char*);

extern void numberdot_wordu  (char*);
extern void numberdot_word   (char*);

extern void number_end        (char*);
extern void number_number     (char*);
extern void number_quote      (char*);
extern void number_single     (char*);
extern void number_openlist   (char*);
extern void number_closelist  (char*);
extern void number_openmatrix (char*);
extern void number_closematrix(char*);
extern void number_openfunc   (char*);
extern void number_closefunc  (char*);
extern void number_comment    (char*);

extern void quote_quote       (char*);
extern void quote_end         (char*);

extern void sign_end          (char*);
extern void sign_int          (char*);
extern void sign_real         (char*);
extern void sign_word         (char*);
extern void sign_sword        (char*);
extern void sign_single       (char*);

extern void int_end           (char*);
extern void int_int           (char*);
extern void int_real          (char*);
extern void int_single        (char*);

extern void real_end          (char*);
extern void real_real         (char*);
extern void real_reale        (char*);
extern void real_single       (char*);

extern void reale_end         (char*);
extern void reale_reales      (char*);
extern void reale_single      (char*);

#endif
