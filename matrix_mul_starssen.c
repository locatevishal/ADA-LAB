
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Function to allocate memory for matrix
int** allocate_matrix(int n) {
    int** mat = (int**)malloc(n * sizeof(int*));
    for (int i = 0; i < n; i++)
        mat[i] = (int*)malloc(n * sizeof(int));
    return mat;
}

// Fill matrix with random numbers
void randfill(int n, int **M) {
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            M[i][j] = rand() % 10;
}

// Free memory
void freematrix(int n, int **M) {
    for (int i = 0; i < n; i++)
        free(M[i]);
    free(M);
}

// Add two matrices
void add_matrix(int n, int** A, int** B, int** C) {
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            C[i][j] = A[i][j] + B[i][j];
}

// Subtract two matrices
void sub_matrix(int n, int** A, int** B, int** C) {
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            C[i][j] = A[i][j] - B[i][j];
}

// Recursive Strassen algorithm
void strassen(int n, int** A, int** B, int** C) {
    if (n == 1) {
        C[0][0] = A[0][0] * B[0][0];
        return;
    }

    int k = n / 2;

    // Allocate submatrices
    int** A11 = allocate_matrix(k);
    int** A12 = allocate_matrix(k);
    int** A21 = allocate_matrix(k);
    int** A22 = allocate_matrix(k);
    int** B11 = allocate_matrix(k);
    int** B12 = allocate_matrix(k);
    int** B21 = allocate_matrix(k);
    int** B22 = allocate_matrix(k);

    // Divide A and B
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

    // Allocate temporary matrices
    int** M1 = allocate_matrix(k);
    int** M2 = allocate_matrix(k);
    int** M3 = allocate_matrix(k);
    int** M4 = allocate_matrix(k);
    int** M5 = allocate_matrix(k);
    int** M6 = allocate_matrix(k);
    int** M7 = allocate_matrix(k);
    int** T1 = allocate_matrix(k);
    int** T2 = allocate_matrix(k);

    // M1 = (A11 + A22)(B11 + B22)
    add_matrix(k, A11, A22, T1);
    add_matrix(k, B11, B22, T2);
    strassen(k, T1, T2, M1);

    // M2 = (A21 + A22)(B11)
    add_matrix(k, A21, A22, T1);
    strassen(k, T1, B11, M2);

    // M3 = (A11)(B12 - B22)
    sub_matrix(k, B12, B22, T2);
    strassen(k, A11, T2, M3);

    // M4 = (A22)(B21 - B11)
    sub_matrix(k, B21, B11, T2);
    strassen(k, A22, T2, M4);

    // M5 = (A11 + A12)(B22)
    add_matrix(k, A11, A12, T1);
    strassen(k, T1, B22, M5);

    // M6 = (A21 - A11)(B11 + B12)
    sub_matrix(k, A21, A11, T1);
    add_matrix(k, B11, B12, T2);
    strassen(k, T1, T2, M6);

    // M7 = (A12 - A22)(B21 + B22)
    sub_matrix(k, A12, A22, T1);
    add_matrix(k, B21, B22, T2);
    strassen(k, T1, T2, M7);

    // Compute C quadrants
    int** C11 = allocate_matrix(k);
    int** C12 = allocate_matrix(k);
    int** C21 = allocate_matrix(k);
    int** C22 = allocate_matrix(k);

    // C11 = M1 + M4 - M5 + M7
    add_matrix(k, M1, M4, T1);
    sub_matrix(k, T1, M5, T2);
    add_matrix(k, T2, M7, C11);

    // C12 = M3 + M5
    add_matrix(k, M3, M5, C12);

    // C21 = M2 + M4
    add_matrix(k, M2, M4, C21);

    // C22 = M1 - M2 + M3 + M6
    sub_matrix(k, M1, M2, T1);
    add_matrix(k, T1, M3, T2);
    add_matrix(k, T2, M6, C22);

    // Combine into C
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
    freematrix(k, M1); freematrix(k, M2); freematrix(k, M3); freematrix(k, M4);
    freematrix(k, M5); freematrix(k, M6); freematrix(k, M7);
    freematrix(k, T1); freematrix(k, T2);
}

int main() {
    srand(time(NULL));
    int sizes[] = {100,200,300,400,500};  // use powers of 2 for Strassen
    int numsizes = sizeof(sizes) / sizeof(sizes[0]);

    for (int s = 0; s < numsizes; s++) {
        int n = sizes[s];

        int **A = allocate_matrix(n);
        int **B = allocate_matrix(n);
        int **C = allocate_matrix(n);

        randfill(n, A);
        randfill(n, B);

        clock_t start = clock();
        strassen(n, A, B, C);
        clock_t end = clock();

        double time_taken = ((double)(end - start)) / CLOCKS_PER_SEC;
        printf("Time taken by Strassen for %dx%d matrix: %f seconds\n", n, n, time_taken);

        freematrix(n, A);
        freematrix(n, B);
        freematrix(n, C);
    }

    return 0;
}

