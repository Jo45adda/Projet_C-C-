#include "inclusions_communes.h"

#define N 1000          /* taille des vecteurs / matrices      */
#define NB_SAXPY 1000000 /* 1.000.000 de saxpy                  */
#define NB_DOT   1000000 /* 1.000.000 de produits scalaires     */
#define NB_MV    1000    /* 1000 produits matrice-vecteur       */
#define NB_OPU   1000    /* 1000 outer product updates          */

static double secondes(clock_t t0)
{
  return (double)(clock() - t0) / CLOCKS_PER_SEC;
}

/* Petit test sur des tailles reduites : resultats verifiables a la main */
static void validation(void)
{
  int i, j, n = 5;
  double *x = alloc_dtab_1d(n), *y = alloc_dtab_1d(n), *z = alloc_dtab_1d(n);
  double **A = alloc_dtab_2d(n, n), **R = alloc_dtab_2d(n, n);

  for (i = 0; i < n; i++) {
    x[i] = i + 1.0; y[i] = 10.0; z[i] = 0.0;
    for (j = 0; j < n; j++) { A[i][j] = (i == j) ? 2.0 : 0.0; R[i][j] = 0.0; }
  }
  disp_dtab_1d("x", x, n);
  disp_dtab_1d("y", y, n);

  saxpy(z, 2.5, x, y, 1, 3);
  disp_dtab_1d("saxpy z(1:3)=2.5*x+y (attendu: 0 15 17.5 20 0)", z, n);

  printf("dot(x,y,0,4) = %.3f (attendu 150)\n", dot(x, y, 0, n - 1));

  matvec(z, A, x, 0, n - 1, 0, n - 1);
  disp_dtab_1d("matvec z=2*I*x (attendu 2 4 6 8 10)", z, n);

  opu(R, 1.0, x, x, 1, 3);
  disp_dtab_2d("opu R(1:3,1:3)+=x*x' (attendu bloc [4 6 8;6 9 12;8 12 16])", R, n, n);

  free_dtab_1d(x); free_dtab_1d(y); free_dtab_1d(z);
  free_dtab_2d(A); free_dtab_2d(R);
}

int main(void)
{
  int i, j, k;
  double *x, *y, *z, **A, **R, s;
  clock_t t0;

  validation();

  x = alloc_dtab_1d(N); y = alloc_dtab_1d(N); z = alloc_dtab_1d(N);
  A = alloc_dtab_2d(N, N); R = alloc_dtab_2d(N, N);
  for (i = 0; i < N; i++) {
    x[i] = 1.0 / (i + 1); y[i] = 1.0 + i % 7; z[i] = 0.0;
    for (j = 0; j < N; j++) { A[i][j] = 1.0 / (i + j + 1); R[i][j] = 0.0; }
  }

  printf("\n=== Temps de calcul (N = %d) ===\n", N);

  t0 = clock();
  for (k = 0; k < NB_SAXPY; k++) saxpy(z, 0.5, x, y, 0, N - 1);
  printf("%d saxpy      : %8.3f s   (z[N-1]=%g)\n", NB_SAXPY, secondes(t0), z[N - 1]);

  s = 0.0;
  t0 = clock();
  for (k = 0; k < NB_DOT; k++) s += dot(x, y, 0, N - 1);
  printf("%d dot        : %8.3f s   (somme=%g)\n", NB_DOT, secondes(t0), s);

  t0 = clock();
  for (k = 0; k < NB_MV; k++) matvec(z, A, x, 0, N - 1, 0, N - 1);
  printf("%d matvec     : %8.3f s   (z[0]=%g)\n", NB_MV, secondes(t0), z[0]);

  t0 = clock();
  for (k = 0; k < NB_OPU; k++) opu(R, 1.0e-3, x, y, 0, N - 1);
  printf("%d opu        : %8.3f s   (R[0][0]=%g)\n", NB_OPU, secondes(t0), R[0][0]);

  free_dtab_1d(x); free_dtab_1d(y); free_dtab_1d(z);
  free_dtab_2d(A); free_dtab_2d(R);
  return 0;
}