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