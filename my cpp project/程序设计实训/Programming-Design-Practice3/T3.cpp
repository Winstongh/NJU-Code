//
// Created by chenwang on 24-9-24.
//
#include<iostream>
#include<string>
using namespace std;

int distance(string a,string b){
    int len1=a.length();
    int len2=b.length();
    int dis[len1+1][len2+1];
    for(int i=0;i<=len1;i++)dis[i][0]=i;
    for(int j=0;j<=len2;j++)dis[0][j]=j;
    for(int i=1;i<=len1;i++){
        for(int j=1;j<=len2;j++){
            if(a[i-1]==b[j-1])dis[i][j]=dis[i-1][j-1];
            else{
                dis[i][j]=min(min(dis[i-1][j],dis[i][j-1]),dis[i-1][j-1])+1;
            }
        }
    }
    return dis[len1][len2];
}

int main(){
    int n;
    cin>>n;
    string a,b;
    for(int i=1;i<=n;i++){
        cin>>a>>b;
        cout<<distance(a,b)<<endl;
    }
    return 0;
}