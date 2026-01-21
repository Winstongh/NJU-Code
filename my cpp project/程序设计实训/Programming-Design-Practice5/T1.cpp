//
// Created by chenwang on 24-10-15.
//
#include<bits/stdc++.h>

using namespace std;

int k;
int la,lb;
int ia,ib;
int fa,fb;
int vis[100000];
int judge(){

    int dis,step;
    if(k%2==0){
        dis=(lb-la+k)%k;
        if(dis%2!=0)return -1;
        dis/=2;
        step=k/2;
    }else{

        dis=(lb-la+k)%k;
        if(dis%2==0)dis/=2;
        else dis=(dis+k)/2;
        step=k;
    }
    int iter=0;
    while(1){
        int t1=(dis-fa)%ia;
        int t2=(dis-fb)%ib;
        if(t1==t2&&t1==0)return dis;
        dis+=step;
        if(vis[t1]==t2)return -1;
        vis[t1]=t2;
        iter++;
        if(iter>1e6)return -1;
    }

}

int main(){
    memset(vis,-1,sizeof(vis));
    cin>>k>>la>>lb>>ia>>ib>>fa>>fb;
    int res=judge();
    if(res==-1)cout<<"no answer";
    else cout<<res;

    return 0;
}