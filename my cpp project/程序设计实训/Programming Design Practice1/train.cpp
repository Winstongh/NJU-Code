//
// Created by chenwang on 24-9-3.
//
#include<iostream>
using namespace std;

int main(){
    int a,n,m,x;
    cin>>a>>n>>m>>x;
    int up[16],down[16],in[16];
    int t=0;
    //第二站
    up[0]=a;
    in[0]=a;
    in[1]=a;
    while(true){
        up[1]=t;
        down[1]=t;
        for(int i=2;i<=n-2;i++){
            up[i]=up[i-1]+up[i-2];
            down[i]=up[i-1];
            in[i]=in[i-1]+up[i]-down[i];
        }
        if(in[n-2]==m)break;
        t++;
    }

    cout<<in[x-1];
    return 0;
}