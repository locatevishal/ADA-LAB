
#include<stdio.h>
#include<stdlib.h>
#include<time.h>

void multiplication(int n,int A[n][n],int B[n][n],int c[n][n]){
    for (int i=0;i<n;i++){
        for (int j=0;j<n;j++){
            c[i][j]=0;
            for(int k=0;k<n;k++){
                c[i][j]+=A[i][k]*B[k][j];
            }
        }
    }
}
void randomfill(int n,int M[n][n]){
    for(int i=0;i<n;i++){
        for(int j=0;j<n;j++){
            M[i][j]=rand()%10;
        }
    }
}

int main(){
    srand(time(NULL));
    int sizes[]={100,200,300,400,500};
    int arrsize=sizeof(sizes)/sizeof(sizes[0]);
    for(int s=0;s<arrsize;s++){
        int n=sizes[s];
        
        int(*A)[n]=malloc(sizeof(int[n][n]));
        int(*B)[n]=malloc(sizeof(int[n][n]));
        int(*C)[n]=malloc(sizeof(int[n][n]));

        randomfill(n,A);
        randomfill(n,B);

        clock_t start=clock();
        multiplication(n,A,B,C);
        clock_t end=clock();

        double time_taken=((double)(end-start))/CLOCKS_PER_SEC;
        printf("time taken to multiply %dx%d matrix is %f sec\n",n,n,time_taken);

        free(A);
        free(B);
        free(C);
    }
}