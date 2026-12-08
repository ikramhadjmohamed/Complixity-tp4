#include <stdio.h>
#include <stdlib.h>

/* =====================================================================
   METHODE 1 : fusion avec un tableau auxiliaire (nouveau tableau)
   T1 = T[debut..milieu]   (curseur i)
   T2 = T[milieu+1..fin]   (curseur j)
   On compare T[i] et T[j], on copie le plus petit dans Tmp (curseur k)
   ===================================================================== */
void fusion1(int T[], int debut, int milieu, int fin) {
    int n = fin - debut + 1;
    int *Tmp = malloc(n * sizeof(int));   /* nouveau tableau physique */
    int i = debut;        /* curseur sur T1 */
    int j = milieu + 1;   /* curseur sur T2 */
    int k = 0;            /* curseur sur Tmp */

    while (i <= milieu && j <= fin) {
        if (T[i] <= T[j]) Tmp[k++] = T[i++];
        else              Tmp[k++] = T[j++];
    }
    while (i <= milieu) Tmp[k++] = T[i++];   /* reste de T1 */
    while (j <= fin)    Tmp[k++] = T[j++];   /* reste de T2 */

    for (k = 0; k < n; k++)                  /* recopie dans T */
        T[debut + k] = Tmp[k];
    free(Tmp);
}

/* =====================================================================
   METHODE 2 : fusion sur place (dans le même tableau)
   p1 pointe au début de la 1re moitié, p2 au début de la 2e moitié.
   Si T[p2] < T[p1] : on place T[p2] à la position p1 et on DECALE
   d'une case vers la droite les éléments T[p1..p2-1].
   ===================================================================== */
void fusion2(int T[], int debut, int milieu, int fin) {
    int p1 = debut;
    int p2 = milieu + 1;

    if (T[milieu] <= T[p2]) return;          /* déjà dans l'ordre */

    while (p1 <= milieu && p2 <= fin) {
        if (T[p1] <= T[p2]) {
            p1++;                            /* T[p1] est déjà bien placé */
        } else {
            int x = T[p2];
            for (int k = p2; k > p1; k--)    /* décalage vers la droite */
                T[k] = T[k - 1];
            T[p1] = x;
            p1++; milieu++; p2++;            /* tout avance d'une case */
        }
    }
}

/* ===================== Tri fusion (récursif) ===================== */
void triFusion(int T[], int debut, int fin, int methode) {
    if (debut < fin) {
        int milieu = (debut + fin) / 2;
        triFusion(T, debut, milieu, methode);       /* trier la gauche */
        triFusion(T, milieu + 1, fin, methode);     /* trier la droite */
        if (methode == 1) fusion1(T, debut, milieu, fin);
        else              fusion2(T, debut, milieu, fin);
    }
}

void afficher(int T[], int n) {
    for (int i = 0; i < n; i++) printf("%d ", T[i]);
    printf("\n");
}
