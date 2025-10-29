// #include<stdio.h.>
// #include<stdlib.h>
// #include<time.h>


// // .clock()->returns the CPU time your program has used, measured in clock ticks 
// // .CLOCKS_PER_SEC->tells your 

// void merge(int arr[],int left,int mid,int right){
//     int i,j,k;
//     int n1=mid-left+1;
//     int n2=right-mid;
//     int* L=(int*)malloc(n1*sizeof(int));
//     int* R=(int*)malloc(n2*sizeof(int));
//     for(i=0;i<n1;i++){
//         L[i]=arr[left+i];
//     }
//     for(j=0;j<n2;j++){
//         R[j]=arr[mid+1+j];
//     }
//     i=0,j=0,k=left;
//     while(i<n1&&j<n2){
//         if(L[i]<=R[j]){
//             arr[k]=L[i];
//             i++;
//         }
//         else{
//             arr[k]=R[j];
//             j++;
//         }
//         k++;
//     }
//     while(i<n1){
//         arr[k]=L[i];
//         i++;
//         k++;
//     }
//     while(j<n2){
//         arr[k]=R[j];
//         j++;
//         k++;
//     }
//     free(L);
//     free(R);
// }
// void mergeSort(int arr[],int left,int right){
//     if(left<right){
//         int mid=left+(right-left)/2;
//         mergeSort(arr,left,mid);
//         mergeSort(arr,mid+1,right);
//         merge(arr,left,mid,right);
//     }
// }

// void generateRandomArray(int arr[],int n){
//     for(int i=0;i<n;i++){
//         arr[i]=rand()%100000;
//     }
// }

// int main(){
//     int n;
//     printf("Enter the number of elements: ");
//     scanf("%d",&n);
//     if(n<10){
//         printf("please enter a value greater than 10\n");
//         return 1;//exit if no_of_elements_is_greater than 5000
//     }// check for n=10,50,100,500,1000,3000,5000,6000,7000,8000
//     int*arr=(int*)malloc(n*sizeof(int));
//     if(arr==NULL){
//         printf("Memory Allocation failed\n");
//         return 1;//Exit if memory allocation fails
//     }
//     generateRandomArray(arr,n);
//     clock_t start=clock();  //clock_t is data type
//     for (int i=0;i<1000;i++){
//         mergeSort(arr,0,n-1);  // with and without Rndom in for loop and without for loop
//     }
//     // mergeSort(arr,0,n-1);
//     clock_t end=clock();

//     double time_taken=((double)(end-start))/CLOCKS_PER_SEC/1000.0;
//     printf("time taken to sort %d elements : %f seconds\n",n,time_taken);
//     free(arr);
//     return 0;
// }


#include<stdio.h>
#include<stdlib.h>
#include<time.h>

void merge (int arr[],int left,int mid ,int right){
    int n1=mid-left+1;
    int n2=right-mid;

    int* l=(int*)malloc(n1*sizeof(int));
    int* r=(int*)malloc(n2*sizeof(int));

    for(int i=0;i<n1;i++){
        l[i]=arr[left+i];
    }
    for(int j=0;j<n2;j++){
        r[j]=arr[mid+1+j];
    }
    int i=0,j=0,k=left;
    while(i<n1 && j<n2){
        if((l[i])<=r[j]){
            arr[k++]=l[i++];
        }
        else{
            arr[k++]=r[j++];
        }
    }

    while(i<n1){
        arr[k++]=l[i++];
    }
    while(j<n2){
        arr[k++]=r[j++];
    }

    free(l);
    free(r);
}

void merge_sort(int arr[],int left,int right){
    if(left<right){
        int mid=(left+right)/2;
        merge_sort(arr,left,mid);
        merge_sort(arr,mid+1,right);
        merge(arr,left,mid,right);
    }
}

double measure_time(int n){
    int* arr=(int*)malloc(n*sizeof(int));

    for(int i=0;i<n;i++){
        arr[i]=rand()%100000;
    }

    clock_t start=clock();
    for(int i=0;i<1000;i++){
        merge_sort(arr,0,n-1);
    }
    clock_t end=clock();

    free(arr);
    return (double)(end-start)/CLOCKS_PER_SEC/1000.0;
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