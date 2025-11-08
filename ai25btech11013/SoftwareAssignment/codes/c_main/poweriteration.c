#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>
#include "../c_libs/poweriteration.h"
#include "../c_libs/matops.h"

// Frobenius norm calculation
double frobenius_norm(double **A, int m, int n) {
    double sum = 0.0;
    for (int i = 0; i < m; i++) {
        for (int j = 0; j < n; j++) {
            sum += A[i][j] * A[i][j];
        }
    }
    return sqrt(sum);
}
void power_iteration(double **A, int m, int n, int k,
                          double **U, double **S, double **V, int iters) {
//working on residual matrix
    double **A_res = alloc_matrix(m, n);
    for (int i = 0; i < m; ++i)
        for (int j = 0; j < n; ++j)
            A_res[i][j] = A[i][j];

    double *v = malloc(n * sizeof(double));    //right singular vector
    double *z = malloc(n * sizeof(double));    // A^T * (A * v)
    double *y = malloc(m * sizeof(double));    // A * v
    double *tmp = malloc(n * sizeof(double));  // used for orthogonalization
    double **PrevV = alloc_matrix(n, k);       // store previous columns for orth projection 
    int found = 0;
    srand((unsigned int)time(NULL));

    for (int comp = 0; comp < k; ++comp) {
        // initialize random vector
        for (int i = 0; i < n; ++i) v[i] = ((double)rand() / RAND_MAX - 0.5);

        // orthogonalize against previously found right singular vectors
        if (comp > 0) {
            for (int p = 0; p < comp; ++p) {
                double dot = 0.0;
                for (int i = 0; i < n; ++i) dot += PrevV[i][p] * v[i];
                for (int i = 0; i < n; ++i) v[i] -= dot * PrevV[i][p];
            }
        }

        // normalize v
        double vnorm = 0.0;
        for (int i = 0; i < n; ++i) vnorm += v[i] * v[i];
        vnorm = sqrt(vnorm);
        if (vnorm < 1e-14) {
            // re initialise if degenerate
            for (int i = 0; i < n; ++i) v[i] = ((double)rand() / RAND_MAX - 0.5);
            vnorm = 0.0;
            for (int i = 0; i < n; ++i) vnorm += v[i] * v[i];
            vnorm = sqrt(vnorm);
        }
        for (int i = 0; i < n; ++i) v[i] /= (vnorm > 0 ? vnorm : 1.0);

        // power iterations for this singular vector
        for (int it = 0; it < iters; ++it) {
            // y 
            for (int i = 0; i < m; ++i) {
                double s = 0.0;
                for (int j = 0; j < n; ++j) s += A_res[i][j] * v[j];
                y[i] = s;
            }

            // z 
            for (int j = 0; j < n; ++j) {
                double s = 0.0;
                for (int i = 0; i < m; ++i) s += A_res[i][j] * y[i];
                z[j] = s;
            }

            // orthogonalize z against previously found vectors's 
            if (comp > 0) {
                for (int p = 0; p < comp; ++p) {
                    double dot = 0.0;
                    for (int i = 0; i < n; ++i) dot += PrevV[i][p] * z[i];
                    for (int i = 0; i < n; ++i) z[i] -= dot * PrevV[i][p];
                }
            }

            // normalize z 
            double znorm = 0.0;
            for (int i = 0; i < n; ++i) znorm += z[i] * z[i];
            znorm = sqrt(znorm);
            if (znorm < 1e-14) break;
            for (int i = 0; i < n; ++i) v[i] = z[i] / znorm;
        }

        // final refinement: compute y = A_res * v (left vector)
        for (int i = 0; i < m; ++i) {
            double s = 0.0;
            for (int j = 0; j < n; ++j) s += A_res[i][j] * v[j];
            y[i] = s;
        }

        // sigma = ||y||
        double sigma = 0.0;
        for (int i = 0; i < m; ++i) sigma += y[i] * y[i];
        sigma = sqrt(sigma);

        if (sigma < 1e-14) {
            // singular value nearly zero -> stop
            for (int j = 0; j < k; ++j) S[j][j] = 0.0;
            break;
        }

        // u = y / sigma
        for (int i = 0; i < m; ++i) U[i][comp] = y[i] / sigma;

        // store v into V (and PrevV for orth)
        for (int i = 0; i < n; ++i) {
            V[i][comp] = v[i];
            PrevV[i][comp] = v[i];
        }

        // store singular value
        S[comp][comp] = sigma;

        // deflate: A_res = A_res - sigma * u * v^T
        for (int i = 0; i < m; ++i) {
            double ui = U[i][comp]; // already y/sigma
            double coef = sigma * ui; // equals y[i]
            for (int j = 0; j < n; ++j) {
                A_res[i][j] -= coef * V[j][comp];
            }
        }

        printf("Found comp %d: sigma = %g\n", comp+1, sigma);
    }

    // compute frobenius norm 
    double **US = alloc_matrix(m, k);
    double **VT = alloc_matrix(k, n);
    for (int i = 0; i < m; ++i)
        for (int j = 0; j < k; ++j)
            US[i][j] = U[i][j] * S[j][j];
    transpose(V, VT, n, k);
    double **recon = alloc_matrix(m, n);
    matmul(US, VT, recon, m, k, n);

    double **error = alloc_matrix(m, n);
    for (int i = 0; i < m; ++i)
        for (int j = 0; j < n; ++j) {
            *(*(error+i)+j)= A[i][j] - recon[i][j];
            
        }
    double frob_error=frobenius_norm(error,m,n);
    double A_norm = frobenius_norm(A, m, n);
    printf("Reconstruction relative error: %lf\n", frob_error / A_norm);

    // freeing matrix
    free_matrix(A_res, m);
    free(v); free(z); free(y); free(tmp);
    free_matrix(PrevV, n);
    free_matrix(US, m); free_matrix(VT, k); free_matrix(recon, m);
    free_matrix(error,m);
}
