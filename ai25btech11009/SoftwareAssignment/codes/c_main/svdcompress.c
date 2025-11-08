#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// basic matrix alloc/free helpers
double **creatematrix(int r, int c) {
    double **M = (double **) malloc(r * sizeof(double *));
    if (!M) return NULL;
    for (int i = 0; i < r; ++i)
        M[i] = (double *) calloc(c, sizeof(double));
    return M;
}

void freematrix(double **M, int r) {
    if (!M) return;
    for (int i = 0; i < r; ++i)
        free(M[i]);
    free(M);
}

// transpose of m x n
double **transpose(double **A, int m, int n) {
    double **T = creatematrix(n, m);
    for (int i = 0; i < m; ++i)
        for (int j = 0; j < n; ++j)
            T[j][i] = A[i][j];
    return T;
}

// multiply (m x p) * (p x n)
double **matmul(double **A, double **B, int m, int p, int n) {
    double **C = creatematrix(m, n);
    for (int i = 0; i < m; ++i) {
        for (int k = 0; k < p; ++k) {
            double val = A[i][k];
            for (int j = 0; j < n; ++j)
                C[i][j] += val * B[k][j];
        }
    }
    return C;
}

// matrix-vector multiply (n x n)
void matvec(double **M, double *x, double *y, int n) {
    for (int i = 0; i < n; ++i) {
        double sum = 0.0;
        for (int j = 0; j < n; ++j)
            sum += M[i][j] * x[j];
        y[i] = sum;
    }
}

double dot(const double *a, const double *b, int n) {
    double s = 0.0;
    for (int i = 0; i < n; ++i)
        s += a[i] * b[i];
    return s;
}

// normalizes a vector and returns its norm
double normalizeinplace(double *v, int n) {
    double sum = 0.0;
    for (int i = 0; i < n; ++i)
        sum += v[i] * v[i];
    double norm = sqrt(sum);
    if (norm < 1e-12) norm = 1e-12;
    for (int i = 0; i < n; ++i)
        v[i] /= norm;
    return norm;
}

// Power iteration for top eigenpair
void poweriteration(double **M, int n, double *eigvec, double *eigval,
                    int maxiters, double tol)
{
    for (int i = 0; i < n; ++i)
        eigvec[i] = ((rand() / (double) RAND_MAX) - 0.5);

    normalizeinplace(eigvec, n);

    double *y = malloc(n * sizeof(double));
    double prevlambda = 0.0;

    for (int it = 0; it < maxiters; ++it) {
        matvec(M, eigvec, y, n);
        normalizeinplace(y, n);

        double *Mv = malloc(n * sizeof(double));
        matvec(M, y, Mv, n);

        double lambda = dot(y, Mv, n) / (dot(y, y, n) + 1e-16);
        free(Mv);

        if (fabs(lambda - prevlambda) < tol) {
            for (int i = 0; i < n; ++i)
                eigvec[i] = y[i];
            *eigval = lambda;
            break;
        }

        prevlambda = lambda;
        for (int i = 0; i < n; ++i)
            eigvec[i] = y[i];

        if (it == maxiters - 1) {
            double *Mv2 = malloc(n * sizeof(double));
            matvec(M, eigvec, Mv2, n);
            *eigval = dot(eigvec, Mv2, n) / (dot(eigvec, eigvec, n) + 1e-16);
            free(Mv2);
        }
    }

    free(y);
}

// Deflation to remove previous component
void deflate(double **M, double *v, double lambda, int n) {
    for (int i = 0; i < n; ++i)
        for (int j = 0; j < n; ++j)
            M[i][j] -= lambda * v[i] * v[j];
}

// SVD via power iteration + deflation
double **svdrct(double **A, int m, int n, int k) {
    if (k <= 0) return NULL;
    if (k > n) k = n;
    if (k > m) k = (m < n ? m : n);

    srand(1); // deterministic

    double **At = transpose(A, m, n);
    double **AtA = matmul(At, A, n, m, n);

    double **M = creatematrix(n, n);
    for (int i = 0; i < n; ++i)
        for (int j = 0; j < n; ++j)
            M[i][j] = AtA[i][j];

    double **V = creatematrix(n, k);
    double *sigma = calloc(k, sizeof(double));
    double *eigvec = malloc(n * sizeof(double));

    for (int r = 0; r < k; ++r) {
        double eigval = 0.0;
        poweriteration(M, n, eigvec, &eigval, 1000, 1e-6);
        normalizeinplace(eigvec, n);

        for (int i = 0; i < n; ++i)
            V[i][r] = eigvec[i];

        if (eigval < 0.0) eigval = 0.0;
        sigma[r] = sqrt(eigval);

        deflate(M, eigvec, eigval, n);
    }

    free(eigvec);

    double **Utemp = matmul(A, V, m, n, k);
    double **U = creatematrix(m, k);

    for (int j = 0; j < k; ++j) {
        double s = sigma[j];
        if (s < 1e-12) {
            for (int i = 0; i < m; ++i)
                U[i][j] = 0.0;
        } else {
            for (int i = 0; i < m; ++i)
                U[i][j] = Utemp[i][j] / s;
        }
    }

    double **Ak = creatematrix(m, n);

    for (int r = 0; r < k; ++r) {
        double s = sigma[r];
        for (int i = 0; i < m; ++i) {
            double uir = U[i][r];
            if (uir == 0.0) continue;
            for (int j = 0; j < n; ++j) {
                double vrj = V[j][r];
                Ak[i][j] += s * uir * vrj;
            }
        }
    }

    // freeing memory
    freematrix(At, n);
    freematrix(AtA, n);
    freematrix(M, n);
    freematrix(V, n);
    freematrix(Utemp, m);
    freematrix(U, m);
    free(sigma);

    return Ak;
}
