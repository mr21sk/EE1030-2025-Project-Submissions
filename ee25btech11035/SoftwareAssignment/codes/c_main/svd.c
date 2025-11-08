#include<stdio.h>
#include<math.h>
#include<stdlib.h>
#include<string.h>

#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"
#define STB_IMAGE_WRITE_IMPLEMENTATION
#include "stb_image_write.h"

// The tolerance value for a double
#define tol 1.0e-10

// The value of PI
#define PI 3.14159265358979323846

// we will check if we need a function for creating matrix afterwards.
double* create(int rows, int cols){
    // Function to dynamically allot memory to a matrix
    double* A = (double*)malloc(rows * cols * sizeof(double));
    return A;
}
// access is like n*i + j for [i][j] element in a [m][n] matrix

double* mult(double* A, double* B, int m, int n, int p){
    // Function for multiplication of matrices
    // It creates and returns a pointer such that C = AB (matrix)
    double* C = create(m, p);
    for(int i=0; i<m; i++){
        for(int j=0; j<p; j++){
            *(C+p*i+j) = 0;
        }
    }
    for(int i=0; i<m; i++){
        for(int j=0; j<p; j++){
            for(int k=0; k<n; k++){
                *(C+p*i+j) += *(A+n*i+k) * *(B+p*k+j);
            }
        }
    }
    return C;
}

int isdiag(double* A, int n){
    for(int i=0; i<n; i++){
        for(int j=0; j<n; j++){
            if(i == j){
                continue;
            }
            if(fabs(*(A+n*i+j)) > tol){
                return 0;
            }
        }
    }
    return 1;
}

double* transpose(double* A, int m, int n){
    double* A_t = create(n, m);

    for(int i=0; i<m; i++){
        for(int j=0; j<n; j++){
            *(A_t+m*j+i) = *(A+n*i+j);
        }
    }

    return A_t;
}

double frobnorm(double* A, int rows, int cols){
    // This function is for computing the frobenius norm
    double norm = 0;
    for(int i=0; i<rows; i++){
        for(int j=0; j<cols; j++){
            norm += pow(*(A+cols*i+j), 2);
        }
    }
    return sqrt(norm);
}

double approxerror(double* A, double* A_k, int rows, int cols){
    // This function is for computing the approximation error ||A - A_k||_F where ||.||_F is the Frobenius norm.
    double* B = create(rows, cols);
    for(int i=0; i<rows; i++){
        for(int j=0; j<cols; j++){
            *(B+cols*i+j) = *(A+cols*i+j) - *(A_k+cols*i+j);
        }
    }
    double error = frobnorm(B, rows, cols);
    free(B);
    return error;
}

void Jacobi(double* A, int n, double* V){
    // First initialise V to identity matrix
    for(int i=0; i<n; i++){
        for(int j=0; j<n; j++){
            if(i==j){
                *(V+i*n+j) = 1;
            }
            else{
                *(V+i*n+j) = 0;
            }
        }
    }

    int count=0;
    while(!isdiag(A, n) && count<1000){
        count++;
        for(int p=0; p<n; p++){
            for(int q=p+1; q<n; q++){
                // Skip the iteration if the element is already small enough
                if(fabs(*(A+n*p+q)) <= tol){
                    continue;
                }
                // Find rotation angle
                double theta = atan2(2 * *(A + n * p + q), *(A + n * p + p) - *(A + n * q + q)) / 2;
                
                double cosine = cos(theta);
                double sine = sin(theta);

                double A_pq = *(A+n*p+q); 
                double A_pp = *(A+n*p+p);
                double A_qq = *(A+n*q+q);

                *(A+n*p+p) = A_pp*cosine*cosine + A_qq*sine*sine + 2*A_pq*cosine*sine;
                *(A+n*q+q) = A_pp*sine*sine + A_qq*cosine*cosine - 2*A_pq*cosine*sine;

                *(A+n*p+q) = 0.0;
                *(A+n*q+p) = 0.0;

            // Update the eigenvector matrix
            for(int i=0; i<n; i++){
                double V_ip = *(V+n*i+p);
                double V_iq = *(V+n*i+q);

                *(V+n*i+p) = cosine*V_ip + sine*V_iq;
                *(V+n*i+q) = -sine*V_ip + cosine*V_iq;

            }
            // Update the singular value matrix
                for(int i=0; i<n; i++){
                    if(i==p || i==q){
                        continue;
                    }
                    double A_ip = *(A+n*i+p);
                    double A_iq = *(A+n*i+q);

                    // Update the columns p and q
                    *(A+n*i+p) = A_ip*cosine + A_iq*sine;
                    *(A+n*i+q) = A_iq*cosine - A_ip*sine;

                    // Update the rows p and q
                    *(A+n*p+i) = *(A+n*i+p);
                    *(A+n*q+i) = *(A+n*i+q);
                }
            }
        }
    }
    // Now we will sort the eigenvalues and return them as singular values
    for(int i=0; i<n-1; i++){
        int max = i;
        // We find the index of the maximum eigenvalue
        for(int j=i+1; j<n; j++){
            if(*(A+n*j+j) > *(A+n*max+max)){
                max = j;
            }
        }

        if(max != i){
            // We swap the eigenvalue at i with that at max
            double temp = *(A+n*i+i);
            *(A+n*i+i) = *(A+n*max+max);
            *(A+n*max+max) = temp;

            // We swap the eigenvector matrix column i with column max
            for(int l=0; l<n; l++){
                double swap = *(V+n*l+i);
                *(V+n*l+i) = *(V+n*l+max);
                *(V+n*l+max) = swap;
            }
        }
    }
}

