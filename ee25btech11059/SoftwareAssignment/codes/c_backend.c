#include <stdio.h>
#include <stdlib.h>
 #include <math.h>
double vecnorm(int n,double V[]){
	   double norm=0.0;
           for (int r=0;r<n;r++){
		    norm+=V[r]*V[r]; 
	    }
	   return sqrt(norm);

	}



void matmulti(int m, int n, int p, double A[m][n], double B[n][p], double C[m][p]) {
    for (int i=0;i<m;i++)
        for (int j=0;j<p;j++) {
	    C[i][j]=0.0;
            for (int k=0;k<n;k++){
                C[i][j]+=A[i][k]*B[k][j];
	    }
        }
}

void mulmatvec(int m,int n,double M[m][n],double V[n],double result[n]){
	for(int i=0;i<m;i++){
		result[i]=0.0;
		for(int j=0;j<n;j++){
			result[i]+=M[i][j]*V[j];
		}

	}

}

  void transpose(int m,int n,double A[m][n], double AT[n][m]) {
   for (int i=0 ;i<m;i++){
         for (int j=0;j<n;j++){
            AT[j][i]=A[i][j];
	}
    }
}

void svd(int m,int n, double A[m][n], double U[m][n], double S[n], double V[n][n]) {
    double (*Atemp)[n]=malloc(m*n*sizeof(double));
    for (int i=0;i<m; i++){
        for (int j=0;j<n;j++){
            Atemp[i][j]=A[i][j];
	}
    }

       for (int t=0;t<n;t++) {
        double (*AT)[m]=malloc(m*n*sizeof(double));
        double (*M)[n]=malloc(n*n*sizeof(double));  //M=A^TA
        transpose(m,n,Atemp ,AT);
        matmulti(n,m,n,AT ,Atemp,M);
        double *v= malloc(n*sizeof(double));
        for (int i=0;i<n;i++){
            v[i]=0.0;}
	    v[0]=1.0;
	    //initializing the eigen vec for power iteration 
        // iterating 50 times would give a precise eigen vector for highest eigen value
	
        for (int s=0;s<50 ;s++) {
            double *Mv = calloc(n,sizeof(double)); //calloc() used instead of malloc() as in case of malloc() we have to initialize
	    mulmatvec(n,n,M,v,Mv);	
            double norm=vecnorm(n,Mv);
            for (int r=0;r<n;r++){
                v[r]=Mv[r]/norm;  //normalizing the vector->making it unit vector
            
	    }

	    free(Mv);
	    
        }
        double sigma_sq=0.0;
        for (int r=0;r<n;r++) {
            double temp=0.0;
            for (int c=0;c<n;c++)
                temp+= v[c]*M[c][r];
            sigma_sq+=temp*v[r];
        }
        S[t] = sqrt(sigma_sq);

        double *u = calloc(m, sizeof(double));//u initialized to zero vec
	mulmatvec(m,n,Atemp,v,u);
        double normu=vecnorm(m,u);
        for (int i=0;i<m;i++)
            u[i] /= (normu);

        for (int i = 0; i < m; i++)
            U[i][t]=u[i];
        for (int j=0;j<n;j++)
            V[j][t]=v[j];

        for (int i=0;i<m;i++)
            for (int j=0;j<n;j++)
                Atemp[i][j]-=S[t]*u[i]*v[j]; //removing the contribution of the frist singular direction so that the next iteration finds the next dominant one.

        free(u);
        free(v);
        free(M);
        free(AT);
    }

    free(Atemp);
}

void reconstruct(int m, int n, int k, double U[m][n], double S[n], double V[n][n], double Arr[m][n]) {
    for (int i=0;i<m;i++)
        for (int j=0;j<n;j++)
            Arr[i][j]=0.0;

    for (int t=0;t<k;t++)
        for (int i=0; i<m;i++)
            for (int j=0;j<n;j++)
                Arr[i][j]+=S[t]*U[i][t]*V[j][t]; //reconstructing the matrix 
}


void svd_result(int m, int n, int k, double A[m][n], double Arr[m][n]) {
    double (*U)[n] = malloc(m*n*sizeof(double));
    double *S = malloc(n*sizeof(double));
    double (*V)[n] = malloc(n*n*sizeof(double));

    svd(m, n, A, U, S, V);
    reconstruct(m, n, k, U, S, V, Arr);

    free(U);
    free(S);
    free(V);
}

