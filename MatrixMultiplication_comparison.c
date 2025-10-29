#include<stdio.h>
#include<stdlib.h>
#include<time.h>

void randomfill(int n,int**M){
    for(int i=0;i<n;i++){
        for(int j=0;j<n;j++){
            M[i][j]=rand()%10;
        }
    }
}

int** allocatematrix(int n){
    int** M=(int**)malloc(n*sizeof(int*));
    for(int i=0;i<n;i++){
        M[i]=(int*)malloc(n*sizeof(int));
    }
    return M;
}

void freematrix(int **M,int n){
    for(int i=0;i<n;i++){
        free(M[i]);
    }
    free(M);
}

void addmatrix(int n, int **A, int **B, int **C) {
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            C[i][j] = A[i][j] + B[i][j];
}

void submatrix(int n, int **A, int **B, int **C) {
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            C[i][j] = A[i][j] - B[i][j];
}

void multiplyiterative(int n,int**A,int**B,int**C){
    for(int i=0;i<n;i++){
        for(int j=0;j<n;j++){
            C[i][j]=0;
            for(int k=0;k<n;k++){
                C[i][j]+=A[i][k]*B[k][j];
            }
        }
    }
}

void multiplyRecursive(int n, int **A, int **B, int **C) {
    if (n == 1) {
        C[0][0] = A[0][0] * B[0][0];
        return;
    }

    int k = n / 2;
    int **A11 = allocatematrix(k); int **A12 = allocatematrix(k);
    int **A21 = allocatematrix(k); int**A22 = allocatematrix(k);
    int **B11 = allocatematrix(k); int**B12 = allocatematrix(k);
    int **B21 = allocatematrix(k); int **B22 = allocatematrix(k);
    int **C11 = allocatematrix(k); int**C12 = allocatematrix(k);
    int **C21 = allocatematrix(k); int **C22 = allocatematrix(k);
    int **T1 = allocatematrix(k); int**T2 = allocatematrix(k);

    // Split matrices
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
        }
    }

    // C11 = A11*B11 + A12*B21
    multiplyRecursive(k, A11, B11, T1);
    multiplyRecursive(k, A12, B21, T2);
    addmatrix(k, T1, T2, C11);

    // C12 = A11*B12 + A12*B22
    multiplyRecursive(k, A11, B12, T1);
    multiplyRecursive(k, A12, B22, T2);
    addmatrix(k, T1, T2, C12);

    // C21 = A21*B11 + A22*B21
    multiplyRecursive(k, A21, B11, T1);
    multiplyRecursive(k, A22, B21, T2);
    addmatrix(k, T1, T2, C21);

    // C22 = A21*B12 + A22*B22
    multiplyRecursive(k, A21, B12, T1);
    multiplyRecursive(k, A22, B22, T2);
    addmatrix(k, T1, T2, C22);

    // Combine quadrants into C
    for (int i = 0; i < k; i++) {
        for (int j = 0; j < k; j++) {
            C[i][j] = C11[i][j];
            C[i][j + k] = C12[i][j];
            C[i + k][j] = C21[i][j];
            C[i + k][j+k]= C22[i][j];
        }
    }

    // Free memory
    freematrix(A11, k); freematrix(A12, k); freematrix(A21, k); freematrix(A22, k);
    freematrix(B11, k); freematrix(B12, k); freematrix(B21, k); freematrix(B22, k);
    freematrix(C11, k); freematrix(C12, k); freematrix(C21, k); freematrix(C22, k);
    freematrix(T1, k); freematrix(T2, k);
}

