#include<stdio.h>
#include<stdlib.h>
#include<time.h>

int linear_search(int arr[],int size,int target){
    for(int i=0;i<size;i++){
        if(arr[i]==target){
            return i;
        }
    }
}

void generateRandomArray(int arr[],int n){
    for(int i=0;i<n;i++){
        arr[i]=rand()%100000;
    }
}

int main(){
    int n;
    int target_element;
    printf("enter the number of element you want in array :");
    scanf("%d",&n);
    if(n<10){
        printf("please enter a value greater than 10\n");
        return 1;
    }
    printf("enter the number you want to search in an array : ");
    scanf("%d",&target_element);
    int *arr=(int*)malloc(n*sizeof(int));
    if(arr==NULL){
        printf("Memory Allocation failed\n");
        return 1;//Exit if memory allocation fails
    }
    generateRandomArray(arr,n);
    clock_t start=clock();

    for(int i=0;i<10000;i++){
        linear_search(arr,n,target_element);
    }
    
    clock_t end=clock();
    double time_taken=((double)(end-start))/CLOCKS_PER_SEC/1000.0;
    printf("time taken to sort %d elements : %f seconds\n",n,time_taken);
    free(arr);

    return 0;
}
// n=10,50,100,500,1000,3000,5000,6000,7000,8000