#include <math.h>
#include <stdlib.h>
#include <stdio.h>
#include "matrix_svd.h"

// Function to calculate norm of the vector
static double norm(const double* x, int n) {
    double s = 0.0;
    for (int i = 0; i < n; ++i)
        s += x[i] * x[i];
    return sqrt(s);
}

// Function the normalize the vector(making vector length equal to one)
static void normalize(double* x, int n) {
    double nrm = norm(x, n);
    if (nrm < 1e-12) return;
    for (int i = 0; i < n; ++i)
        x[i] /= nrm;
}

// Rank-k reduction (approximate SVD)
// A is the original m×n matrix
// Ak is the reconstructed rank-k approximation matrix
void rank_reduce(double* A, int m, int n, int k, double* Ak) {
    int i, j, comp, iter;

    // Giving memory
    double** R = malloc(m * sizeof(double*));
    for (i = 0; i < m; i++)
        R[i] = malloc(n * sizeof(double));

    double* u = malloc(m * sizeof(double));
    double* v = malloc(n * sizeof(double));
    double* temp = malloc(m * sizeof(double));

    for (i = 0; i < m; ++i)
        for (j = 0; j < n; ++j) {
            R[i][j] = A[i*n + j];
            Ak[i*n + j] = 0.0;
        }

    if (k > m) k = m;
    if (k > n) k = n;

    printf("  Starting rank-%d reduction (%dx%d)\n", k, m, n);
    fflush(stdout);

    // To compute major rank-k components
    for (comp = 0; comp < k; ++comp) {
        printf("    Component %d/%d\n", comp + 1, k);
        fflush(stdout);

        // Starting with random u
        for (i = 0; i < m; ++i)
            u[i] = 1.0;

        // Using power iteration to estimate singular vectors
        for (iter = 0; iter < 10; ++iter) {
            // v = R^T * u
            for (j = 0; j < n; ++j) {
                double s = 0.0;
                for (i = 0; i < m; ++i)
                    s += R[i][j] * u[i];
                v[j] = s;
            }
            normalize(v, n);

            // temp = R * v
            for (i = 0; i < m; ++i) {
                double s = 0.0;
                for (j = 0; j < n; ++j)
                    s += R[i][j] * v[j];
                temp[i] = s;
            }
            normalize(temp, m);

            // Updating u 
            for (i = 0; i < m; ++i)
                u[i] = temp[i];
        }

        // Finding singular value sigma = uᵀ R v
        double sigma = 0.0;
        for (i = 0; i < m; ++i)
            for (j = 0; j < n; ++j)
                sigma += R[i][j] * u[i] * v[j];

        // Updating Ak += sigma * u * vᵀ and  R -= sigma * u * vᵀ
        for (i = 0; i < m; ++i)
            for (j = 0; j < n; ++j) {
                double val = sigma * u[i] * v[j];
                Ak[i*n + j] += val;
                R[i][j] -= val;
            }
    }

    // Freeing the memory
    for (i = 0; i < m; i++)
        free(R[i]);
    free(R);
    free(u);
    free(v);
    free(temp);
}
