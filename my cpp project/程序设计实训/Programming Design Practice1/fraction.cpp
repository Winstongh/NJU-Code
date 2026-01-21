//
// Created by chenwang on 24-9-3.
//
//
// Created by chenwang on 24-8-9.
//
#include <iostream>
using namespace std;

int gcd(int a,int b){
    if(b==0)return a;
    return gcd(b,a%b);
}
int main(){
    int tongji=0;
    int n;
    cin>>n;
    int num[601];
    for(int i=0;i<n;i++){
        cin>>num[i];
    }
    for(int i=0;i<n;i++){
        for(int j=i+1;j<n;j++){
            if(gcd(num[i],num[j])==1)tongji++;
        }
    }
    cout<< tongji;
    return 0;
}