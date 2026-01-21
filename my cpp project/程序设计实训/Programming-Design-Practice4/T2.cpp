//
// Created by chenwang on 24-10-8.
//
#include<bits/stdc++.h>

using namespace std;
vector<int> len (60);
int cnt;
int sum;//总长度
int group;//当前长度的目标组数
bool flag=false;//该长度是否满足的标志
bool vis[65];//判断该木棒有没有使用过
int target;
//tot:现在组成了多少组木棒
//last:上一次使用的木棒的索引
//rest:当前还剩下多长的木棒需要组合成目标长度
void dfs (int tot, int last, int rest) {

    if( rest == 0 ) { //当前的木棒拼成了想要的长度
        tot++;
        if( tot == group ) { //所有木棒都拼成了
            flag = true;
            return;
        }
        int k;
        for( k = 0; k < cnt; k ++ ) { //找一个还没用的最长的木棒
            if( ! vis[ k ] )break;
        }
        vis[ k ] = 1;
        dfs (tot , k, target - len[ k ]);
        vis[ k ] = 0;
        if(flag)return;
    }




    int l = last , r = cnt-1, mid;
    while ( l < r ) {
        mid = (l + r) / 2;
        if( len[ mid ] <= rest ) r = mid;
        else l = mid + 1;
    } //二分查找第一个小于等于rest的位置
    for( int i = l; i < cnt; i ++ ) { //注意木棒是从大到小排序
        if( vis[ i ] )continue;
        vis[ i ] = 1;
        dfs (tot, i, rest - len[ i ]);
        vis[ i ] = 0; //这个位置还可以剪枝，跳过部分i
        for(int j=i+1;;j++){
            if(len[i]!=len[j]){
                i=j-1;
                break;
            }
        }
        if(flag)return;
        if(i==cnt-1)return;
    }
}


int main () {

    int n;
    cin >> n;
    while ( n != 0 ) {

        cnt=n;
        sum = 0;
        //输入
        for( int i = 0; i < n; ++ i ) {
            cin >> len[ i ];
            sum += len[ i ];
        }
        //排序
        sort (len . begin (), len . begin()+n, greater<int> ());
        //求最小长度
        for( int i = len[ 0 ]; i <= sum; i ++ ) {
            if( sum % i != 0 )continue;
            memset(vis,0,sizeof(vis));
            group=sum/i;
            target=i;
            dfs(0,0,i);
            if( flag ){
                cout<<i<<endl;
                break;
            }
        }

        flag=false;
        cin >> n;


    }


    return 0;
}