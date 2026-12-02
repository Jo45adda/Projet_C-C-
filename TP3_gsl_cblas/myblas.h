#ifndef MYBLAS_H
#define MYBLAS_H

/* Calcule z(d:f) = alpha * x(d:f) + y(d:f) */
void saxpy(double *z, double alpha, const double *x, const double *y, int d, int f);

#endif