double* svd(double* A, int rows, int cols, int k){

    double* A_t = transpose(A, rows, cols);
    double* C = mult(A_t, A, cols, rows, cols);

    // Diagonalize C and V is the eigenvector matrix
    double* V = create(cols, cols); 
    Jacobi(C, cols, V); 

    double* sig_k = create(k, k);
    double* V_k = create(cols, k);

    for (int i = 0; i < k; i++) {
        for (int j = 0; j < k; j++) {
            if (i == j) {
                // Convert eigenvalues into singular values
                double eig = *(C + cols * i + i);
                double sing = (eig > 0) ? sqrt(eig) : 0.0;
                *(sig_k + k * i + j) = sing;
            } else {
                *(sig_k + k * i + j) = 0.0;
            }
        }
    }

    for(int i=0; i<cols; i++){
        for(int j=0; j<k; j++){
            *(V_k+k*i+j) = *(V+cols*i+j);
        }
    }

    // Now we should calculate the matrix U_k
    /* We will do that by first calculating the inverse of the sig_k matrix and 
    multiplying that with A * V_k to obtain U_k which is more appropriate and
    also the eigenvectors are automatically sorted.
    */

    double* sig_k_inv = create(k, k);

    // First initialise whole matrix to 0
    for(int i=0; i<k; i++){
        for(int j=0; j<k; j++){
            *(sig_k_inv+k*i+j) = 0.0;
        }
    }
    // Now we set the diagonal elements to the singular values
    for (int i = 0; i < k; i++) {
        double sig_val = *(sig_k + k * i + i);
        if (sig_val > tol) {
            *(sig_k_inv + k * i + i) = 1.0 / sig_val;
        } else {
            *(sig_k_inv + k * i + i) = 0.0;
        }
    }

    double* temp = mult(A, V_k, rows, cols, k);
    double* U_k = mult(temp, sig_k_inv, rows, k, k); 

    // We now take A_k = U_k * Sig_k * (V_k)_t
    double* V_k_t = transpose(V_k, cols, k);
    double* temp2 = mult(sig_k, V_k_t, k, k, cols);
    
    // This A_k is the top k approximation(SVD) for the input matrix A
    double* A_k = mult(U_k, temp2, rows, k, cols);

    // we free up all the arrays used

    free(A_t);
    free(C);
    free(V);
    free(V_k);
    free(V_k_t);
    free(sig_k);
    free(sig_k_inv);
    free(U_k);
    free(temp2);
    free(temp);

    return A_k;

}

void printMat(double* A, int m, int n){
    for(int i=0; i<m; i++){
        for(int j=0; j<n; j++){
            printf("%lf ", *(A+n*i+j));
        }
        printf("\n");
    }
}

void scanMat(double* A, int m, int n){
    for(int i=0; i<m; i++){
        for(int j=0; j<n; j++){
            scanf("%lf", A+n*i+j);
        }
    }
}

double* readimg(const char* filename, int* rows, int* cols){
    // This function will create and load the image pixel data into a matrix and return it
    int width, height, channels;

    // Loading image as grayscale
    unsigned  char* img = stbi_load(filename, &width, &height, &channels, 1);

    if(img == NULL){
        printf("Error: Could not load the image\n");
        return NULL;
    }

    *rows = height;
    *cols = width;

    double* A = create(height, width);

    for(int i=0; i<height * width; i++){
        A[i] = (double)img[i];
    }

    stbi_image_free(img);

    return A;
}

void writeimg(const char* filename,const char* filetype, double* A, int height, int width){
    unsigned char* img = (unsigned char*)malloc(height * width);

    for(int i=0; i<height * width; i++){
        double val = A[i];
        // Clamping the values
        if(val < 0){
            val = 0;
        }
        if(val > 255){
            val = 255;
        }
        // Round the value and typecast it into unsigned cha5
        img[i] = (unsigned char)(val + 0.5); 
    }

    if(strcmp(filetype, "png") == 0){
        stbi_write_png(filename, width, height, 1, img, width);
    }
    else if(strcmp(filetype, "jpg") == 0){
        stbi_write_jpg(filename, width, height, 1, img, width);
    }

    free(img);
}

int main(){
    int rows, cols;
    int max;
    char format[3];
    char filename[50];
    char output[50];
    char filetype[4];

    printf("Enter the image you would like to compress: ");
    scanf("%s", filename);

    printf("Enter the name of output image: ");
    scanf("%s", output);

    int len = strlen(filename);

    for(int i=0; i<3; i++){
        filetype[2-i] = filename[len-1-i];
    }

    printf("%s %s %s\n", filename, output, filetype);

    // double* A = readimg("globe.jpg", &rows, &cols);
    double* A = readimg(filename, &rows, &cols);

    int k;
    printf("Enter the value of k: ");
    scanf("%d", &k);

    if (k > rows || k > cols) {
        printf("Error: k cannot be larger than matrix dimensions!!\n");
        free(A);
        return 1;
    }

    double* A_k = svd(A, rows, cols, k);
    if(A_k == NULL){
        printf("Error: SVD Matrix returned null!!");
        free(A);
        return 1;
    }

    // writeimg("recons/globe_rec50.jpg","jpg", A_k, rows, cols);
    writeimg(output, filetype, A_k, rows, cols);

    // We print the approximation error in compressing the image
    printf("Approximation error: %lf\n", approxerror(A, A_k, rows, cols));

    free(A_k);
    free(A);

    printf("Done!\n");
    return 0;
}
