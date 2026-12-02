#ifndef ALLOC_H
#define ALLOC_H

/* Alloue un vecteur de n doubles et vérifie le succès de l'allocation */
double *alloc_dtab_1d(int n);

/* Libère proprement un vecteur */
double *free_dtab_1d(double *v);

#endif