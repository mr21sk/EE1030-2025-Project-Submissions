# Image Compression using SVD

This is my **Matrix Theory** project where I implemented **image compression using the Singular Value Decomposition (SVD)** method in Python.



## Project Overview

An image can be represented as a large matrix made up of numbers, where each number corresponds to a pixel intensity.
Using **Singular Value Decomposition (SVD)**, this matrix can be broken into three components:



Here:
- **U** and **V** contain information about the structure of the image.
- **Σ (Sigma)** contains singular values that represent the strength or importance of those structures.

By keeping only the **top k singular values**, we can rebuild an approximate version of the original image. 
This process reduces the size of the image while keeping it **visually almost identical** — which is the essence of **image compression**.

The project also calculates the **Frobenius norm error**, which shows how close the reconstructed image is to the original.



## Features

- Computes **Singular Value Decomposition** manually 
- Performs **image reconstruction** using top k singular values 
- Calculates **reconstruction error (Frobenius norm)** 
- Displays **compressed image outputs** 
- Supports both grayscale and color images 
- Saves **comparison plots and reports**



## Mathematical Concepts Used

- **Power Iteration method** – to find the dominant eigenvalues 
- **Gram-Schmidt process** – to orthogonalize eigenvectors 
- **Deflation technique** – to compute multiple eigenvectors sequentially 
- **Matrix reconstruction** – using truncated SVD (top k singular values)



## How It Works

1. The image is read and converted into a **grayscale matrix (A)**. 
2. Compute **B = Aᵀ × A**. 
3. Use the **Power Iteration method** to find the top 'k' eigenvalues and eigenvectors of B. 
4. Calculate the singular values using **σ = √λ**. 
5. Compute **U = (A × V) / σ**.
6. Rebuild the image using only the top 'k' singular values. 
7. Display the final **compressed image**. 
8. Measure the difference between the original and reconstructed image using the **Frobenius norm**.



## How to Run

1. Open the project folder in **Ubuntu** or **Termux**. 
2. Run the code using the command:

   
   "python3 main.py"

