#include "tri_bulle.h"

void triBulleOpt(int T[], int n) {
    int m = n - 2;
    int changement = 1;
    int i;
    while (changement && m >= 0) {
        changement = 0;
        for (i = 0; i <= m; i++) {
            if (T[i] > T[i + 1]) {
                permuter(&T[i], &T[i + 1]);
                changement = 1;
            }
        }
        m--;
    }
}