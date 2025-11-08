#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include "../c_libs/matops.h"

double **alloc_matrix(int m, int n) {
    double **A = malloc(m * sizeof(double *));
    for (int i = 0; i < m; i++) {
        A[i] = calloc(n, sizeof(double));
    }
    return A;
}

void free_matrix(double **A, int m) {
    for (int i = 0; i < m; i++) {
        free(A[i]);
    }
    free(A);
}

void transpose(double **A, double **AT, int m, int n) {
    for (int i = 0; i < m; i++) {
        for (int j = 0; j < n; j++) {
            AT[j][i] = A[i][j];
        }
    }
}

void matmul(double **A, double **B, double **C, int m, int n, int p) {
    for (int i = 0; i < m; i++) {
        for (int j = 0; j < p; j++) {
            double s = 0.0;
            for (int k = 0; k < n; k++) {
                s += A[i][k] * B[k][j];
            }
            C[i][j] = s;
        }
    }
}

