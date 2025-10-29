#include<stdio.h>

int fibbonacci(int n){
    if(n==1 || n==2){
        return n-1;
    }
    int n1=0;int n2=1;
    int next_term;
    for(int i=3;i<=n;i++){
        next_term=n1+n2;
        n1=n2;
        n2=next_term;
    }
    return next_term;
}
int main(){
    int n;
    printf("enter the n for you want to calculate fibbonacci number ");
    scanf("%d",&n);
    int number=fibbonacci(n);
    printf("%d fibbonacci number is %d",n,number);
}