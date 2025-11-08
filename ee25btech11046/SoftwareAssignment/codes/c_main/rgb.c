#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>
#define STB_IMAGE_IMPLEMENTATION
#include "../c_libs/stb_image.h"
#define STB_IMAGE_WRITE_IMPLEMENTATION
#include "../c_libs/stb_image_write.h"
int min(int a, int b) {
    return (a <= b) ? a : b;
}
void swapd(double *a, double *b) {
    double temp = *a;
    *a = *b;
    *b = temp;
}
double sign(double x) {
    if (x >= 0) return 1.0;
    else return -1.0;
}
static double pythagoras(double a, double b) {
    double abs_a, abs_b;
    abs_a = fabs(a);
    abs_b = fabs(b);
    return sqrt(abs_a * abs_a + abs_b * abs_b);
}
double vecnorm(double *v, int n) {
    double sum = 0;
    for (int i = 0; i < n; i++) {
        sum += v[i] * v[i];
    }
    return sqrt(sum);
}
void matvec(double *A, double *v, double *vec, int m, int n) {
    for (int i = 0; i < m; i++) {
        double prod = 0;
        for (int j = 0; j < n; j++) {
            prod += A[i * n + j] * v[j];
        }
        vec[i] = prod;
    }
}
void mattranvec(double *A, double *v, double *vec, int m, int n) {
    for (int j = 0; j < n; j++) {
        double prod = 0;
        for (int i = 0; i < m; i++) {
            prod += A[i * n + j] * v[i];
    }
    vec[j] = prod;
    }
}
void tridiagql(double *d, double *e, int n, double *z) {
    for (int i = 1; i < n; i++) e[i - 1] = e[i];
    e[n - 1] = 0.0;
    for (int l = 0; l < n; l++) {
        int iteration = 0;
        int m;
        do {
            for (m = l; m < n - 1; m++) {
                double dd = fabs(d[m]) + fabs(d[m + 1]);
                if ((double)(fabs(e[m]) + dd) == dd) break;
            }
            if (m != l) {
                if (iteration++ == 30) {
                    fprintf(stderr, "Error: tridiagql failed to converge.\n");
                    return;
                }
                double g = (d[l + 1] - d[l]) / (2.0 * e[l]);
                double r = pythagoras(g, 1.0);
                g = d[m] - d[l] + e[l] / (g + (g >= 0 ? r : -r));
                double s = 1.0, c = 1.0, p = 0.0;
                int i;
                for (i = m - 1; i >= l; i--) {
                    double f = s * e[i];
                    double b = c * e[i];
                    r = pythagoras(f, g);
                    e[i + 1] = r;
                    if (r == 0.0) {
                        d[i + 1] -= p;
                        e[m] = 0.0;
                        break;
                    }
                    s = f / r;
                    c = g / r;
                    g = d[i + 1] - p;
                    r = (d[i] - g) * s + 2.0 * c * b;
                    p = s * r;
                    d[i + 1] = g + p;
                    g = c * r - b;
                    for (int k = 0; k < n; k++) {
                        f = z[k * n + i + 1];
                        z[k * n + i + 1] = s * z[k * n + i] + c * f;
                        z[k * n + i] = c * z[k * n + i] - s * f;
                    }
                }
                if (r == 0.0 && i >= l) {
                    continue;
                }
                d[l] -= p;
                e[l] = g;
                e[m] = 0.0;
            }
        } while (m != l);
    }
}
void lanczos_svd(double *A, int m, int n, int k, double *U, double *sigma, double *V) {
    srand(12345);
    int num = min(k + 20, min(m, n));
    double lim = 1e-10;
    int iteration = 0;
    double *U_temp = (double *) malloc ((m * num) * sizeof(double));
    double *V_temp = (double *) malloc ((n * num) * sizeof(double));
    double *alphas = (double *) malloc (num * sizeof(double));
    double *betas = (double *) calloc (num, sizeof(double));
    double *u = (double *) malloc (m * sizeof(double));
    double *v = (double *) malloc (n * sizeof(double));
    double *u_buff = (double *) calloc (m, sizeof(double));
    for (int i = 0; i < n; i++) {
        v[i] = ((double)rand() / RAND_MAX) - 0.5;
    }
    double norm = vecnorm(v, n);
    for (int i = 0; i < n; i++) v[i] /= norm;
    for (int i = 0; i < n; i++) V_temp[i * num + 0] = v[i]; 
    double beta = 0.0;
    for (int j = 0; j < num; j++) {
        matvec(A, v, u, m, n); 
        for (int i = 0; i < m; i++) u[i] -= beta * u_buff[i];
        for (int i = 0; i < j; i++) {
            double projection = 0.0;
            for (int row = 0; row < m; row++) {
                projection += U_temp[row * num + i] * u[row];
            }
            for (int row = 0; row < m; row++) {
                u[row] -= projection * U_temp[row * num + i];
            }
        }
        double alpha = vecnorm(u, m);
        if (alpha < lim) {
            iteration = j;
            break;
        }
        for (int i = 0; i < m; i++) u[i] /= alpha;
        for (int i = 0; i < m; i++) U_temp[i * num + j] = u[i];
        alphas[j] = alpha;
        mattranvec(A, u, v, m, n); 
        for (int i = 0; i < n; i++) v[i] -= alpha * V_temp[i * num + j];
        for (int i = 0; i <= j; i++) {
            double projection = 0.0;
            for (int row = 0; row < n; row++) {
                projection += V_temp[row * num + i] * v[row];
            }
            for (int row = 0; row < n; row++) {
                v[row] -= projection * V_temp[row * num + i];
            }
        }
        beta = vecnorm(v, n);
        if (beta < lim) {
            iteration = j + 1;
            break;
        }
        if (j < num - 1) {
            for (int i = 0; i < n; i++) v[i] /= beta;
            for (int i = 0; i < n; i++) V_temp[i * num + j + 1] = v[i];
            betas[j + 1] = beta;
        }
        for (int i = 0; i < m; i++) u_buff[i] = u[i];
        iteration = j + 1;
    }
    double *T_diag = (double *) malloc (iteration * sizeof(double));
    double *T_offdiag = (double *) malloc (iteration * sizeof(double));
    for (int i = 0; i < iteration; i++) {
        T_diag[i] = alphas[i] * alphas[i] + betas[i] * betas[i];
        if (i < iteration - 1) {
            T_offdiag[i+1] = alphas[i] * betas[i + 1];
        }
    }
    T_offdiag[0] = 0.0;
    double *eigenvalues = T_diag;
    double *eigenvectors = (double *) malloc ((iteration * iteration) * sizeof(double));
    for (int i = 0; i < iteration; i++) {
        for (int j = 0; j < iteration; j++) {
            eigenvectors[i * iteration + j] = (i == j) ? 1.0 : 0.0;
        }
    }
    tridiagql(eigenvalues, T_offdiag, iteration, eigenvectors);
    for (int i = 0; i < iteration; i++) {
        int max_index = i;
        for (int j = i + 1; j < iteration; j++) {
            if (eigenvalues[j] > eigenvalues[max_index]) {
                max_index = j;
            }
        }
        swapd(&eigenvalues[i], &eigenvalues[max_index]);
        for (int p = 0; p < iteration; p++) {
            swapd(&eigenvectors[p * iteration + i], &eigenvectors[p * iteration + max_index]);
        }
    }
    for (int i = 0; i < k; i++) {
        if (i < iteration && eigenvalues[i] > 0) {
            sigma[i] = sqrt(eigenvalues[i]);
        } else {
            sigma[i] = 0.0;
        }
    }
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < k; j++) {
            double sum = 0.0;
            if (j < iteration) {
                for (int l = 0; l < iteration; l++) {
                    sum += V_temp[i * num + l] * eigenvectors[l * iteration + j];
                }
            }
            V[i * k + j] = sum;
        }
    }
    double *B = (double *) calloc ((iteration * iteration), sizeof(double));
    for (int j = 0; j < iteration; j++) {
        B[j * iteration + j] = alphas[j];
        if (j < iteration - 1) {
            B[j * iteration + (j + 1)] = betas[j + 1];
        }
    }
    double *W = (double *) calloc ((iteration * k), sizeof(double));
    for (int i = 0; i < iteration; i++) {
        for (int j = 0; j < k; j++) {
            if (j < iteration) {
                double sum = 0;
                for (int l = 0; l < iteration; l++) {
                    sum += B[i * iteration + l] * eigenvectors[l * iteration + j];
                }
                W[i * k + j] = sum;
            }
        }
    }
    for (int i = 0; i < iteration; i++) {
        for (int j = 0; j < k; j++) {
            if (sigma[j] > lim && j < iteration) {
                W[i * k + j] /= sigma[j];
            } else {
                W[i * k + j] = 0.0;
            }
        }
    }
    for (int i = 0; i < m; i++) {
        for (int j = 0; j < k; j++) {
            double sum = 0.0;
            for (int l = 0; l < iteration; l++) {
                sum += U_temp[i * num + l] * W[l * k + j];
            }
            U[i * k + j] = sum;
        }
    }
    free(U_temp);
    free(V_temp);
    free(alphas);
    free(betas);
    free(u);
    free(v);
    free(u_buff);
    free(T_diag);
    free(eigenvectors);
    free(T_offdiag);
    free(B);
    free(W);
}
double frobenius(double *A, double *B, int m, int n) {
    double sum = 0;
    for (int i = 0; i < m * n; i++) {
        sum += (A[i] - B[i]) * (A[i] - B[i]);
    }
    return sqrt(sum);
}
double frobnorm(double *A, int m, int n) {
    double sum = 0;
    for (int i = 0; i < m * n; i++) {
        sum += (A[i]) * (A[i]);
    }
    return sqrt(sum);
}
int main() {
    int width, height, channels;
    unsigned char *image_data = stbi_load("../../figs/panda/panda.jpg", &width, &height, &channels, 3);
    if (image_data == NULL) {
        fprintf(stderr, "ERROR: Failed to take in the image input. Check the file path.\n");
        return 1;
    }
    int k = 400; 
    int n = width;
    int m = height;
    if (k > min(m,n)) k = min(m,n);
    printf("Pixel dimensions of image loaded: %d x %d (k=%d)\n", n, m, k);
    double *R = (double *) malloc ((m * n) * sizeof(double));
    double *G = (double *) malloc ((m * n) * sizeof(double));
    double *B = (double *) malloc ((m * n) * sizeof(double));
    for (int y = 0; y < m; y++) {
        for (int x = 0; x < n; x++) {
            int index = y * n + x;
            R[index] = (double) image_data[index * 3];
            G[index] = (double) image_data[index * 3 + 1];
            B[index] = (double) image_data[index * 3 + 2];
        }
    }
    stbi_image_free(image_data);
    double *UR = (double *) malloc ((m * k) * sizeof(double));
    double *sigmaR = (double *) malloc (k * sizeof(double));
    double *VR = (double *) malloc ((n * k) * sizeof(double));
    printf("Starting Lanczos SVD calculation.\n");
    lanczos_svd(R, m, n, k, UR, sigmaR, VR);
    printf("SVD finished.\n");
    double *R_reconstructed = (double *) calloc ((m * n), sizeof(double));
    for (int i = 0; i < m; i++) {
        for (int j = 0; j < n; j++) {
            double sum = 0.0;
            for (int l = 0; l < k; l++) {
                sum += UR[i * k + l] * sigmaR[l] * VR[j * k + l];
            }
            R_reconstructed[i * n + j] = sum;
        }
    }
    printf("R channel has been reconstructed.\n");
    double *UG = (double *) malloc ((m * k) * sizeof(double));
    double *sigmaG = (double *) malloc (k * sizeof(double));
    double *VG = (double *) malloc ((n * k) * sizeof(double));
    printf("Starting Lanczos SVD calculation.\n");
    lanczos_svd(G, m, n, k, UG, sigmaG, VG);
    printf("SVD finished.\n");
    double *G_reconstructed = (double *) calloc ((m * n), sizeof(double));
    for (int i = 0; i < m; i++) {
        for (int j = 0; j < n; j++) {
            double sum = 0.0;
            for (int l = 0; l < k; l++) {
                sum += UG[i * k + l] * sigmaG[l] * VG[j * k + l];
            }
            G_reconstructed[i * n + j] = sum;
        }
    }
    printf("G channel has been reconstructed.\n");
    double *UB = (double *) malloc ((m * k) * sizeof(double));
    double *sigmaB = (double *) malloc (k * sizeof(double));
    double *VB = (double *) malloc ((n * k) * sizeof(double));
    printf("Starting Lanczos SVD calculation.\n");
    lanczos_svd(B, m, n, k, UB, sigmaB, VB);
    printf("SVD finished.\n");
    double *B_reconstructed = (double *) calloc ((m * n), sizeof(double));
    for (int i = 0; i < m; i++) {
        for (int j = 0; j < n; j++) {
            double sum = 0.0;
            for (int l = 0; l < k; l++) {
                sum += UB[i * k + l] * sigmaB[l] * VB[j * k + l];
            }
            B_reconstructed[i * n + j] = sum;
        }
    }
    printf("B channel has been reconstructed.\n");
    image_data = (unsigned char *) malloc ((m * n * 3) * sizeof(double)); 
    for (int y = 0; y < m; y++) {
        for (int x = 0; x < n; x++) {
            int index = y * n + x;
            double valueR = R_reconstructed[index];
            double valueG = G_reconstructed[index];
            double valueB = B_reconstructed[index];
            if (valueR > 255.0) valueR = 255.0;
            if (valueR < 0.0)   valueR = 0.0;
            if (valueG > 255.0) valueG = 255.0;
            if (valueG < 0.0)   valueG = 0.0;
            if (valueB > 255.0) valueB = 255.0;
            if (valueB < 0.0)   valueB = 0.0;
            image_data[index * 3] = (unsigned char) valueR;
            image_data[index * 3 + 1] = (unsigned char) valueG;
            image_data[index * 3 + 2] = (unsigned char) valueB;
        }
    }
    const char* filename = "../../figs/panda/output400.jpg";
    int quality = 50;
    if (!stbi_write_jpg(filename, width, height, 3, image_data, quality)) {
        fprintf(stderr, "Failed to write the image into given file: %s\n", filename);
    } else {
        printf("Image successfully written.\n");
    }
    printf("Error is %lf\n", (frobenius(R, R_reconstructed, m, n) / frobnorm(R, m, n) + frobenius(G, G_reconstructed, m, n) / frobnorm(G, m, n) + frobenius(B, B_reconstructed, m, n) / frobnorm(B, m, n)) / 3);
    free(image_data);
    free(R);
    free(R_reconstructed);
    free(UR);
    free(sigmaR);
    free(VR);
    free(G);
    free(G_reconstructed);
    free(UG);
    free(sigmaG);
    free(VG);
    free(B);
    free(B_reconstructed);
    free(UB);
    free(sigmaB);
    free(VB);
    return 0;
}
