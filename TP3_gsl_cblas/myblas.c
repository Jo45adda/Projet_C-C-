#include "inclusions_communes.h"

/* Pas (leading dimension) d'une matrice allouee en bloc contigu */
#ifdef _CBLAS_
static int ld(double **A, int dl, int fl, int fc)
{
  return (fl > dl) ? (int)(A[dl + 1] - A[dl]) : fc + 1;
}
#endif

/* ----------------------- BLAS de bas niveau ---------------------- */
void saxpy(double *z, double alpha, double *x, double *y, int d, int f)
{ /* z(d:f) = a.*x(d:f)+y(d:f) */
#ifndef _CBLAS_
  int i;
  for (i = d; i <= f; i++) z[i] = alpha * x[i] + y[i];
#else
  if (z != y) cblas_dcopy(f - d + 1, &y[d], 1, &z[d], 1);  /* :z=y         */
  cblas_daxpy(f - d + 1, alpha, &x[d], 1, &z[d], 1);       /* :z=alpha*x+z */
#endif
}

double dot(double *v, double *w, int d, int f)
{ /* retourne v(d:f)'*w(d:f) */
#ifndef _CBLAS_
  int i;
  double s = 0.0;
  for (i = d; i <= f; i++) s += v[i] * w[i];
  return s;
#else
  return cblas_ddot(f - d + 1, &v[d], 1, &w[d], 1);
#endif
}

void matvec(double *y, double **A, double *x, int dl, int fl, int dc, int fc)
{ /* y(dl:fl) = A(dl:fl,dc:fc)*x(dc:fc) */
#ifndef _CBLAS_
  int i, j;
  double s;
  for (i = dl; i <= fl; i++) {
    s = 0.0;
    for (j = dc; j <= fc; j++) s += A[i][j] * x[j];
    y[i] = s;
  }
#else
  cblas_dgemv(CblasRowMajor, CblasNoTrans, fl - dl + 1, fc - dc + 1,
              1.0, &A[dl][dc], ld(A, dl, fl, fc), &x[dc], 1,
              0.0, &y[dl], 1);
#endif
}

void opu(double **R, double a, double *x, double *y, int d, int f)
{ /* R(d:f,d:f) += a.*x(d:f)*y(d:f)' */
#ifndef _CBLAS_
  int i, j;
  for (i = d; i <= f; i++)
    for (j = d; j <= f; j++) R[i][j] += a * x[i] * y[j];
#else
  cblas_dger(CblasRowMajor, f - d + 1, f - d + 1, a,
             &x[d], 1, &y[d], 1, &R[d][d], ld(R, d, f, f));
#endif
}