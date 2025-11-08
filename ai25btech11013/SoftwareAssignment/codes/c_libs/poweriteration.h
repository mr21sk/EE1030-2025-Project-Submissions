#ifndef BLOCKPOWERITERATION_H
#define BLOCKPOWERITERATION_H

void power_iteration(double **A, int m, int n, int k,
                          double **U, double **S, double **V, int iters);

double frobenius_norm(double **A, int m, int n);



#endif





