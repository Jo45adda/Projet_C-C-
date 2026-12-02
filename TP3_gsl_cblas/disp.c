#include "inclusions_communes.h"

void disp_dtab_1d(char *message, double *V, int n)
{
  int i;
  printf("%s\n", message);
  for (i = 0; i < n; i++) printf("%10.3f ", V[i]);
  printf("\n");
}

void disp_dtab_2d(char *message, double **M, int m, int n)
{
  int i, j;
  printf("%s\n", message);
  for (i = 0; i < m; i++) {
    for (j = 0; j < n; j++) printf("%10.3f ", M[i][j]);
    printf("\n");
  }
}