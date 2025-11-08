#include <stdio.h>
#include <stdlib.h>

#define STB_IMAGE_IMPLEMENTATION
#include "../c_libs/stb_image.h"

int main(int argc, char *argv[]) {
    // Get input from command line
    if (argc != 3) {
        printf("Usage: %s input.jpg output.pgm\n", argv[0]);
        return 1;
    }
    
    char *input_jpg = argv[1];   // Your file
    char *output_pgm = argv[2];  // PGM output
    
    // Step 2: STB Image reads the file 
    int width, height, channels;
    unsigned char *image_data = stbi_load(input_jpg, &width, &height, &channels, 0);
    
    if (!image_data) {
        printf("Error: couldnot load %s\n", input_jpg);
        return 1;
    }
    
    printf("STBI loaded: %s -> %dx%d pixels, %d channels\n",input_jpg, width, height, channels);
    
    // Step 3: Process image 
    unsigned char *gray_data = malloc(width * height);
    for (int i = 0; i < width * height; i++) {
        if (channels == 1) {
            gray_data[i] = image_data[i];  // Already grayscale
        } 
    }
    
    // Step 4: Write PGM output
    FILE *f = fopen(output_pgm, "wb");
    fprintf(f, "P5\n%d %d\n255\n", width, height);
    fwrite(gray_data, 1, width * height, f);
    fclose(f);

    stbi_image_free(image_data);
    free(gray_data);
    
    printf("Output: %s (grayscale PGM)\n", output_pgm);
    return 0;
}