void multiplystrassen(int n,int** A,int** B,int** C){
    if (n == 1) {
        C[0][0] = A[0][0] * B[0][0];
        return;
    }

    int k = n / 2;
    int **A11 = allocatematrix(k); int **A12 = allocatematrix(k);
    int **A21 = allocatematrix(k); int**A22 = allocatematrix(k);
    int **B11 = allocatematrix(k); int**B12 = allocatematrix(k);
    int **B21 = allocatematrix(k); int **B22 = allocatematrix(k);

    // Split matrices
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
        }
    }

    int** M1=allocatematrix(k);int** M2=allocatematrix(k);
    int** M3=allocatematrix(k);int** M4=allocatematrix(k);
    int** M5=allocatematrix(k);int** M6=allocatematrix(k);
    int** M7=allocatematrix(k);int** T1=allocatematrix(k);
    int** T2=allocatematrix(k);

    addmatrix(k, A11, A22, T1);
    addmatrix(k, B11, B22, T2);
    multiplystrassen(k, T1, T2, M1);

    // M2 = (A21 + A22)(B11)
    addmatrix(k, A21, A22, T1);
    multiplystrassen(k, T1, B11, M2);

    // M3 = (A11)(B12 - B22)
    submatrix(k, B12, B22, T2);
    multiplystrassen(k, A11, T2, M3);

    // M4 = (A22)(B21 - B11)
    submatrix(k, B21, B11, T2);
    multiplystrassen(k, A22, T2, M4);

    // M5 = (A11 + A12)(B22)
    addmatrix(k, A11, A12, T1);
    multiplystrassen(k, T1, B22, M5);

    // M6 = (A21 - A11)(B11 + B12)
    submatrix(k, A21, A11, T1);
    addmatrix(k, B11, B12, T2);
    multiplystrassen(k, T1, T2, M6);

    // M7 = (A12 - A22)(B21 + B22)
    submatrix(k, A12, A22, T1);
    addmatrix(k, B21, B22, T2);
    multiplystrassen(k, T1, T2, M7);

    // Compute C submatrices
    int **C11 = allocatematrix(k), **C12 = allocatematrix(k),
         **C21 = allocatematrix(k), **C22 = allocatematrix(k);

    // C11 = M1 + M4 - M5 + M7
    addmatrix(k, M1, M4, T1);
    submatrix(k, T1, M5, T2);
    addmatrix(k, T2, M7, C11);

    // C12 = M3 + M5
    addmatrix(k, M3, M5, C12);

    // C21 = M2 + M4
    addmatrix(k, M2, M4, C21);

    // C22 = M1 - M2 + M3 + M6
    submatrix(k, M1, M2, T1);
    addmatrix(k, T1, M3, T2);
    addmatrix(k, T2, M6, C22);

    // Combine into C
    for (int i = 0; i < k; i++) {
        for (int j = 0; j < k; j++) {
            C[i][j]       = C11[i][j];
            C[i][j + k]   = C12[i][j];
            C[i + k][j]   = C21[i][j];
            C[i + k][j+k] = C22[i][j];
        }
    }

    // Free memory
    freematrix(A11,k); freematrix(A12,k); freematrix(A21,k); freematrix(A22,k);
    freematrix(B11,k); freematrix(B12,k); freematrix(B21,k); freematrix(B22,k);
    freematrix(M1,k); freematrix(M2,k); freematrix(M3,k); freematrix(M4,k);
    freematrix(M5,k); freematrix(M6,k); freematrix(M7,k);
    freematrix(C11,k); freematrix(C12,k); freematrix(C21,k); freematrix(C22,k);
    freematrix(T1,k); freematrix(T2,k);

}

int main(){
    srand(time(NULL));
    int sizes[]={2,4,8,16,32,64,256,512,1024};
    int numsizes=sizeof(sizes)/sizeof(sizes[0]);

    for(int s=0;s<numsizes;s++){
        int n=sizes[s];

        int** A=allocatematrix(n);
        int** B=allocatematrix(n);
        int** C=allocatematrix(n);

        randomfill(n,A);
        randomfill(n,B);

        clock_t start=clock();
        multiplyiterative(n,A,B,C);
        clock_t end=clock();
        double time_taken1=(((double)(end-start))/CLOCKS_PER_SEC);
        printf("time taken to execute %dx%d matrix by ITERATIVE approach is %f\n",n,n,time_taken1);

        start=clock();
        multiplyRecursive(n,A,B,C);
        end=clock();
        double time_taken2=(((double)(end-start))/CLOCKS_PER_SEC);
        printf("time taken to execute %dx%d matrix by recursive approach is %f\n",n,n,time_taken2);

        start=clock();
        multiplystrassen(n,A,B,C);
        end=clock();
        
        double time_taken3=(((double)(end-start))/CLOCKS_PER_SEC);
        printf("time taken to execute %dx%d matrix by strassen approach is %f\n",n,n,time_taken3);

        freematrix(A,n); freematrix(B,n); freematrix(C,n);
    }
    return 0;
}