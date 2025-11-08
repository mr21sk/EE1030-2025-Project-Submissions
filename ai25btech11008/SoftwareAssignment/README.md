How to Compile and Run the Code in VS Code

This project was developed and tested using Visual Studio Code (VS Code) with the MinGW GCC compiler on Windows.

Steps to Compile and Run:

1.Open the codes/ folder of SoftwareAssignment inside VS Code.

2.Compile the program using the following command:

gcc -std=c99 svd_demo.c matrix_svd.c -o svd_demo.exe -I"C:\libs\jpeg\include" -L"C:\libs\jpeg\lib" -ljpeg -lm

-lm links the math library.

-ljpeg links the JPEG library used for reading and writing images.

After successful compilation, an executable file named svd_demo.exe will be created.

3.Run the program by typing:

svd_demo.exe

The program will automatically process all grayscale images located in the figs/originals/ folder.
Reconstructed images for different rank values of k will be saved in folders like reconstructed_k5/, reconstructed_k10/, etc.
