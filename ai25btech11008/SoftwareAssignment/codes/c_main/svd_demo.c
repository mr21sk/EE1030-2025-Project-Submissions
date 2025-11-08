#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <time.h>
#include <jpeglib.h>
#include "matrix_svd.h"

// Filename without folders/extensions
void file(const char *path, char *out) {
    const char *s = strrchr(path, '/');
    const char *b = strrchr(path, '\\');
    const char *start = s ? s + 1 : (b ? b + 1 : path);
    strcpy(out, start);
    char *dot = strrchr(out, '.');
    if (dot) *dot = 0;
}

//Creating folder
void folder(const char *name) {
#ifdef _WIN32
    char cmd[128];
    sprintf(cmd, "mkdir \"%s\" >nul 2>nul", name);
#else
    char cmd[128];
    sprintf(cmd, "mkdir -p \"%s\"", name);
#endif
    system(cmd);
}

// load image and convert to gray
int load_jpg_gray(const char *file, double **arr, int *w, int *h) {
    struct jpeg_decompress_struct cinfo;
    struct jpeg_error_mgr jerr;
    FILE *f = fopen(file, "rb");
    if (!f) return 0;

    cinfo.err = jpeg_std_error(&jerr);
    jpeg_create_decompress(&cinfo);
    jpeg_stdio_src(&cinfo, f);
    jpeg_read_header(&cinfo, TRUE);
    jpeg_start_decompress(&cinfo);

    *w = cinfo.output_width;
    *h = cinfo.output_height;
    int ch = cinfo.output_components;
    int stride = (*w) * ch;

    unsigned char *row = malloc(stride);
    *arr = malloc((*w) * (*h) * sizeof(double));
    if (!row || !(*arr)) { fclose(f); return 0; }

    for (int y = 0; y < *h; y++) {
        jpeg_read_scanlines(&cinfo, &row, 1);
        for (int x = 0; x < *w; x++) {
            if (ch == 3) {
                int j = 3 * x;
                (*arr)[y * (*w) + x] =
                    0.299 * row[j] + 0.587 * row[j + 1] + 0.114 * row[j + 2];
            } else {
                (*arr)[y * (*w) + x] = row[x];
            }
        }
    }

    jpeg_finish_decompress(&cinfo);
    jpeg_destroy_decompress(&cinfo);
    fclose(f);
    free(row);
    return 1;
}

// write gray jpeg
int save_jpg_gray(const char *file, double *arr, int w, int h, int q) {
    struct jpeg_compress_struct cinfo;
    struct jpeg_error_mgr jerr;
    FILE *f = fopen(file, "wb");
    if (!f) return 0;

    cinfo.err = jpeg_std_error(&jerr);
    jpeg_create_compress(&cinfo);
    jpeg_stdio_dest(&cinfo, f);

    cinfo.image_width = w;
    cinfo.image_height = h;
    cinfo.input_components = 1;
    cinfo.in_color_space = JCS_GRAYSCALE;
    jpeg_set_defaults(&cinfo);
    jpeg_set_quality(&cinfo, q, TRUE);
    jpeg_start_compress(&cinfo, TRUE);

    unsigned char *row = malloc(w);
    if (!row) { fclose(f); return 0; }

    while (cinfo.next_scanline < cinfo.image_height) {
        int y = cinfo.next_scanline;
        for (int x = 0; x < w; x++) {
            double v = arr[y * w + x];
            if (v < 0) v = 0;
            if (v > 255) v = 255;
            row[x] = (unsigned char)(v + 0.5);
        }
        jpeg_write_scanlines(&cinfo, &row, 1);
    }

    jpeg_finish_compress(&cinfo);
    jpeg_destroy_compress(&cinfo);
    fclose(f);
    free(row);
    return 1;
}

// main code
int main(void) {
    const char *imgs[] = {
        "../figs/originals/einstein.jpg",
        "../figs/originals/grayscale.jpg",
        "../figs/originals/globe.jpg"
    };
    int n_imgs = sizeof(imgs) / sizeof(imgs[0]);

    int ks[] = {5, 10, 20, 50, 100, 200};
    int n_k = sizeof(ks) / sizeof(ks[0]);

    printf("SVD compression test\n");

    for (int k_i = 0; k_i < n_k; k_i++) {
        int k = ks[k_i];
        char dir[64];
        sprintf(dir, "../figs/recon_k%d", k);
        folder(dir);
        printf("\n-- rank %d --\n", k);

        for (int i = 0; i < n_imgs; i++) {
            const char *fname = imgs[i];
            int w = 0, h = 0;
            double *A = NULL, *B = NULL;
            char base[64];
            file(fname, base);

            printf("img: %s ", base);
            fflush(stdout);

            if (!load_jpg_gray(fname, &A, &w, &h)) {
                printf("can't read!\n");
                continue;
            }

            B = malloc(w * h * sizeof(double));
            if (!B) { free(A); continue; }

            clock_t t0 = clock();
            rank_reduce(A, h, w, k, B);
            double t = (clock() - t0) / (double)CLOCKS_PER_SEC;

            double err = 0;
            for (int j = 0; j < w * h; j++) {
                double d = A[j] - B[j];
                err += d * d;
            }
            err = sqrt(err / (w * h));
            printf("Completed (err=%.2f, %.2fs)\n", err, t);

            char outname[128];
            sprintf(outname, "%s/%s_k%d.jpg", dir, base, k);
            if (!save_jpg_gray(outname, B, w, h, 95))
                printf("save failed :(\n");

            free(A);
            free(B);
        }
    }

    printf("\nDone\n");
    return 0;
}