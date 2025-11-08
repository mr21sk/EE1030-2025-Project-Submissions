#include <stdio.h>
#include <stdlib.h>
#include <math.h>

typedef struct {
    int width, height, maxval;
    int **data;
} PGMImage;

void free_image(PGMImage *img) {
    if (!img) return;
    for (int i = 0; i < img->height; i++) free(img->data[i]);
    free(img->data); free(img);
}

PGMImage *read_image(const char *filename) {
    FILE *f = fopen(filename, "rb");
    char magic[3]; int wd, ht, mv;
    fscanf(f, "%2s %d %d %d%*c", magic, &wd, &ht, &mv);
    unsigned char *buffer = malloc(wd * ht);
    fread(buffer, 1, wd * ht, f); fclose(f);

    PGMImage *img = malloc(sizeof(PGMImage));
    img->width = wd; img->height = ht; img->maxval = mv;
    img->data = malloc(ht * sizeof(int *));
    for (int i = 0, k = 0; i < ht; i++) {
        img->data[i] = malloc(wd * sizeof(int));
        for (int j = 0; j < wd; j++) img->data[i][j] = buffer[k++];
    }
    free(buffer);
    return img;
}

void write_image(const char *filename, const PGMImage *img) {
    FILE *f = fopen(filename, "wb");
    fprintf(f, "P5\n%d %d\n%d\n", img->width, img->height, img->maxval);
    unsigned char *buffer = malloc(img->width * img->height);
    int k = 0;
    for (int i = 0; i < img->height; i++)
        for (int j = 0; j < img->width; j++) {
            int v = img->data[i][j];
            buffer[k++] = (unsigned char)(v < 0 ? 0 : (v > img->maxval ? img->maxval : v));
        }
    fwrite(buffer, 1, k, f);
    free(buffer); fclose(f);
}

double frobenius_diff_pgm(const PGMImage *a, const PGMImage *b) {
    if (a->width != b->width || a->height != b->height) return -1.0;
    double sum = 0.0;
    for (int i = 0; i < a->height; i++)
        for (int j = 0; j < a->width; j++) {
            double d = a->data[i][j] - b->data[i][j];
            sum += d * d;
        }
    return sqrt(sum);
}

void normalize_vector(float *vec, int len) {
    double norm = 0.0;
    for (int i = 0; i < len; i++) norm += vec[i] * vec[i];
    norm = sqrt(norm > 1e-12 ? norm : len);
    for (int i = 0; i < len; i++) vec[i] /= norm;
}

void matrix_times_vector(const float *mat, const float *vec, float *result, int rows, int cols) {
    for (int i = 0; i < rows; i++) {
        float sum = 0.0f;
        for (int j = 0; j < cols; j++) sum += mat[i * cols + j] * vec[j];
        result[i] = sum;
    }
}

void transpose_matrix_times_vector(const float *mat, const float *vec, float *result, int rows, int cols) {
    for (int j = 0; j < cols; j++) {
        float sum = 0.0f;
        for (int i = 0; i < rows; i++) sum += mat[i * cols + j] * vec[i];
        result[j] = sum;
    }
}

void subtract_rank1(float *Af, float *Atf, const float *U, const float *V, float sigma, int comp, int ht, int wd) {
    for (int r = 0; r < ht; r++) {
        float uhat = U[comp * ht + r];
        for (int c = 0; c < wd; c++) {
            float d = sigma * uhat * V[comp * wd + c];
            Af[r * wd + c] -= d;
            Atf[c * ht + r] -= d;
        }
    }
}

void truncated_svd(const PGMImage *in, int k, PGMImage **out) {
    int ht = in->height, wd = in->width, total = ht * wd;
    int kk = (k > wd) ? wd : (k < 1 ? 1 : k);

    float *Af = malloc(total * sizeof(float));
    float *Atf = malloc(total * sizeof(float));
    for (int r = 0; r < ht; r++)
        for (int c = 0; c < wd; c++) {
            float val = in->data[r][c];
            Af[r * wd + c] = val;
            Atf[c * ht + r] = val;
        }

    float *U = malloc(ht * kk * sizeof(float));
    float *V = malloc(wd * kk * sizeof(float));
    float *S = malloc(kk * sizeof(float));
    float *v = malloc(wd * sizeof(float));
    float *u = malloc(ht * sizeof(float));
    float *Av = malloc(ht * sizeof(float));
    float *Atu = malloc(wd * sizeof(float));
    float *colmean = malloc(wd * sizeof(float));

    for (int c = 0; c < wd; c++) {
        double sum = 0.0;
        for (int r = 0; r < ht; r++) sum += Af[r * wd + c];
        colmean[c] = sum / ht;
    }

    for (int comp = 0; comp < kk; comp++) {
        for (int c = 0; c < wd; c++) v[c] = colmean[c] * (1.0f + 1e-6f * (comp + 1));
        normalize_vector(v, wd);

        for (int it = 0; it < 50; it++) {
            matrix_times_vector(Af, v, Av, ht, wd);
            normalize_vector(Av, ht);
            for (int r = 0; r < ht; r++) u[r] = Av[r];
            transpose_matrix_times_vector(Af, u, Atu, ht, wd);
            normalize_vector(Atu, wd);

            double diff = 0.0;
            for (int c = 0; c < wd; c++) {
                float newv = Atu[c];
                diff += (newv - v[c]) * (newv - v[c]);
                v[c] = newv;
            }
            if (diff < 1e-8) break;
        }

        matrix_times_vector(Af, v, Av, ht, wd);
        double sigma = 0.0;
        for (int r = 0; r < ht; r++) sigma += Av[r] * Av[r];
        sigma = sqrt(sigma);
        S[comp] = sigma;

        for (int r = 0; r < ht; r++) U[comp * ht + r] = (sigma > 0.0) ? Av[r] / sigma : 0.0f;
        for (int c = 0; c < wd; c++) V[comp * wd + c] = v[c];

        subtract_rank1(Af, Atf, U, V, sigma, comp, ht, wd);
    }

    PGMImage *img = malloc(sizeof(PGMImage));
    img->width = wd; img->height = ht; img->maxval = in->maxval;
    img->data = malloc(ht * sizeof(int *));
    for (int r = 0; r < ht; r++) {
        img->data[r] = malloc(wd * sizeof(int));
        for (int c = 0; c < wd; c++) {
            double val = 0.0;
            for (int comp = 0; comp < kk; comp++)
                val += S[comp] * U[comp * ht + r] * V[comp * wd + c];
            int iv = (int)(val + 0.5);
            img->data[r][c] = iv < 0 ? 0 : (iv > img->maxval ? img->maxval : iv);
        }
    }

    free(Af); free(Atf); free(U); free(V); free(S);
    free(v); free(u); free(Av); free(Atu); free(colmean);
    *out = img;
}

int main(void) {
    char inputName[512], outputName[512]; int k;
    printf("Input file name: "); scanf("%511s", inputName);
    printf("SVD k value: "); scanf("%d", &k);
    printf("Output file name: "); scanf("%511s", outputName);

    PGMImage *in = read_image(inputName);
    PGMImage *out = NULL;
    truncated_svd(in, k, &out); write_image(outputName, out);
    printf("Frobenius Norm: %.4f\n", frobenius_diff_pgm(in, out));

    free_image(in);
    free_image(out);
    return 0;
}
