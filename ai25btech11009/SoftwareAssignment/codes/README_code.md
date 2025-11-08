The codes of this project were written and tested in VS code using MinGW gcc compiler in windows

This project implements image compression using Singular Value Decomposition (SVD) in C. 

The main program (main.c) loads grayscale PGM images, applies SVD to extract top-k singular values, 
and reconstructs the compressed images for different k values (5, 20, 50, 100).
 
The file imageread.c handles reading and writing PGM files, while svdcompress.c performs the core 
SVD computation, reconstruction, and Frobenius error calculation. 

All input and output images are stored in the figs folder. 
The program outputs reconstructed images like recon_<imageIndex>_<k>.pgm and prints corresponding 
errors in the terminal.the reconstructed images and their pgm files are stored in the figs folder.

the imageIndex for einstien,globe and grayscale images are 1,2 and 3 respectively

For Compilation in (MSYS2 MinGW64) type this command:
gcc -O2 -I c_libs c_main/main.c c_main/imageread.c c_main/svdcompress.c -lm -o svd_image.exe

Execution:
./svd_image.exe
