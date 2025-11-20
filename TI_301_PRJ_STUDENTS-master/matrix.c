#include "matrix.h"
#include <stdio.h>
#include <string.h>
#include <math.h>

#define MAX(a,b) ((a) > (b) ? (a) : (b))

t_matrix createEmptyMatrix(int n) {
    return createZeroMatrix(n, n);
}

t_matrix createZeroMatrix(int rows, int cols) {
    t_matrix m;
    m.rows = rows;
    m.cols = cols;
    m.data = (double**) malloc(rows * sizeof(double*));
    if (!m.data) {
        perror("malloc matrix rows");
        exit(EXIT_FAILURE);
    }
    for (int i = 0; i < rows; i++) {
        m.data[i] = (double*) calloc(cols, sizeof(double));
        if (!m.data[i]) {
            perror("calloc matrix row");
            exit(EXIT_FAILURE);
        }
    }
    return m;
}

void freeMatrix(t_matrix *m) {
    if (!m || !m->data) return;
    for (int i = 0; i < m->rows; i++) {
        free(m->data[i]);
    }
    free(m->data);
    m->data = NULL;
    m->rows = m->cols = 0;
}

void copyMatrix(t_matrix dest, const t_matrix src) {
    if (dest.rows != src.rows || dest.cols != src.cols) {
        fprintf(stderr, "copyMatrix: dimension mismatch\n");
        exit(EXIT_FAILURE);
    }
    for (int i = 0; i < src.rows; i++) {
        memcpy(dest.data[i], src.data[i], sizeof(double) * src.cols);
    }
}

double diffMatrices(const t_matrix a, const t_matrix b) {
    if (a.rows != b.rows || a.cols != b.cols) {
        fprintf(stderr, "diffMatrices: dimension mismatch\n");
        exit(EXIT_FAILURE);
    }
    double sum = 0.0;
    for (int i = 0; i < a.rows; i++) {
        for (int j = 0; j < a.cols; j++) {
            sum += fabs(a.data[i][j] - b.data[i][j]);
        }
    }
    return sum;
}

void multiplyMatrices(const t_matrix A, const t_matrix B, t_matrix Out) {
    if (A.cols != B.rows || Out.rows != A.rows || Out.cols != B.cols) {
        fprintf(stderr, "multiplyMatrices: dimension mismatch\n");
        exit(EXIT_FAILURE);
    }
    for (int i = 0; i < Out.rows; i++) {
        for (int j = 0; j < Out.cols; j++) Out.data[i][j] = 0.0;
    }
    for (int i = 0; i < A.rows; i++) {
        for (int k = 0; k < A.cols; k++) {
            double aik = A.data[i][k];
            if (aik == 0.0) continue;
            for (int j = 0; j < B.cols; j++) {
                Out.data[i][j] += aik * B.data[k][j];
            }
        }
    }
}


t_matrix matrixFromAdjacency(tlist_adjacence *graphe) {
    int n = graphe->taille;
    t_matrix M = createZeroMatrix(n, n);
    for (int i = 0; i < n; i++) {
        t_cell *cur = graphe->list_a[i].head;
        while (cur != NULL) {
            int j = cur->top; // on suppose déjà en 0-based
            if (j < 0 || j >= n) {
                fprintf(stderr, "matrixFromAdjacency: index out of bound %d\n", j);
                exit(EXIT_FAILURE);
            }
            M.data[i][j] = cur->prob;
            cur = cur->next;
        }
    }
    return M;
}


t_matrix subMatrix(t_matrix matrix, t_partition part, int compo_index) {
    if (compo_index < 0 || compo_index >= part.count) {
        fprintf(stderr, "subMatrix: compo_index out of range\n");
        exit(EXIT_FAILURE);
    }
    t_classe *cl = &part.classes[compo_index];
    int m = cl->nbre_som;
    t_matrix sub = createZeroMatrix(m, m);

    for (int r = 0; r < m; r++) {
        int v = cl->vertices[r];
        for (int c = 0; c < m; c++) {
            int u = cl->vertices[c];
            sub.data[r][c] = matrix.data[v][u];
        }
    }
    return sub;
}

void multiplyVectorByMatrix(const double *vec_in, const t_matrix M, double *vec_out) {
    // vec_out length = M.cols, vec_in length = M.rows (vector is row-vector)
    for (int j = 0; j < M.cols; j++) vec_out[j] = 0.0;
    for (int i = 0; i < M.rows; i++) {
        double vi = vec_in[i];
        if (vi == 0.0) continue;
        for (int j = 0; j < M.cols; j++) {
            vec_out[j] += vi * M.data[i][j];
        }
    }
}

double diffVectors(const double *v1, const double *v2, int n) {
    double s = 0.0;
    for (int i = 0; i < n; i++) s += fabs(v1[i] - v2[i]);
    return s;
}

void computeStationaryByIteration(const t_matrix subM, double *stationary_out, int maxIter, double eps) {
    int n = subM.rows;
    double *v_curr = (double*) malloc(n * sizeof(double));
    double *v_next = (double*) malloc(n * sizeof(double));
    if (!v_curr || !v_next) { perror("malloc vectors"); exit(EXIT_FAILURE); }

    for (int i = 0; i < n; i++) v_curr[i] = 1.0 / n;

    int iter = 0;
    while (iter < maxIter) {
        multiplyVectorByMatrix(v_curr, subM, v_next);
        double sum = 0.0;
        for (int i = 0; i < n; i++) sum += v_next[i];
        if (sum > 0) {
            for (int i = 0; i < n; i++) v_next[i] /= sum;
        }
        double d = diffVectors(v_curr, v_next, n);
        for (int i = 0; i < n; i++) v_curr[i] = v_next[i];
        if (d < eps) break;
        iter++;
    }

    for (int i = 0; i < n; i++) stationary_out[i] = v_curr[i];

    free(v_curr);
    free(v_next);
}

static int compute_gcd(int a, int b) {
    if (a == 0) return b;
    if (b == 0) return a;
    while (b != 0) {
        int tmp = b;
        b = a % b;
        a = tmp;
    }
    return a;
}

static int gcd_array(int *vals, int nbvals) {
    if (nbvals == 0) return 0;
    int result = vals[0];
    for (int i = 1; i < nbvals; i++) result = compute_gcd(result, vals[i]);
    return result;
}


int getPeriod(const t_matrix subM) {
    int n = subM.rows;
    if (n <= 0) return 0;

    t_matrix power = createEmptyMatrix(n);
    t_matrix result = createEmptyMatrix(n);
    copyMatrix(power, subM);

    int *periods = (int*) malloc(n * sizeof(int));
    int period_count = 0;
    double eps = 1e-12;

    for (int cpt = 1; cpt <= n; cpt++) {
        int diag_nonzero = 0;
        for (int i = 0; i < n; i++) {
            if (power.data[i][i] > eps) {
                diag_nonzero = 1;
                break;
            }
        }
        if (diag_nonzero) {
            periods[period_count++] = cpt;
        }
        multiplyMatrices(power, subM, result);
        copyMatrix(power, result);
    }

    int g = gcd_array(periods, period_count);

    free(periods);
    freeMatrix(&power);
    freeMatrix(&result);
    return g;
}