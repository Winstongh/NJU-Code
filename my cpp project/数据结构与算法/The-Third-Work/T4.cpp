//
// Created by chenwang on 24-12-26.
//
#include<bits/stdc++.h>
using namespace std;

int main(){
    int dp[301][301];
    int n;
    cin>>n;
    int a[301];
    for(int i=1;i<=n;i++){
        cin>>a[i];
        dp[i][i]=0;
    }
    for(int i=1;i<n;i++){
        dp[i][i+1]=a[i]+a[i+1];
    }
    int sum[301][301]={0};
    for(int i=1;i<=n;i++){
        sum[i][i]=a[i];
        for(int j=i+1;j<=n;j++){
            sum[i][j]+=sum[i][j-1]+a[j];
        }
    }
    for (int len = 3; len <= n; len++) {
        for (int i = 1; i <= n - len + 1; i++) {
            int j = i + len - 1;
            dp[i][j]=INT_MAX;
            for(int k=i;k<j;k++){
                dp[i][j]=min(dp[i][j],(dp[i][k]+dp[k+1][j])+sum[i][j]);
            }
        }
    }

    cout<<dp[1][n];
    return 0;
}