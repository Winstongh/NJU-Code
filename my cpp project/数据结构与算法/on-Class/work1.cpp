//
// Created by chenwang on 24-10-10.
//
#include<bits/stdc++.h>
using namespace  std;

bool issame(vector<int> &asteroids){
    int sign;
    if(asteroids[0]>0){
        sign=1;
    }else{
        sign=-1;
    }
    for(int i=1;i<asteroids.size();i++){
        if(asteroids[i]*sign<0)return false;
    }
    return true;
}
int main(){
    vector<int> asteroids;
    int n;

    while(cin>>n){

        asteroids. push_back (n);
    }
    bool flag=false;
    while(!flag){
        for(int i=asteroids.size()-1;i>=0;i--){
            if(asteroids[i]*asteroids[i-1]<0){
                if(abs(asteroids[i])<abs(asteroids[i-1])){
                    asteroids.erase(asteroids.begin()+i);
                }
                else if(abs(asteroids[i])>abs(asteroids[i-1])){
                    asteroids.erase(asteroids.begin()+i-1);
                }
                else{
                    asteroids.erase(asteroids.begin()+i-1,asteroids.begin()+i);
                    i--;
                }
            }

        }
        if( issame(asteroids)){
            flag=true;
        }
    }

    for(int i=0;i<asteroids.size()-1;i++){
        cout<<asteroids[i]<<" ";
    }
    return 0;
}