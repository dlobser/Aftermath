/***************************************
 Copyright 2015, by Greg Lobser as an
 unpublished work. All rights reserved.
 ***************************************/

#include "amtypes.h"

extern int background;

#define white ", 	"
#define PLINES 4
#define ALINES 1
#define Key_Up     0101
#define Key_Down   0102
#define Key_Right  0103
#define Key_Left   0104
#define Key_Return  015
#define Key_Linefd  012
#define Key_Escape  033
#define Key_Delete 0177

extern int   LINES,COLS;
extern BtabP names;

extern FILE *vfilp;
//extern void amExecString(CharP line);
extern struct dict *dictexec;
//extern void (*execString)(CharP);
extern void execString(CharP);
