//
// Created by chenwang on 24-12-26.
//
#include<bits/stdc++.h>
using namespace std;

int dp[101][101]={0};//前i种物品，容量为j

int main(){
    int n,v;//N,V 表示物品种数和背包容积
    cin>>n>>v;
    int val[101],w[101],s[101];
    for(int i=1;i<=n;i++){
        int a1,a2,a3;//体积、价值、数量
        cin>>a1>>a2>>a3;
        w[i]=a1;
        val[i]=a2;
        s[i]=a3;
    }
    for(int i=1;i<=n;i++){
        for(int j=1;j<=v;j++){
            if(w[i]<=j){
                for(int k=1;k<=s[i]&&j>=k*w[i];k++){
                    dp[i][j]=max(dp[i][j],dp[i-1][j-k*w[i]]+k*val[i]);
                }
                dp[i][j]=max(dp[i][j],dp[i-1][j]);
            }else{
                dp[i][j]=dp[i-1][j];
            }

        }
    }
    cout<<dp[n][v];
    return 0;
}