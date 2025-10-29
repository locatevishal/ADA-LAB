#include<stdio.h>

int fibbonacci (int n){
    if(n==1 || n==2){
        return n-1;
    }
    else{
        return fibbonacci(n-1)+fibbonacci(n-2);
    }
}
int main(){
    int n;
    printf("enter the value of n for you want to calculate fibonnaci number : ");
    scanf("%d",&n);
    int number=fibbonacci(n);
    printf("%d fibbonacci number is %d ",n,number);
    return 0;
}