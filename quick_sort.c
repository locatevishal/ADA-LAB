#include<stdio.h>
#include<stdlib.h>
#include<time.h>

void swap(int*a, int*b){
    int temp=*a;
    *a=*b;
    *b=temp;
}

int partition(int arr[],int low,int high){
    int pivot=arr[high];
    int i=low-1;
    for(int j=low;j<=high-1;j++){
        if((arr[j])<pivot){
            i++;
            swap(&arr[i],&arr[j]);
        }
    }
    swap(&arr[i+1],&arr[high]);
    return i+1;
}

void quick_sort(int arr[],int low,int high){
    if(low<high){
        int pi=partition(arr,low,high);

        quick_sort(arr,low,pi-1);
        quick_sort(arr,pi+1,high);
    }
}
double measure_time(int n){
    clock_t start =clock();
    for(int i=0;i<1000;i++){
        int* arr=(int*)malloc(n*sizeof(int));
        for(int j=0;j<n;j++){
            arr[j]=rand()%100000;
        }
        quick_sort(arr,0,n-1);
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

// #include <stdio.h>
// #include <stdlib.h>
// #include <time.h>

// void swap(int* a, int* b) {
//     int temp = *a;
//     *a = *b;
//     *b = temp;
// }

// int partition(int arr[], int low, int high) {
//     int pivot = arr[high];
//     int i = low - 1;

//     for (int j = low; j < high; j++) {
//         if (arr[j] < pivot) {
//             i++;
//             swap(&arr[i], &arr[j]);
//         }
//     }
//     swap(&arr[i + 1], &arr[high]);  // ✅ correct pivot placement
//     return i + 1;
// }

// void quick_sort(int arr[], int low, int high) {
//     if (low < high) {
//         int pi = partition(arr, low, high);
//         quick_sort(arr, low, pi - 1);
//         quick_sort(arr, pi + 1, high);
//     }
// }

// double measure_time(int n) {
//     clock_t start = clock();

//     for (int run = 0; run < 1000; run++) {
//         int* arr = (int*)malloc(n * sizeof(int));
//         for (int i = 0; i < n; i++) {
//             arr[i] = rand() % 100000;
//         }
//         quick_sort(arr, 0, n - 1);
//         free(arr);
//     }

//     clock_t end = clock();
//     return ((double)(end - start) / CLOCKS_PER_SEC) / 1000.0;
// }

// int main() {
//     srand(time(NULL));

//     int size[] = {10, 50, 100, 500, 1000, 3000, 5000, 6000, 7000, 8000, 10000};
//     int num_ele = sizeof(size) / sizeof(size[0]);

//     for (int i = 0; i < num_ele; i++) {
//         int n = size[i];
//         double t = measure_time(n);
//         printf("time taken to sort %d elements is %f sec\n", n, t);
//     }

//     return 0;
// }
