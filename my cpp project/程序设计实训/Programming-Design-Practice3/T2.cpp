//
// Created by chenwang on 24-9-24.
//
#include<iostream>
#include<cstring>
using namespace std;
int flag[10086]={0};



int main(){
    flag[0]=1;
    int n;
    cin>>n;
    int num[10086];
    for(int i=0;i<n;i++)cin>>num[i];

    for(int i=1;i<n;i++){
        int max=-1;
        for(int j=i-1;j>=0;j--){
            if(num[i]<=num[j]&&flag[j]>=max){
                max=flag[j];
            }
        }
        if(max==-1)max=0;
        flag[i]=max+1;
    }
    cout<<flag[n-1];
    return 0;
}