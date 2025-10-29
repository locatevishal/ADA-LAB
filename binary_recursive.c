#include<stdio.h>
#include<stdlib.h>
#include<time.h>

int binary_search_recursive (int arr[],int size,int target,int low,int high){
    
    int mid=(low+high)/2;
    if(low>high){
        return -1;
    }
    else if (arr[mid]==target){
        return mid;
    }
    else if (arr[mid]>target){
        return binary_search_recursive(arr,size,target,low,mid-1);
    }
    else{
        return binary_search_recursive(arr,size,target,mid+1,high);
    }
}

void generateRandomArray(int arr[],int n){
    for(int i=0;i<n;i++){
        arr[i]=rand()%100000;
    }
}
void merge(int arr[],int left,int mid,int right){
    int i,j,k;
    int n1=mid-left+1;
    int n2=right-mid;
    int* L=(int*)malloc(n1*sizeof(int));
    int* R=(int*)malloc(n2*sizeof(int));
    for(i=0;i<n1;i++){
        L[i]=arr[left+i];
    }
    for(j=0;j<n2;j++){
        R[j]=arr[mid+1+j];
    }
    i=0,j=0,k=left;
    while(i<n1&&j<n2){
        if(L[i]<=R[j]){
            arr[k]=L[i];
            i++;
        }
        else{
            arr[k]=R[j];
            j++;
        }
        k++;
    }
    while(i<n1){
        arr[k]=L[i];
        i++;
        k++;
    }
    while(j<n2){
        arr[k]=R[j];
        j++;
        k++;
    }
    free(L);
    free(R);
}
void mergeSort(int arr[],int left,int right){
    if(left<right){
        int mid=left+(right-left)/2;
        mergeSort(arr,left,mid);
        mergeSort(arr,mid+1,right);
        merge(arr,left,mid,right);
    }
}
int main(){
    int n,target_element;
    printf("enter the number of element you want in an array: ");
    scanf("%d",&n);
    if(n<10){
        printf("please enter the value greater than or equal to 10 ");
    }
    int * arr=(int*)malloc(n*sizeof(int));
    if(arr==NULL){
        printf("memory allocation failed ");
    }
    generateRandomArray(arr,n);
    mergeSort(arr,0,n-1);
    int low=0;int high=n-1;
    int target_element;
    printf("enter target element");
    scanf("%d",&target_element);
    clock_t start=clock();
    for(int i=0;i<=10000;i++){
        binary_search_recursive(arr,n,target_element,low,high);
    }
    clock_t end=clock();
    double time_taken=((double)(end-start))/CLOCKS_PER_SEC/1000.0;
    printf("time taken to sort %d elements : %f seconds\n",n,time_taken);
    free(arr);
    return 0;
}