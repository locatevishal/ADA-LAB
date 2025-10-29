#include<stdio.h>
int fibbonacci(int n,int memo[]){
    if(n==1 || n==2 ){
        return n-1;
    }
    if(memo[n]!=-1){
        return memo[n];
    }
    memo[n]=fibbonacci(n-1,memo)+fibbonacci(n-2,memo);

    return memo[n];
}

int main(){
    int n;
    printf("enter n for you want to find nth fibbonacci number : ");
    scanf("%d",&n);
    int memo[n+1];
    for(int i=0;i<=n;i++){
         memo[i]=-1;
    }
    int number=fibbonacci(n,memo);
    printf("%d fibbonacci number is %d",n,number);
}