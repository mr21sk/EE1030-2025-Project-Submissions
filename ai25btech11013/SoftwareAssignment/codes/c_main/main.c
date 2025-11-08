#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>
#include "../c_libs/poweriteration.h"
#include "../c_libs/matops.h"
#include "../c_libs/pgmio.h"

int main(int argc, char *argv[]) {
    if (argc != 4) {
        printf("Usage: %s input.pgm output.pgm k\n", argv[0]);
        printf("Example: %s image.pgm compressed.pgm 50\n");
        return 1;
    }
    
    const char *input_filename = argv[1];
    const char *output_filename = argv[2];
    int k = atoi(argv[3]);
    
    if (k <= 0) {
        printf("Error: k must be positive\n");
        return 1;
    }
    // Read PGM image
    int width, height;
    unsigned char **img = read_pgm(input_filename, &width, &height);
    printf("Image loaded: %dx%d, compression rank: %d\n", width, height, k);
    
    double **A = alloc_matrix(height, width);
    for (int i = 0; i < height; i++) {
        for (int j = 0; j < width; j++) {
            A[i][j] = (double)img[i][j];
        }
    }
    
    double **U = alloc_matrix(height, k);
    double **S = alloc_matrix(k, k);
    double **V = alloc_matrix(width, k);
    
    // Perform power iteration
    printf("Running power iteration...\n");
    power_iteration(A, height, width, k, U, S, V, 8);
    printf("SVD completed.\n");
    
    // Reconstruct compressed image: A_k = U * S * V^T
    double **VT = alloc_matrix(k, width);
    transpose(V, VT, width, k);
    
    // Multiply S * V^T
    double **SVT = alloc_matrix(k, width);
    for (int i = 0; i < k; i++) {
        for (int j = 0; j < width; j++) {
            SVT[i][j] = S[i][i] * VT[i][j];
        }
    }
    
    // Multiply U * (S * V^T)
    double **Ak = alloc_matrix(height, width);
    matmul(U, SVT, Ak, height, k, width);
    
    // Convert back to unsigned char with normalization
    unsigned char **output_img = malloc(height * sizeof(unsigned char *));
    for (int i = 0; i < height; i++) {
        output_img[i] = malloc(width * sizeof(unsigned char));
        for (int j = 0; j < width; j++) {
            double value = Ak[i][j];
            if (value < 0.0) value = 0.0;
            if (value > 255.0) value = 255.0;
            output_img[i][j] = (unsigned char)(value + 0.5); 
        }
    }
    
    // Write output
    write_pgm(output_filename, output_img, width, height);
    printf("Compressed image written to: %s\n", output_filename);
    
    //compression ratio
    double original_size = height * width;
    double compressed_size = height * k + k + width * k; // U + S + V
    double ratio = original_size / compressed_size;
    printf("Compression ratio: %.2f:1\n", ratio);
    
    // Cleanup memory
    free_pgm_image(img, height);
    free_pgm_image(output_img, height);
    free_matrix(A, height);
    free_matrix(U, height);
    free_matrix(S, k);
    free_matrix(V, width);
    free_matrix(VT, k);
    free_matrix(SVT, k);
    free_matrix(Ak, height);
    
    return 0;
}