#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define STB_IMAGE_WRITE_IMPLEMENTATION
#include "../c_libs/stb_image_write.h"

int main(int argc, char *argv[]) {
    if (argc < 3) {
        printf("Usage: %s input.pgm output.jpg [quality=40]\n", argv[0]);
  
        return 1;
    }
    
    const char *input = argv[1];
    const char *output = argv[2];
    int quality = (argc > 3) ? atoi(argv[3]) : 40;
    
    // Open PGM file
    FILE *f = fopen(input, "rb");
    if (!f) {
        printf("Error: Cannot open %s\n", input);
        return 1;
    }
    
    // Read PGM 
    char identifier[3];
    int width, height, maxval;
    fscanf(f, "%2s %d %d %d", identifier, &width, &height, &maxval);
    fgetc(f); 
    
    printf("Converting %s (%dx%d) to %s\n", input, width, height, output);
    
    // Read grayscale data
    unsigned char *gray = malloc(width * height);
    fread(gray, 1, width * height, f);
    fclose(f);
    
    
   
    
    // Write JPG
    if (!stbi_write_jpg(output, width, height, 1, gray, quality)) {
        printf("Error: Failed to write JPG\n");
        free(gray);
        
        return 1;
    }
 
    free(gray);
    
    printf("Success: %s -> %s (quality: %d)\n", input, output, quality);
    return 0;
}