#include<bits/stdc++.h>
using namespace std;

bool vis[101][101]={0};

struct node{
    int x;
    int y;
    int value;
    node(int m,int n,int v){
        x=m;
        y=n;
        value=v;
    }
};

queue<node> q;

void q_push(int board[][101],int x,int y){

}

int main(){
    int m,n;
    cin>>m>>n;
    int board[101][101]={0};

    for(int i=0;i<m;i++){
        for(int j=0;j<n;j++){
            cin>>board[i][j];
        }
    }
    int res=INT_MAX;
    bool isfind=false;
    int cur_x=0,cur_y=0;
    int value=0;
    q.push(node(0,0,board[0][0]));
    vis[0][0]=1;
    int step=0;
    int count=0;
    while(!q.empty()){
        //当前节点
        node t=q.front();
        cur_x=t.x;
        cur_y=t.y;
        value=t.value;
        if(count!=0)step++;
        //判断有没有到达终点
        if(cur_x==m-1&&cur_y==n-1){
            isfind=true;
            res=min(res,value);
            count++;
        }
        if(step>20)break;
        if(cur_y+1<n&&board[cur_x][cur_y+1]!=0){
            q.push(node(cur_x,cur_y+1,value+board[cur_x][cur_y+1]));
        }
        if(cur_x+1<m&&board[cur_x+1][cur_y]!=0){
            q.push(node(cur_x+1,cur_y,value+board[cur_x+1][cur_y]));
        }
        q.pop();
    }
    if(isfind){
        cout<<res;
    }else{
        cout<<"0";
    }
    return 0;
}
// 64 位输出请用 printf("%lld")