//
// Created by chenwang on 24-9-24.
//
//#include<iostream>
//using namespace std;
//
//
//int main(){
//    int n;
//    int triangle[101][101];
//    int *maxSum;
//    cin>>n;
//    for(int i=1;i<=n;i++){
//        for(int j=1;j<=i;j++){
//            cin>>triangle[i][j];
//        }
//    }
//    maxSum=triangle[n];
//    for(int i=n-1;i>=1;i--){
//        for(int j=1;j<=i;j++){
//            maxSum[j]=max(maxSum[j],maxSum[j+1])+triangle[i][j];
//        }
//    }
//   cout<<maxSum[1];
//
//
//
//    return 0;
//}
#include<iostream>
#include<cstring>
using namespace std;
int maxsum[101][101];
int triangle[101][101];
int n;
int maxSum(int i,int j){
   if(maxsum[i][j]!=-1)return maxsum[i][j];
   if(i==n)maxsum[i][j]=triangle[i][j];
   else{
       int x= maxSum (i+1,j);
       int y= maxSum (i+1,j+1);
       maxsum[i][j]=max(x,y)+triangle[i][j];
   }
   return maxsum[i][j];
}

int main(){
    memset(maxsum,-1,sizeof(maxsum));
    cin>>n;
    for(int i=1;i<=n;i++){
        for(int j=1;j<=i;j++){
            cin>>triangle[i][j];
        }
    }
    cout<<maxSum(1,1);
    return 0;
}