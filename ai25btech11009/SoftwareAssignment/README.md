IMAGE COMPRESSION USING SVD.


This project shows image compression using the Singular Value Decomposition (SVD) method. Each grayscale image is represented as a matrix and decomposed into three parts: U, Sigma, and V. By keeping only the top k singular values, the image can be reconstructed with reduced information, giving a good balance between compression and quality. The project does this process completely in C under Option B.

The main program (main.c) reads PGM images from the figs folder, performs truncated SVD for k values of 5, 20, 50, and 100, and saves the reconstructed images back to the same folder. 

The file imageread.c handles reading and writing of PGM images, and svdcompress.c performs the core SVD computation, reconstruction, and Frobenius error calculation.

 The output images are named according to their rank, such as recon_1_5.pgm or recon_2_100.pgm. The corresponding Frobenius errors are printed in the terminal.

The project folder is organized with all C files in the codes folder, which contains the subfolder: c_main for source files. The figs folder stores both the input and reconstructed images. The report.pdf file contains all explanations, tables, and results related to the project.

To compile the project using MSYS2 MinGW64, open the terminal inside the codes folder and run the command

gcc -O2 -I c_libs c_main/main.c c_main/imageread.c c_main/svdcompress.c -lm -o svd_image.exe
After successful compilation, execute the program using