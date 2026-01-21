//
// Created by chenwang on 24-10-15.
//
#include <iostream>
#include <cstring>
#include <string>
#include<queue>

using namespace std;

int n,m;

int indegree[27];//每个点的入度

queue<char> q;

int topoSort(int board[][27]){
    while(!q.empty()){
        q.pop();
    }
    int temp[27];
    int flag=1;
    int e;//m
    int index;//p

    for(int i=0;i<n;i++)temp[i]=indegree[i];

    for(int i=0;i<n;i++){
        //找到入度为0的点
        e=0;
        for(int j=0;j<n;j++){
            if(temp[j]==0){
                e++;
                index=j;
            }
        }

        if(e==0)return 0;//有环
        if(e>1)flag= -1;//无序
        temp[index]=-1;

        q.push(index+'A');

        for(int j=0;j<n;j++){
           if(board[index][j]==1)temp[j]--;
        }

    }
    return flag;
}



int main(){

    while(1){
        int board[27][27];//A是0
        cin>>n>>m;

        if(m==0&&n==0)break;

        while(!q.empty())q.pop();
        memset(board,0,sizeof(board));
        memset(indegree,0,sizeof(indegree));
        //输入
        int count=0;
        bool inconsistent = false;

        for(int j=0;j<m;j++){

            char ch1,ch2,ch3;
            cin>>ch1>>ch2>>ch3;
            count++;

            if(board[ch3-'A'][ch1-'A']==1){
                cout<<"Inconsistency found after "<<count<<" relations."<<endl;
                inconsistent = true;
                break;
            }

            if(board[ch1-'A'][ch3-'A']==0){
                board[ch1-'A'][ch3-'A']=1;//ch1指向出ch3
                indegree[ch3-'A']++;
            }

            int flag=topoSort(board);


            if(flag==1){
                string s;
                while(!q.empty()){
                    s. push_back (q.front());
                    q.pop();
                }

                cout<<"Sorted sequence determined after "<<count<<" relations: "<<s<<"."<<endl;
                inconsistent = true;
                break;
            }
            else if(flag==0){
                cout<<"Inconsistency found after "<<count<<" relations."<<endl;
                inconsistent = true;
                break;
            }
            else if(j==m-1){
                cout<<"Sorted sequence cannot be determined."<<endl;
            }
        }

        if (inconsistent) {
            for (int k = count; k < m; k++) {
                string discard;
                cin >> discard;
            }
        }

    }

    return 0;
}