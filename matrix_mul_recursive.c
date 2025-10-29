#include <stdio.h>
#include <stdlib.h>
#include<time.h>

// Function to allocate memory for a matrix
int** allocateMatrix(int n) {
    int** mat = (int**)malloc(n * sizeof(int*));
    for (int i = 0; i < n; i++)
        mat[i] = (int*)malloc(n * sizeof(int));
    return mat;
}
void randfill(int n,int **M){
    for(int i=0;i<n;i++){
        for(int j=0;j<n;j++){
            M[i][j]=rand()%10;
        }
    }
}
void freematrix(int n,int **M){
    for(int i=0;i<n;i++){
        free(M[i]);
    }
    free(M);
}
// Function to add two matrices
void addMatrix(int **A, int **B, int **C, int n) {
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            C[i][j] = A[i][j] + B[i][j];
}

// Recursive function for matrix multiplication
void multiplyRec(int **A, int **B, int **C, int n) {
    if (n == 1) {
        C[0][0] = A[0][0] * B[0][0];
        return;
    }

    int k = n / 2;

    // Allocate submatrices
    int **A11 = allocateMatrix(k);
    int **A12 = allocateMatrix(k);
    int **A21 = allocateMatrix(k);
    int **A22 = allocateMatrix(k);

    int **B11 = allocateMatrix(k);
    int **B12 = allocateMatrix(k);
    int **B21 = allocateMatrix(k);
    int **B22 = allocateMatrix(k);

    int **C11 = allocateMatrix(k);
    int **C12 = allocateMatrix(k);
    int **C21 = allocateMatrix(k);
    int **C22 = allocateMatrix(k);

     // Temporary matrices                         
    int **M1 = allocateMatrix(k);
    int **M2 = allocateMatrix(k);
    int **M3 = allocateMatrix(k);
    int **M4 = allocateMatrix(k);

    // Initialize submatrices from A and B
    for (int i = 0; i < k; i++) {     
        for (int j = 0; j < k; j++) {
            A11[i][j] = A[i][j];
            A12[i][j] = A[i][j + k];
            A21[i][j] = A[i + k][j];
            A22[i][j] = A[i + k][j + k];

            B11[i][j] = B[i][j];
            B12[i][j] = B[i][j + k];
            B21[i][j] = B[i + k][j];
            B22[i][j] = B[i + k][j + k];

            C11[i][j] = C12[i][j] = C21[i][j] = C22[i][j] = 0;
        }
    }

   

    // Compute submatrix multiplications
    multiplyRec(A11, B11, M1, k); // M1 = A11*B11
    multiplyRec(A12, B21, M2, k); // M2 = A12*B21
    addMatrix(M1, M2, C11, k);    // C11 = M1 + M2

    multiplyRec(A11, B12, M1, k); // reuse M1
    multiplyRec(A12, B22, M2, k);
    addMatrix(M1, M2, C12, k);    // C12 = ...

    multiplyRec(A21, B11, M3, k);
    multiplyRec(A22, B21, M4, k);
    addMatrix(M3, M4, C21, k);

    multiplyRec(A21, B12, M3, k);
    multiplyRec(A22, B22, M4, k);
    addMatrix(M3, M4, C22, k);

    // Assemble result matrix C from C11, C12, C21, C22
    for (int i = 0; i < k; i++) {
        for (int j = 0; j < k; j++) {
            C[i][j] = C11[i][j];
            C[i][j + k] = C12[i][j];
            C[i + k][j] = C21[i][j];
            C[i + k][j + k] = C22[i][j];
        }
    }
    freematrix(k, A11); freematrix(k, A12); freematrix(k, A21); freematrix(k, A22);
    freematrix(k, B11); freematrix(k, B12); freematrix(k, B21); freematrix(k, B22);
    freematrix(k, C11); freematrix(k, C12); freematrix(k, C21); freematrix(k, C22);
    freematrix(k, M1);  freematrix(k, M2);  freematrix(k, M3);  freematrix(k, M4);
}

// Utility to print matrix
void printMatrix(int **M, int n) {
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++)
            printf("%d ", M[i][j]);
        printf("\n");
    }
}

int main() {
    srand(time(NULL));
    int sizes[]={64,128,256,512};
    int numsizes=sizeof(sizes)/sizeof(sizes[0]);
    
    for(int s=0;s<numsizes;s++){

        int n=sizes[s];

         int **A = allocateMatrix(n);
         int **B = allocateMatrix(n);
         int **C = allocateMatrix(n);

        randfill(n,A);
        randfill(n,B);

        clock_t start=clock();
        multiplyRec(A,B,C,n);
        clock_t end=clock();
        double time_taken=((double)(end-start))/CLOCKS_PER_SEC;
        printf("time taken to multiply %dx%d matrix is %f\n",n,n,time_taken);

        freematrix(n,A);
        freematrix(n,B);
        freematrix(n,C);
    }

    return 0;
}
