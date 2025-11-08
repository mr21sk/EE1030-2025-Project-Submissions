#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../c_libs/pgmio.h"

unsigned char **read_pgm(const char *filename, int *width, int *height) {
    FILE *file = fopen(filename, "rb");
    if (!file) {
        perror("Error opening file");
        exit(1);
    }
    
    char identifier[3];
    if (fscanf(file, "%2s", identifier) != 1) {
        fprintf(stderr, "Error reading identifier\n");
        fclose(file);
        exit(1);
    }
    
    if (strcmp(identifier, "P5") != 0) {
        fprintf(stderr, "Not a P5 PGM file\n");
        fclose(file);
        exit(1);
    }
    
    int maxval;
    if (fscanf(file, "%d %d %d", width, height, &maxval) != 3) {
        fprintf(stderr, "Error reading PGM header\n");
        fclose(file);
        exit(1);
    }
    
    // Skip single whitespace character after header
    fgetc(file);
    
    // Allocate image memory
    unsigned char **img = malloc(*height * sizeof(unsigned char *));
    for (int i = 0; i < *height; i++) {
        img[i] = malloc(*width * sizeof(unsigned char));
        if (fread(img[i], 1, *width, file) != (size_t)(*width)) {
            fprintf(stderr, "Error reading pixel data at row %d\n", i);
            fclose(file);
            exit(1);
        }
    }
    
    fclose(file);
    return img;
}

void write_pgm(const char *filename, unsigned char **img, int width, int height) {
    FILE *file = fopen(filename, "wb");
      if (!file) {
       perror("Error creating output file");
       exit(1);
    }
    
    fprintf(file, "P5\n%d %d\n255\n", width, height);
    for (int i = 0; i < height; i++) {
        if (fwrite(img[i], 1, width, file) != (size_t)width) {
            fprintf(stderr, "Error writing pixel data at row %d\n", i);
            fclose(file);
            exit(1);
        }
    }
    
    fclose(file);
}

void free_pgm_image(unsigned char **img, int height) {
    for (int i = 0; i < height; i++) {
        free(img[i]);
    }
    free(img);
}