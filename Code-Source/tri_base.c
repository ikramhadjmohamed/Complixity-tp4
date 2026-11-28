#include <stdlib.h>
#include "tri_base.h"

int cle(int x, int i) {
    while (i > 0) {
        x /= 10;
        i--;
    }
    return x % 10;
}

void triAux(int T[], int n, int i) {
    int compte[10] = {0};
    int *sortie = malloc(n * sizeof(int));
    int j, c;

    if (sortie == NULL) return;

    /* 1. compter combien d'éléments ont chaque chiffre */
    for (j = 0; j < n; j++)
        compte[cle(T[j], i)]++;

    /* 2. cumuler : compte[c] = position de fin (exclue) du chiffre c */
    for (c = 1; c < 10; c++)
        compte[c] += compte[c - 1];

    /* 3. placer de droite à gauche pour garder la stabilité */
    for (j = n - 1; j >= 0; j--) {
        c = cle(T[j], i);
        compte[c]--;
        sortie[compte[c]] = T[j];
    }

    /* 4. recopier dans T */
    for (j = 0; j < n; j++)
        T[j] = sortie[j];

    free(sortie);
}

void triBase(int T[], int n, int k) {
    int i;
    for (i = 0; i < k; i++)
        triAux(T, n, i);
}