#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <time.h>

#define MAX_ITERS 2000 // max iterations in power iteration
#define TOL 1e-9  // related to convergence in power iteration

// y = A * x  (A: m x n, x: n x 1, y: m x 1)
void mat_vec_mul(const double *A, int m, int n, const double *x, double *y) {
    for (int row = 0; row < m; ++row) {
        double s = 0.0;
        double *row_first_element = A + (row*n);
        for (int col = 0; col < n; ++col) s += row_first_element[col] * x[col];
        y[row] = s;
    }
}

// y = A^T * x  (A: m x n, x: m x 1, y: n x 1)
void matT_vec_mul(const double *A, int m, int n, const double *x, double *y) {
    for (int j = 0; j < n; ++j) {
        double s = 0.0;
        for (int i = 0; i < m; ++i) s += A[i*n+j] * x[i];
        y[j] = s;
    }
}

double vec_norm(const double *x, int n) {
    double s = 0.0;
    for (int i = 0; i < n; ++i) s += x[i]*x[i];
    return sqrt(s);
}

void vec_scale(double *x, int n, double s) {
    for (int i = 0; i < n; ++i) x[i] *= s;
}

// y = x (copy)
void vec_copy(double *y, const double *x, int n) {
    for (int i = 0; i < n; ++i) y[i] = x[i];
}

// y = 0
void vec_zero(double *y, int n) {
    for (int i = 0; i < n; ++i) y[i] = 0.0;
}

// A_out += alpha * (u * v^T)  where u is m-vector, v is n-vector
void rank1_add(double *A_out, int m, int n, const double *u, const double *v, double alpha) {
    for (int i = 0; i < m; ++i) {
        double uu = alpha * u[i];
        double *row = A_out + (i*n);
        for (int j = 0; j < n; ++j) {
            row[j] += uu * v[j];
        }
    }
}

// A_in and A_work are m x n
// A_work -= alpha * (u * v^T)
void rank1_subtract(double *A_work, int m, int n, const double *u, const double *v, double alpha) {
    for (int i = 0; i < m; ++i) {
        double uu = alpha * u[i];
        double *row = A_work + (i*n);
        for (int j = 0; j < n; ++j) {
            row[j] -= uu * v[j];
        }
    }
}


// Power iteration to approximate top eigenvector of B^T B
// We compute v <- normalized eigenvector (size n) of B^T B
// by iterating v_{t+1} = B^T(B v_t)
void power_iteration_BT_B(const double *B, int m, int n, double *v_out) {
    // to find the largest eigen vector of B^T B
    // initialize random vector
    double *v = (double*)malloc(sizeof(double)*n);
    double *tmp_m = (double*)malloc(sizeof(double)*m); // for B*v
    double *tmp_n = (double*)malloc(sizeof(double)*n); // for B^T*(B*v)

    // assign v with some random values 
    // simple random seed
    srand((unsigned)time(NULL));
    for (int i = 0; i < n; ++i) {
        v[i] = ((double)rand() / RAND_MAX);
    }

    // normalize (make V a unit vector)
    double norm = vec_norm(v, n);
    if (norm == 0.0) norm = 1.0;
    vec_scale(v, n, 1.0 / norm);

    for (int it = 0; it < MAX_ITERS; ++it) {
        // tmp_m = B * v
        mat_vec_mul(B, m, n, v, tmp_m);
        // tmp_n = B^T * tmp_m
        matT_vec_mul(B, m, n, tmp_m, tmp_n);

        // normalize tmp_n -> new v
        double nrm = vec_norm(tmp_n, n);
        if (nrm == 0.0) break;
        for (int j = 0; j < n; ++j) tmp_n[j] /= nrm; // vec scale?

        // compute change
        double diff = 0.0;
        for (int j = 0; j < n; ++j) {
            double d = tmp_n[j] - v[j];
            diff += d*d;
        }
        vec_copy(v, tmp_n, n);
        if (diff < TOL*TOL) break; // converged
    }

    vec_copy(v_out, v, n);
    free(v);
    free(tmp_m);
    free(tmp_n);
}


// A_in: pointer to double (m*n), row-major
// A_out: pointer to double (m*n) to be filled with reconstructed matrix Ak
// Uses simple deflation after extracting each top sv triplet
double svd_truncated(const double* A_in, int m, int n, int k, double* A_out) {
    
    double *B = (double*)malloc(sizeof(double)*m*n);
    double *Ucol = (double*)malloc(sizeof(double)*m); // u
    double *Vcol = (double*)malloc(sizeof(double)*n); // v

    // B = A_in (copy)
    memcpy(B, A_in, sizeof(double)*m*n);

    // initialize A_out = zeros
    for (int i = 0; i < m*n; ++i) A_out[i] = 0.0;


    for (int comp = 0; comp < k; ++comp) {
        // compute top right singular vector v for current B via power iteration on B^T B
        power_iteration_BT_B(B, m, n, Vcol);

        // compute B * v = tmp (m-vector)
        double *tmp_m = (double*)malloc(sizeof(double)*m);
        mat_vec_mul(B, m, n, Vcol, tmp_m);

        // sigma = norm(B v)
        double sigma = vec_norm(tmp_m, m);
        if (sigma < 1e-12) {
            // remaining energy negligible
            free(tmp_m);
            break;
        }

        // u = (B v) / sigma
        for (int i = 0; i < m; ++i) Ucol[i] = tmp_m[i] / sigma;
        free(tmp_m);

        // A_out += sigma * u * v^T
        rank1_add(A_out, m, n, Ucol, Vcol, sigma);

        // B <- B - sigma * u * v^T
        rank1_subtract(B, m, n, Ucol, Vcol, sigma);
    }

 

    free(B);
    free(Ucol);
    free(Vcol);
}
