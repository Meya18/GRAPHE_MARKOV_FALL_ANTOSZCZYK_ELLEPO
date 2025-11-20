#include <stdio.h>
#include <stdlib.h>
#include <math.h>

/*
   Test PARTIE 3 SANS AUCUNE FONCTION
   - Matrice codée en dur
   - Calcul manuel des puissances
   - Calcul manuel stationnaire
*/

#define N 3   // taille de la matrice

/* ----- multiplie A*B et stocke dans R ----- */
void mult(double A[N][N], double B[N][N], double R[N][N]) {
    for (int i = 0; i < N; i++)
        for (int j = 0; j < N; j++) {
            R[i][j] = 0;
            for (int k = 0; k < N; k++)
                R[i][j] += A[i][k] * B[k][j];
        }
}

/* ----- imprime matrice ----- */
void printM(double M[N][N]) {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++)
            printf("%.3f ", M[i][j]);
        printf("\n");
    }
}

/* ----- norme L1 entre vecteurs ----- */
double diff(double *v, double *u) {
    double s = 0;
    for (int i = 0; i < N; i++)
        s += fabs(v[i] - u[i]);
    return s;
}

int main() {

    printf("=== TEST PARTIE 3 (version indépendante) ===\n\n");

    /* ===================================================
        1) MATRICE DE TRANSITION EN DUR
       =================================================== */

    double M[N][N] = {
            {0.0, 1.0, 0.0},
            {0.0, 0.0, 1.0},
            {1.0, 0.0, 0.0}
    };

    /*
       Ce graphe forme un cycle 0→1→2→0
       → période = 3
    */

    printf("Matrice M :\n");
    printM(M);
    printf("\n");


    /* ===================================================
        2) CALCUL DE LA PERIODE (via les puissances Mᵏ)
       =================================================== */

    double P[N][N], tmp[N][N];

    // initial P = M
    mult(M, M, tmp); // on prépare M²
    for (int i = 0; i < N; i++)
        for (int j = 0; j < N; j++)
            P[i][j] = M[i][j];

    int period_list[100];
    int pcount = 0;

    for (int k = 1; k <= 10; k++) {

        // Vérifie si un élément diagonal > 0
        int diagNZ = 0;
        for (int i = 0; i < N; i++)
            if (P[i][i] > 1e-12)
                diagNZ = 1;

        if (diagNZ) {
            period_list[pcount++] = k;
        }

        // P = P * M
        mult(P, M, tmp);

        // copie tmp → P
        for (int i = 0; i < N; i++)
            for (int j = 0; j < N; j++)
                P[i][j] = tmp[i][j];
    }

    // gcd
    int g = period_list[0];
    for (int i = 1; i < pcount; i++) {
        int a = g, b = period_list[i], t;
        while (b != 0) { t = a % b; a = b; b = t; }
        g = a;
    }

    printf("Période détectée = %d\n\n", g);


    /* ===================================================
        3) DISTRIBUTION STATIONNAIRE (méthode puissance)
       =================================================== */

    double v[N], vnew[N];

    // distribution initiale uniforme
    for (int i = 0; i < N; i++) v[i] = 1.0/N;

    for (int iter = 0; iter < 1000; iter++) {
        // vnew = v * M
        for (int j = 0; j < N; j++) {
            vnew[j] = 0;
            for (int i = 0; i < N; i++)
                vnew[j] += v[i] * M[i][j];
        }

        // normalisation
        double s = 0;
        for (int i = 0; i < N; i++) s += vnew[i];
        for (int i = 0; i < N; i++) vnew[i] /= s;

        if (diff(v, vnew) < 1e-12)
            break;

        for (int i = 0; i < N; i++)
            v[i] = vnew[i];
    }

    printf("Distribution stationnaire approximée :\n");
    for (int i = 0; i < N; i++)
        printf("%.6f ", v[i]);
    printf("\n\n");

    printf("=== FIN TEST ===\n");
    return 0;
}
