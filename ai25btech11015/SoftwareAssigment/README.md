# Overview of project 
This repository demonstrates image compression via truncated SVD with two implementations: a performance-oriented C version and a reference NumPy Python version. It supports grayscale and per-channel RGB compression, saves reconstructed images and diagnostic plots to the figs folder, and includes simple build/run instructions in c_main and python_driver.


# To RUN CODE :
## For Complete C Implementation :
- open terminal in the current folder (codes)
- cd c_main
- Compile C code : gcc -O3 main.c libsvd.c -o svd_compress -lm
- Run C code :
   svd_compress.exe einstein.jpg   (for black and white)
   svd_compress.exe flower.jpg 1 (for rgb)
- saved in figs folder

## For pure numpy implementation (to compare with C) :
- open terminal in the current folder (codes)
- cd python_driver
- python3 numpy_svd.py
- input : enter the image name (with exteinsion)
- input : enter RGB for colored else BW for nothing
- saved in figs folder


## For Visualizing singular values :
- open terminal in the current folder (codes)
- cd python_driver
- python3 visualize_sing_val.py
- Input : enter image name (with extension) or leave it for einstein.jpg
- saved in figs folder