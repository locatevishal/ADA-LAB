#include<stdio.h>

int Fibbonacci(int n,int arr[]){
    if(n==1 || n==2) return n-1;
    arr[0]=0,arr[1]=1;
    for(int i=3;i<=n;i++){
        arr[i-1]=arr[i-2]+arr[i-3];
    }
    return arr[n-1];
}
int main(){
    int n;
    printf("enter the n for you want to calculate nth fibbonacci number:");
    scanf("%d",&n);
    int arr[n];
    int number=Fibbonacci(n,arr);
    printf("%d",number);
    return 0;

}