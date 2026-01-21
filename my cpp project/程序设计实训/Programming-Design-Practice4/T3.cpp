//
// Created by chenwang on 24-10-8.
//
#include<bits/stdc++.h>

using namespace  std;



int main(){
    int n,k;
    cin>>n>>k;

    int time=0;
    queue<int> q;
    q.push(n);

    set<int> s;
    s. insert (n);

    while(!q.empty()){
        if(n==k){
            cout<<0;
            return 0;
        }
        int size=q.size();

        for(int i=0;i<size;i++){
            int cur = q.front();
            q.pop();

            vector<int> next{cur-1,cur+1,2*cur};
            for(int x:next){
                if(!s.count(x)&&x>=0&&x<=100000){
                    if(x==k){
                        cout<<time+1;
                        return 0;
                    }
                    s.insert(x);
                    q.push(x);
                }
            }
        }
        time++;
    }

}