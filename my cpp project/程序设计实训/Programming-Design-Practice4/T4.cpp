//
// Created by chenwang on 24-10-8.
//
#include<bits/stdc++.h>

using namespace  std;

int direct[4][2]={{-1,0},{1,0},{0,-1},{0,1}};//北2，南8，西1，东4
bool isWall[51][51][4]={0};//默认都无墙
bool vis[51][51]={0};
int maxArea=1;
int tot=0;
int m,n;
int dir[5]={1,0,3,2};



void dfs(int cur_x,int cur_y,int &t_maxArea){
    vis[cur_x][cur_y]=1;
    for(int i=0;i<4;i++){
        int next_x=cur_x+direct[i][0];
        int next_y=cur_y+direct[i][1];
        if(next_x<1||next_y<1||next_x>m||next_y>n)continue;
        if(!isWall[next_x][next_y][dir[i]]&&!vis[next_x][next_y]){
            t_maxArea++;
            dfs(next_x,next_y,t_maxArea);
        }
    }
    return;
}

int main(){

    cin>>m>>n;
    vector<vector<int>> map(m+2,vector<int>(n+2));
    for(int i=1;i<=m;i++){
        for(int j=1;j<=n;++j){
            cin>>map[i][j];
            isWall[i][j][1]=map[i][j]&(1<<3);//南
            isWall[i][j][0]=map[i][j]&(1<<1);//北
            isWall[i][j][2]=map[i][j]&(1);//西
            isWall[i][j][3]=map[i][j]&(1<<2);//东
        }
    }
    for(int i=1;i<=m;i++){
        for(int j=1;j<=n;j++){
            int t_maxArea=1;
            if(vis[i][j])continue;
            dfs(i,j,t_maxArea);
            maxArea=max(maxArea,t_maxArea);
            ++tot;
        }
    }
    cout<<tot<<endl;
    cout<<maxArea;
    return 0;
}