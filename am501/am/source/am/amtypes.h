/***************************************
 Copyright 2015, by Greg Lobser as an
 unpublished work. All rights reserved.
 ***************************************/

#ifndef amtypes
#define amtypes

typedef long               Ptr;
typedef long               Long;
typedef int                Int;
typedef unsigned long      ULong;
typedef Long              *spointer;
typedef spointer          *ppointer;
typedef struct dict       *dictstar;
typedef char              *CharP;
typedef unsigned char     *UcharP;
typedef Long              *LongP;
typedef int               *IntP;
typedef double            *DoubleP;
typedef float             *FloatP;
typedef short int         *ShortP;
typedef struct list       *ListP;
typedef struct table      *TableP;
typedef struct fileio     *FileioP;
typedef struct signal     *SignalP;
typedef struct vector     *VectorP;
typedef struct dict       *DictP;
typedef struct omatrix    *OMatrixP;
typedef struct matrix     *MatrixP;
typedef struct message    *MessageP;
typedef struct btab       *BtabP;

typedef struct ftype      *FtypeP;
typedef struct key        *KeyP;
typedef struct field      *FieldP;
typedef struct fieldcheck *FieldcheckP;

#endif
