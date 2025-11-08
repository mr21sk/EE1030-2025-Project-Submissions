#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// function declarations (defined different C files)
double **pgmread(const char *path, int *rows, int *cols);
int pgmwrite(const char *path, double **A, int rows, int cols);
double **svdrct(double **A, int m, int n, int k);

// calculates Frobenius error between two matrices A and B
double froberror(double **A, double **B, int m, int n) {
    double sum = 0;
    for (int i = 0; i < m; i++)
        for (int j = 0; j < n; j++)
            sum += (A[i][j] - B[i][j]) * (A[i][j] - B[i][j]);
    return sqrt(sum);
}

// frees memory used by a matrix
void freematrix(double **A, int m) {
    for (int i = 0; i < m; i++) 
        free(A[i]);
    free(A);
}

int main() {
    // input image file paths
    const char *images[] = {
        "../figs/einstein.pgm",
        "../figs/globe.pgm",
        "../figs/greyscale.pgm"
    };

    // values of k for different rank approximations
    const int ks[] = {5, 20, 50, 100};

    // loop over all 3 images
    for (int i = 0; i < 3; i++) {
        int m, n;
        double **A = pgmread(images[i], &m, &n);  // read image into 2D array

        // loop for different k values
        for (int j = 0; j < 4; j++) {
            int k = ks[j];
            double **Ak = svd_rct(A, m, n, k);    // low-rank reconstruction

            double err = froberror(A, Ak, m, n);  // compute reconstruction error

            char outname[100];
            sprintf(outname, "../figs/recon_%d_%d.pgm", i + 1, k); // output filename

            pgmwrite(outname, Ak, m, n);           // save reconstructed image
            printf("k=%d -> %s | Error=%.4f\n", k, outname, err);

            freematrix(Ak, m);                     // free the temporary matrix
        }

        freematrix(A, m); // free the original image matrix
    }

    printf("\nReconstructed images saved in ../figs/...\n");
    return 0;
}
