#ifndef MATOPS_H
#define MATOPS_H

double **alloc_matrix(int m, int n);
void free_matrix(double **A, int m);
void transpose(double **A, double **AT, int m, int n);
void matmul(double **A, double **B, double **C, int m, int n, int p);
void qr_orthonormalize(double **A, int m, int n);

#endif
