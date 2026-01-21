//
// Created by chenwang on 24-10-8.
//
#include<bits/stdc++.h>

using namespace std;

struct node {
    int x, y, tot; //坐标，步数
    bool jewel[7], enchantment; //找到的宝石类别，结界
    node (int xx, int yy) {
        tot=0;
        x = xx;
        y = yy;
        memset (jewel, 0, sizeof (jewel));
        enchantment = true;
    }
    node &operator=(const node& n) {
        if (this != &n) {
            for (int i = 0; i < 7; i++) {
                jewel[i] = n.jewel[i];
            }
            enchantment = n.enchantment;
            tot = n.tot;
            x = n.x;
            y = n.y;
        }
        return *this;
    }
    bool operator==(const node& n) const {
        if (x == n.x && y == n.y && tot == n.tot && enchantment == n.enchantment) {
            for (int i = 0; i < 7; i++) {
                if (jewel[i] != n.jewel[i]) {
                    return false;
                }
            }
            return true;
        }
        return false;
    }
};

int main () {
    int direct[4][2] = {{- 1, 0},{1,   0},{0,   - 1},{0,   1}};//北，南，西，东
    int T;
    cin >> T;
    for( int t = 1; t <= T; t ++ ) {
        //输入
        bool finish=false;//是否救出公主
        char board[202][202];//地图
        bool vis[205][205][33]={0};//是否访问过以及携带的宝石种类
        queue<node> que;
        vector<node> door;//传送门
        int r, c, k;
        cin >> r >> c >> k;
        //起点
        for( int i = 1; i <= r; i ++ ) {
            for( int j = 1; j <= c; j ++ ) {
                cin >> board[ i ][ j ];
                if( board[ i ][ j ] == 'S' ) {
                    que.push(node(i,j));
                }
                if(board[i][j]=='$'){
                    door. push_back (node(i,j));
                }
            }
        }

        while ( ! que . empty ()) {


            for( int i = 0; i < 4; i ++ ) {

                node start = que . front ();

                start . x += direct[ i ][ 0 ];
                start . y += direct[ i ][ 1 ];
                start . tot ++;

                //超出边界或者走到禁地
                if( start . x > r || start . x < 1 || start . y > c ||
                start . y < 1 ||board[ start . x ][ start . y ] == '#' )continue;

                //遇到传送门

                //遇到宝石
                if( '0' <= board[ start . x ][ start . y ] && board[ start . x ][ start . y ] <= '4' ) {
                    start.jewel[board[ start . x ][ start . y ]-'0']=true;
                }

                int get_jewel=0;
                int ss=0;

                //判断宝石数量和种类
                for(int i=0;i<k;i++){
                    if(start.jewel[i]){
                        get_jewel+=pow(2,i);
                        ss++;
                    }
                }
                if(vis[start.x][start.y][get_jewel])continue;
                if(ss>=k)start.enchantment=false;
                vis[start.x][start.y][get_jewel]=true;
                if( board[ start . x ][ start . y ] == '$' ) {

                    for(int e=0;e<door.size();e++){
                        if(door[e].x!=start.x||door[e].y!=start.y){
                            int temp_x=door[e].x;
                            int temp_y=door[e].y;
                            door[e]=start;
                            door[e].x=temp_x;
                            door[e].y=temp_y;
                            que.push(door[e]);
                        }
                    }
                }

                if(board[start.x][start.y]=='E'&&!start.enchantment){
                    finish=true;
                    cout<<start.tot<<endl;
                    break;
                }

                que.push(start);
            }

            if(finish)break;

            que.pop();
        }

        if(!finish)cout<<"oop!"<<endl;
    }

    return 0;
}
