void permuter(int *a, int *b) {
    int tmp = *a;
    *a = *b;
    *b = tmp;
}

void triBulle(int T[], int n) {
    int changement = 1;
    int i;
    while (changement) {
        changement = 0;
        for (i = 0; i < n - 1; i++) {
            if (T[i] > T[i + 1]) {
                permuter(&T[i], &T[i + 1]);
                changement = 1;
            }
        }
    }
}