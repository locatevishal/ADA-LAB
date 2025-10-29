#include<stdio.h>
#include<stdlib.h>
#include<time.h>

void selection_sort(int arr[],int n){
    int i,j,min_index;
    for(int i=0;i<n-1;i++){
        min_index=i;
        for(int j=i+1;j<n;j++){
            if(arr[j]<arr[min_index]){
                min_index=j;
            }
        }
        int temp=arr[min_index];
        min_index=arr[i];
        arr[i]=temp;
    }
}
double measure_time(int n){
    clock_t start =clock();
    for(int i=0;i<1000;i++){
        int* arr=(int*)malloc(n*sizeof(int));
        for(int j=0;j<n;j++){
            arr[j]=rand()%100000;
        }
        selection_sort(arr,n);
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