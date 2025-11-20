#ifndef MATRIX_H
#define MATRIX_H

#include <stdlib.h>
#include "utils.h"
#include "hasse.h"

// !!!! Partie 3 !!!!
typedef struct {
    int rows;
    int cols;
    double **data;
} t_matrix;

t_matrix createEmptyMatrix(int n);
t_matrix createZeroMatrix(int rows, int cols);
void freeMatrix(t_matrix *m);

void copyMatrix(t_matrix dest, const t_matrix src);
double diffMatrices(const t_matrix a, const t_matrix b);
void multiplyMatrices(const t_matrix A, const t_matrix B, t_matrix Out);

t_matrix matrixFromAdjacency(tlist_adjacence *graphe);
t_matrix subMatrix(t_matrix matrix, t_partition part, int compo_index);

void multiplyVectorByMatrix(const double *vec_in, const t_matrix M, double *vec_out);
double diffVectors(const double *v1, const double *v2, int n);

void computeStationaryByIteration(const t_matrix subM, double *stationary_out, int maxIter, double eps);

int getPeriod(const t_matrix subM);

#endif
