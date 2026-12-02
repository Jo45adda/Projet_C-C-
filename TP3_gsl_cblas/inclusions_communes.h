#ifndef _INCLUSIONS_COMMUNES_H_
#define _INCLUSIONS_COMMUNES_H_

/* ==== Copyright: F.LEFEVRE, URCA, 2021 ==== */

#include <math.h>   /* sqrt()...         */
#include <stdio.h>  /* printf()...       */
#include <stdlib.h> /* malloc()...       */
#include <time.h>   /* clock()...        */
#include <assert.h> /* assert()...       */

#ifdef _CBLAS_
#include <gsl/gsl_cblas.h>
#endif

/* -----------------------  alloc.c -------------------------------------- */
double *alloc_dtab_1d(int n);
double *free_dtab_1d(double *v);
double **alloc_dtab_2d(int m, int n);
double **free_dtab_2d(double **M);

/* -----------------------  disp.c --------------------------------------- */
void disp_dtab_1d(char *message, double *V, int n);
void disp_dtab_2d(char *message, double **M, int m, int n);

/* -----------------------  myblas.c ------------------------------------- */
void   saxpy(double *z, double alpha, double *x, double *y, int d, int f);
double   dot(double *v, double *w, int d, int f);
void  matvec(double *y, double **A, double *x, int dl, int fl, int dc, int fc);
void     opu(double **R, double a, double *x, double *y, int d, int f);

#endif