//
// Created by chenwang on 24-9-10.
//
#include<iostream>
#include <algorithm>
#include<vector>
#include<cmath>
using namespace std;
vector<int> res;
int arrayToNum(int arr[],int n){
    int num=0;
    for(int i=1;i<=n;i++)num+=arr[i]*pow(10,n-i);
    return num;
}

void swap(int &a,int &b){
    int temp=a;
    a=b;
    b=temp;
}

//void downswap(int *s1,int *s2,int n){
//    int *p=s1-1;
//    int temp;
//    for(int i=0;i<n;i++){
//        swap(s1,p);
//        s1--;
//        p--;
//    }
//}
//
//void upswap(int *s1,int *s2,int n){
//    int *p=s1+1;
//    int temp;
//    for(int i=0;i<n;i++){
//        swap(s1,p);
//        s1++;
//        p++;
//    }
//}

void out(int a[],int start,int end) {
    if(start==end){
        bool isPrint=false;
        for(int i=1;i<=end;i++){
            if(a[i]==2&&(a[i+1]==1||a[i-1]==1)){
                isPrint=true;
                break;
            }
        }
        if(isPrint){
            res. push_back (arrayToNum (a,end));
        }

    }else{
        for(int i=start;i<=end;i++){
            swap(a[i],a[start]);
            out(a,start+1,end);
            swap(a[start],a[i]);
        }
    }
}

int main(){
    int n;
    cin>>n;
    int a[n+2];

    for(int i=1;i<=n;i++){
        a[i]=i;
    }
    a[0]=0;
    a[n+1]=0;
    out(a,1,n);
    sort(res.begin(),res.end());
    for (int num : res) {
        cout << num << endl;
    }

    return 0;
}