//
// Created by chenwang on 24-10-15.
//
#include<bits/stdc++.h>

using namespace std;

int n,m;

int res[50001];

int main(){
    int index=1;
    while(1){
        cin>>n>>m;
        if(n==0&&m==0)return 0;
        memset(res,-1,sizeof(res));
        int s1,s2;
        int amount=0;
        int res_=0;
        for(int i=0;i<m;i++){
            cin>>s1>>s2;
            if(res[s1]==-1&&res[s2]==-1){
                res[s1]=amount;
                res[s2]=amount;
                amount++;
                res_++;
            }else if(res[s1]!=-1&&res[s2]==-1){
                res[s2]=res[s1];
            }else if(res[s1]==-1&&res[s2]!=-1){
                res[s1]=res[s2];
            }else {
                int temp1=min(res[s1],res[s2]);
                int temp2=max(res[s1],res[s2]);
                if(temp1==temp2)continue;
                for(int i=1;i<=n;i++){
                    if(res[i]==temp1){
                        res[i]=temp2;
                    }
                }
                res_--;
            }
        }
        for(int i=1;i<=n;i++){
            if(res[i]==-1)res_++;
        }
        cout<<"Case "<<index<<": "<<res_<<endl;
        index++;
    }

}
//错误样例
//4 3
//1 2
//3 4
//1 3
//0 0