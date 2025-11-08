#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>

// reads the next integer value from a pgm file (used by pgmread)
int readnextint(FILE *fp, int *out) {
    int c;

    // skip empty spaces or newlines
    do {
        c = fgetc(fp);
        if (c == EOF) return 0;
    } while (isspace(c));

    // skip comments (lines starting with '#')
    while (c == '#') {
        while (c != '\n' && c != EOF)
            c = fgetc(fp);
        do {
            c = fgetc(fp);
            if (c == EOF) return 0;
        } while (isspace(c));
    }

    int sign = 1;
    if (c == '-') { // handle negative sign
        sign = -1;
        c = fgetc(fp);
    }

    if (!isdigit(c))
        return 0;

    long val = 0;
    while (isdigit(c)) {
        val = val * 10 + (c - '0');
        c = fgetc(fp);
    }

    *out = (int)(sign * val);
    return 1;
}

// reads a .pgm (P2 format) image and loads pixel values into a 2D double array
double **pgmread(const char *path, int *rows, int *cols) {
    FILE *fp = fopen(path, "r");
    if (!fp) {
        fprintf(stderr, "could not open file: %s\n", path);
        return NULL;
    }

    // check the PGM header tag (should start with P2)
    char tag[3];
    if (fscanf(fp, "%2s", tag) != 1 || tag[0] != 'P' || tag[1] != '2') {
        fprintf(stderr, "invalid or missing P2 tag\n");
        fclose(fp);
        return NULL;
    }

    // read width, height, and max gray value
    int w = 0, h = 0, maxv = 0;
    if (!readnextint(fp, &w) || !readnextint(fp, &h) || !readnextint(fp, &maxv)) {
        fprintf(stderr, "error reading header values\n");
        fclose(fp);
        return NULL;
    }

    // basic validation
    if (w <= 0 || h <= 0) {
        fprintf(stderr, "bad dimensions %d x %d\n", w, h);
        fclose(fp);
        return NULL;
    }

    if (maxv <= 0) maxv = 255; // default to 255 just in case

    // allocate 2D array for the image
    double **A = malloc(h * sizeof(double*));
    if (!A) {
        fprintf(stderr, "alloc fail\n");
        fclose(fp);
        return NULL;
    }

    for (int i = 0; i < h; ++i) {
        A[i] = malloc(w * sizeof(double));
        if (!A[i]) {
            fprintf(stderr, "alloc fail (row %d)\n", i);
            while (--i >= 0) free(A[i]);
            free(A);
            fclose(fp);
            return NULL;
        }
    }

    // reading pixel values one by one
    for (int i = 0; i < h; ++i) {
        for (int j = 0; j < w; ++j) {
            int pix;
            if (!readnextint(fp, &pix))
                pix = 0; // default if something goes wrong
            if (pix < 0) pix = 0;
            else if (pix > maxv) pix = maxv;
            A[i][j] = (double)pix; // store as double for later math
        }
    }

    fclose(fp);
    *rows = h;
    *cols = w;
    return A;
}

// writes a matrix back into .pgm format (used for saving reconstructed images)
int pgmwrite(const char *path, double **A, int rows, int cols) {
    FILE *fp = fopen(path, "w");
    if (!fp) {
        fprintf(stderr, "error writing file: %s\n", path);
        return 1;
    }

    // standard pgm header
    fprintf(fp, "P2\n%d %d\n255\n", cols, rows);

    // write pixel values, bound to [0,255]
    for (int r = 0; r < rows; ++r) {
        for (int c = 0; c < cols; ++c) {
            int val = (int)(A[r][c] + 0.5); // rounding
            if (val < 0) val = 0;
            else if (val > 255) val = 255;
            fprintf(fp, "%d ", val);
        }
        fputc('\n', fp);
    }

    fclose(fp);
    return 0;
}
