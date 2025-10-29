#include<stdio.h>
#include<stdlib.h>
#include<time.h>

void insertion_sort(int arr[],int n){
    int i,key,j;
    for(int i=1;i<n;i++){
        key=arr[i];
        j=i-1;

        while(j>=0 && arr[j]>key){
            arr[j+1]=arr[j];
            j--;
        }
        arr[j+1]=key;
    }
}
double measure_time(int n){
    clock_t start =clock();
    for(int i=0;i<1000;i++){
        int* arr=(int*)malloc(n*sizeof(int));
        for(int j=0;j<n;j++){
            arr[j]=rand()%100000;
        }
        insertion_sort(arr,n);
        free(arr);
    }
    clock_t end=clock();
    return ((double)(end-start)/CLOCKS_PER_SEC/1000);
}
int main(){
    srand(time(NULL));
    int size[]={10,50,100,500,1000,3000,5000,6000,7000,8000,10000};
    int num_ele=(sizeof(size))/(sizeof(size[0]));

    for(int i=0;i<num_ele;i++){
        int n=size[i];
        double t=measure_time(n);
        printf("time taken to sort %d element is %f sec\n",n,t);
    }

    return 0;
}