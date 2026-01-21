//
// Created by chenwang on 24-10-15.
//
#include<bits/stdc++.h>

using namespace std;
int n;
int dis[28];
int g[28][28];
bool vis[28];
int prim () {
    fill(dis, dis + n, INT_MAX);
    fill(vis, vis + n, false);
    int res=0;
    dis[0]=0;
    vis[0]=1;
    for(int i = 0 ; i < n ;i++)dis[i] = min(dis[i],g[0][i]);

    for(int i=1;i<n;i++){
        int temp=101;
        int index=-1;
        //找到下一个节点
        for(int j=1;j<n;j++){
            if(!vis[j]&&dis[j]<temp){
                index=j;
                temp=dis[j];
            }
        }

        if(index==-1)return -1;
        vis[index]=true;
        res+=dis[index];
        dis[index]=0;

        for(int j = 1 ; j < n ; j++)dis[j] = min(dis[j],g[index][j]);
    }
    return res;

}
//A代表0，以此类推

int main () {

    cin >> n;
    while ( 1) {

        for (int i = 0; i < n; i++) fill(g[i], g[i] + 28, 101);
        //读入边
        for( int i = 0; i < n-1; i ++ ) {
            char s;
            int num;
            cin >> s >> num;
            while ( num != 0 ) {
                char temp1;
                int temp2;
                cin >> temp1 >> temp2;
                g[ s - 'A' ][ temp1 - 'A' ] = temp2;
                g[ temp1 - 'A' ][ s - 'A' ] = temp2;
                num --;
            }
        }

        cout<<prim()<<endl;
        cin >> n;
        if(n==0)break;
    }


    return 0;
}