//
// Created by chenwang on 24-9-24.
//
#include<iostream>
#include<climits>
#include<vector>
int map[18][18];
using namespace std;


int main(){
    int n;
    cin>>n;
    vector<vector<int>> dp(1 << n, vector<int>(n, INT_MAX));
    for(int i=0;i<n;i++){
        for(int j=0;j<n;j++){
            cin>>map[i][j];
        }
    }
    dp[1][0]=0;
    for(int s=0;s<(1<<n);s++){
        for(int i=0;i<n;i++){
            if(dp[s][i]<INT_MAX){
                for (int j = 0; j < n; ++j) {
                    if ((s & (1 << j)) == 0) {
                        int new_s = s | (1 << j);
                        dp[new_s][j] = min(dp[new_s][j], dp[s][i] + map[i][j]);
                    }
                }
            }
        }
    }
    cout<<dp[(1<<n)-1][n-1];

    return 0;
}
