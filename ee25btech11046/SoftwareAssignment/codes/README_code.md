# SVD Image Compression in C
A pure C implementation of image compression using Truncated Singular Value Decomposition (SVD), based on a stabilized Lanczos bidiagonalization algorithm.
The program greyscale.c is meant for compression of Greyscale Images and the rgb.c is meant for RGB or coloured images.

## Prerequisites
* A C compiler (e.g., 'gcc' or 'clang')
* The C standard math library ('math.h')
* The relative path of the header files 'stb_image.h' and 'stb_image_write.h' must be must be set properly in the '.c' file being used for compression.
* The relative path to input and output image must be set properly and k value can be changed as per user wishes, till user gets their desired quality and compression.

## Compilation
* Open your terminal and compile the program using 'gcc'. The command for compilation using terminal is
'''bash
gcc greyscale.c -o filename -lm
'''
* The filename of executable file can be set as per user's wishes. The command for execution via terminal is
'''bash
./filename
'''
