/***************************************
 Copyright 2015, by Greg Lobser as an
 unpublished work. All rights reserved.
 ***************************************/

#ifndef ClassCmatrixP
#define ClassCmatrixP

extern double** create_mat ();
extern double*  create_vect();
extern void     free_mat   ();
extern void     free_vect  ();
extern void     copy_mat   ();
extern void     copy_matr  ();
extern void     copy_mati  ();
extern void     get_mat    ();
extern void     get_matr   ();
extern void     get_mati   ();
extern void     get_vect   ();
extern void     get_vectr  ();
extern void     get_vecti  ();
extern void     cm_modes   ();
extern void     cbal       ();
extern void     corth      ();
extern Long      min0       ();
extern void     eis_cdiv   ();
extern void     eis_csroot ();
extern double   eis_pythag ();
extern void     cbabk2     ();
extern void     normalize_vecs();

extern void     htridi     ();
extern void     tql2       ();
extern double   dsign      ();
extern void     htribk     ();

#endif
