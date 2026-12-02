#include "inclusions_communes.h"

double *alloc_dtab_1d(int n)
{
  double *v;
  assert(n > 0);
  v = (double *)malloc(n * sizeof(double));
  if (v == NULL) {
    printf("Echec d'allocation d'un vecteur de %d doubles\n", n);
    exit(EXIT_FAILURE);
  }
  return v;
}

double *free_dtab_1d(double *v)
{
  if (v != NULL) free(v);
  return NULL;
}

/* Matrice m x n stockee en un seul bloc contigu (necessaire pour cblas) */
double **alloc_dtab_2d(int m, int n)
{
  double **M;
  int i;
  assert(m > 0 && n > 0);
  M = (double **)malloc(m * sizeof(double *));
  if (M == NULL) {
    printf("Echec d'allocation (pointeurs de lignes)\n");
    exit(EXIT_FAILURE);
  }
  M[0] = (double *)malloc((size_t)m * n * sizeof(double));
  if (M[0] == NULL) {
    printf("Echec d'allocation d'une matrice %d x %d\n", m, n);
    exit(EXIT_FAILURE);
  }
  for (i = 1; i < m; i++) M[i] = M[0] + (size_t)i * n;
  return M;
}

double **free_dtab_2d(double **M)
{
  if (M != NULL) {
    free(M[0]);
    free(M);
  }
  return NULL;
}