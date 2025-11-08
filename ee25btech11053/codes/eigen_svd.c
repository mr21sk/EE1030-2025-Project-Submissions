#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Function to calculate the length (norm) of a vector
double vect_norm(int n, double v[]) {
    double sum = 0.0;
    
    // Adding up squares of all elements
    for(int i = 0; i < n; i++) {
        sum += v[i] * v[i]; 
    }
    
    return sqrt(sum);
}

// Making vector into unit vector
void normalize_vec(int n, double v[]) {
    double norm = vect_norm(n, v);
    
    if(norm < 1e-12) return;
    
    for(int i = 0; i < n; i++) {
        v[i] = v[i] / norm;
    }
}

// Multiply matrix by vector
void vec_mult(int n, double *A, double v[], double result[]) {
    for(int i = 0; i < n; i++) {
        result[i] = 0.0;
        
        for(int j = 0; j < n; j++) {
            result[i] = result[i] + A[i * n + j] * v[j];
        }
    }
}

// Multiply two matrices together
void mat_mult(int m, int n, int p, double *A, double *B, double *C) {
    for(int i = 0; i < m; i++) {
        for(int j = 0; j < p; j++) {
            C[i * p + j] = 0.0;
            
            for(int k = 0; k < n; k++) {
                C[i * p + j] = C[i * p + j] + A[i * n + k] * B[k * p + j];
            }
        }
    }
}

// Transposing the matrix
void transpose(int m, int n, double *A, double *AT) {
    for(int i = 0; i < m; i++) {
        for(int j = 0; j < n; j++) {
            AT[j * m + i] = A[i * n + j];
        }
    }
}

// Find the most important direction and stretch factor of a matrix
double power_method(int n, double *A, double eigenvec[]) {
    for(int i = 0; i < n; i++) {
        eigenvec[i] = (double)rand() / RAND_MAX;
    }
    normalize_vec(n, eigenvec);
    
    double eigenvalue = 0.0;  // This will store the "stretch factor"
    
    for(int iter = 0; iter < 1000; iter++) {
        double new_vec[n];  // Temporary storage
        
        vec_mult(n, A, eigenvec, new_vec);
        
        // Rayleigh quotient - Calculates how much the matrix stretched our vector
        double numerator = 0.0;
        double denominator = 0.0;
        for(int i = 0; i < n; i++) {
            numerator = numerator + new_vec[i] * eigenvec[i];
            denominator = denominator + eigenvec[i] * eigenvec[i];
        }
        eigenvalue = numerator / denominator;  // stretch factor
        
        // Normalizing
        normalize_vec(n, new_vec);
        
        // Checking accuracy
        double diff = 0.0;
        for(int i = 0; i < n; i++) {
            diff = diff + fabs(new_vec[i] - eigenvec[i]);
        }
        
        for(int i = 0; i < n; i++) {
            eigenvec[i] = new_vec[i];
        }
        
        if(diff < 1e-10) 
            break;
    }
    
    return eigenvalue;  
}

// Find the top k eigenvectors
void find_top_eigen(int n, int k, double *A, double eigenvalues[], double *eigenvectors) {
    double *A_work = malloc(n * n * sizeof(double));
    
    for(int i = 0; i < n; i++) {
        for(int j = 0; j < n; j++) {
            A_work[i * n + j] = A[i * n + j];
        }
    }
    
    // finding direction
    for(int comp = 0; comp < k; comp++) {
        double eigenvec[n];
        
        eigenvalues[comp] = power_method(n, A_work, eigenvec);
        
        for(int i = 0; i < n; i++) {
            eigenvectors[i * k + comp] = eigenvec[i];
        }
        
        // Removing direction's influence from the matrix
        for(int i = 0; i < n; i++) {
            for(int j = 0; j < n; j++) {
                A_work[i * n + j] = A_work[i * n + j] - eigenvalues[comp] * eigenvec[i] * eigenvec[j];
            }
        }
    }
    
    free(A_work);
}

// U = left directions, S = importance scores, V = right directions
void simple_svd(int m, int n, int k, double *A, double *U, double *S, double *V) {
    // Compute A^T * A
    double *AT = malloc(n * m * sizeof(double));    
    double *ATA = malloc(n * n * sizeof(double));  
    
    transpose(m, n, A, AT);           
    mat_mult(n, m, n, AT, A, ATA);    
    
    // Find the most important directions in A^T * A
    double eigenvalues[k];
    double *V_temp = malloc(n * k * sizeof(double));       
    
    find_top_eigen(n, k, ATA, eigenvalues, V_temp);
    
    // Convert eigenvalues to singular values
    for(int j = 0; j < k; j++) {
        S[j] = sqrt(fabs(eigenvalues[j])); 
        for(int i = 0; i < n; i++) {
            V[i * k + j] = V_temp[i * k + j];  
        }
    }
    
    // Compute U matrix
    for(int j = 0; j < k; j++) {
        double Av[m];
        
        for(int i = 0; i < m; i++) {
            Av[i] = 0.0;
            for(int l = 0; l < n; l++) {
                Av[i] = Av[i] + A[i * n + l] * V[l * k + j];
            }
        }
        
        // Normalize 
        if(S[j] > 1e-12) {  
            for(int i = 0; i < m; i++) {
                U[i * k + j] = Av[i] / S[j];
            }
        } else {
            for(int i = 0; i < m; i++) {
                U[i * k + j] = 0.0;
            }
        }
    }
    
    free(AT);
    free(ATA);
    free(V_temp);
}

// Rebuild matrix using only the k most important parts
void svd_reconstruct(int m, int n, int k, double *U, double *S, double *V, double *result) {
    // Initialize result to zero
    for(int i = 0; i < m * n; i++) {
        result[i] = 0.0;
    }
    
    // Add all components
    for(int comp = 0; comp < k; comp++) {
        for(int i = 0; i < m; i++) {
            for(int j = 0; j < n; j++) {
                result[i * n + j] = result[i * n + j] + S[comp] * U[i * k + comp] * V[j * k + comp];
            }
        }
    }
}

// Compress image using SVD
void svd_compress(int m, int n, int k, double *input, double *output) {
    printf("Starting SVD compression...\n");
    printf("Original size: %d x %d = %d numbers\n", m, n, m * n);
    printf("Compressed size: %d*(%d + %d + 1) = %d numbers\n", k, m, n, k * (m + n + 1));
    printf("Compression ratio: %.2f:1\n", (double)(m * n) / (k * (m + n + 1)));

    // Allocate memory for SVD components
    double *U = malloc(m * k * sizeof(double));
    double *S = malloc(k * sizeof(double));
    double *V = malloc(n * k * sizeof(double));

    if(!U || !S || !V) {
        printf("Memory allocation failed!\n");
        return;
    }
       
    // Break image into important components
    simple_svd(m, n, k, input, U, S, V);
    
    printf("SVD decomposition complete!\n");
    printf("Top %d singular values found.\n", k);
    
    // Rebuild image using only k components
    svd_reconstruct(m, n, k, U, S, V, output);
    
    printf("Image reconstruction complete!\n");

    // Free allocated memory
    free(U);
    free(S);
    free(V);
}
