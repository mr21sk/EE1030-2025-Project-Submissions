
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <time.h>

#define STB_IMAGE_IMPLEMENTATION
#include "../c_libs/stb_image.h"

#define STB_IMAGE_WRITE_IMPLEMENTATION
#include "../c_libs/stb_image_write.h"

// defning function from libsvd.c
extern void svd_truncated(const double* A_in, int m, int n, int k, double* A_out);


double* image_to_double_array(unsigned char* img_data, int width, int height, int channels, int channel_idx) {
    int size = width * height;
    double* arr = (double*)malloc(sizeof(double) * size);
    
    if (arr == NULL) {
        fprintf(stderr, "Memory allocation failed!\n");
        return NULL;
    }
    
    // extacting single channel from image data
    for (int i = 0; i < height; i++) {
        for (int j = 0; j < width; j++) {
            int pixel_idx = (i * width + j) * channels + channel_idx;
            int out_idx = i * width + j;
            arr[out_idx] = (double)img_data[pixel_idx];
        }
    }
    
    return arr;
}

void double_array_to_image(double* arr, unsigned char* img_data, int width, int height, int channels, int channel_idx) {
    for (int i = 0; i < height; i++) {
        for (int j = 0; j < width; j++) {
            int out_idx = i * width + j;
            int pixel_idx = (i * width + j) * channels + channel_idx;
            
            
            double val = arr[out_idx];
            if (val < 0.0) val = 0.0;
            if (val > 255.0) val = 255.0;
            
            img_data[pixel_idx] = (unsigned char)val;
        }
    }
}


double frobenius_error(const double* A, const double* B, int size) {
    double sum = 0.0;
    for (int i = 0; i < size; i++) {
        sum += (A[i] - B[i]) * (A[i] - B[i]);
    }
    return sqrt(sum);
}

// Process a single channel or grayscale image
void process_image_channel(const char* input_filename, int k_values[], int num_k, int is_rgb) {
    int width, height, channels;
    
    // Load image - force channels based on is_rgb
    int desired_channels = is_rgb ? 3 : 1;
    unsigned char* img_data = stbi_load(input_filename, &width, &height, &channels, desired_channels);
    
    if (img_data == NULL) {
        fprintf(stderr, "Error loading image: %s\n", input_filename);
        return;
    }
    
    printf("Loaded image: %s\n", input_filename);
    printf("Original channels: %d, Using: %d\n", channels, desired_channels);
    printf("Dimensions: %d x %d\n", width, height);
    
    channels = desired_channels;
    
    // Allocate output image 
    unsigned char* output_img = (unsigned char*)malloc(width * height * channels);
    memcpy(output_img, img_data, width * height * channels);
    
    // Process each k value
    for (int k_idx = 0; k_idx < num_k; k_idx++) {
        int k = k_values[k_idx];
        printf("\nProcessing k=%d...\n", k);
        
        // Start timing
        clock_t start_time = clock();
        
        double total_error = 0.0;
        
        // Process each channel
        for (int ch = 0; ch < desired_channels; ch++) {
            // Convert image channel to double array
            double* input_array = image_to_double_array(img_data, width, height, channels, ch);
            if (input_array == NULL) {
                stbi_image_free(img_data);
                free(output_img);
                return;
            }
            
            // Allocate output array
            double* output_array = (double*)malloc(sizeof(double) * width * height);
            if (output_array == NULL) {
                fprintf(stderr, "Memory allocation failed!\n");
                free(input_array);
                stbi_image_free(img_data);
                free(output_img);
                return;
            }
            
            // call libsvd.c code
            svd_truncated(input_array, height, width, k, output_array);
            
            
            double error = frobenius_error(input_array, output_array, width * height);
            total_error += error;
            
            // Convert back to image
            double_array_to_image(output_array, output_img, width, height, channels, ch);
            
            free(input_array);
            free(output_array);
        }
        
        // End timing
        clock_t end_time = clock();
        double runtime = (double)(end_time - start_time) / CLOCKS_PER_SEC;
        
        // Average error across channels
        double avg_error = total_error / desired_channels;
        printf("k=%d, Frobenius error = %.4f, Runtime = %.4f s\n", k, avg_error, runtime);
        
        // Save output image
        char output_filename[256];
        snprintf(output_filename, sizeof(output_filename), "%s_k%d.png", input_filename, k);
        
        if (stbi_write_png(output_filename, width, height, channels, output_img, width * channels)) {
            printf("Saved: %s\n", output_filename);
        } else {
            fprintf(stderr, "Error saving image: %s\n", output_filename);
        }
    }
    
    
    stbi_image_free(img_data);
    free(output_img);
}

int main(int argc ,char* argv[]) {
    
    // input file path
    char input_file[100];
    snprintf(input_file, sizeof(input_file), "../../figs/%s", argv[1]);
    
    // Determine RGB or grayscale (default: grayscale)
    int is_rgb = atoi(argv[2]);
    
    // K values to test
    int k_values[] = {5, 10, 20, 50};
    int num_k = 4;

    printf("\t\tSVD Image Compression \n");
    printf("Input: %s\n", input_file);
    printf("Mode: %s\n", is_rgb ? "RGB" : "Grayscale");
    printf("K values: ");
    for (int i = 0; i < num_k; i++) {
        printf("%d ", k_values[i]);
    }
    printf("\n\n");
    
    // Process the image
    process_image_channel(input_file, k_values, num_k, is_rgb);
    
    printf("\nDone !\n");
    return 0;
}
