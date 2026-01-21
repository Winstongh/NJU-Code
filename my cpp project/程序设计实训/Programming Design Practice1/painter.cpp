//////
////// Created by chenwang on 24-9-3.
//////
////
////#include <iostream>
////
////using namespace std;
////
////void change(int map[][16],int x, int y,int mapSize){
////    if(x<0||y<0||x>mapSize||y>mapSize)return;
////    if(map[x][y]==0){
////        map[x][y]=1;
////    }else{
////        map[x][y]=0;
////    }
////}
////
////void change_color( int map[][16], int x, int y ,int mapSize) {
////    change(map,x,y,mapSize);
////    change(map,x-1,y,mapSize);
////    change(map,x+1,y,mapSize);
////    change(map,x,y-1,mapSize);
////    change(map,x,y+1,mapSize);
////}
////
////int main () {
////    int n;
////    cin >> n;
////    char c_map[16][16];
////    int map[16][16]={0};
////    int copy_map[16][16]={0};
////    int totalSizze=1;
////
////    for ( int i = 0; i < n; i ++ ) {
////        for ( int j = 0; j < n; j ++ ) {
////            cin >> c_map[ i ][ j ];
////        }
////        totalSizze*=2;
////    }
////
////    for ( int i = 0; i < n; i ++ ) {
////        for ( int j = 0; j < n; j ++ ) {
////            if(c_map[i][j]=='y'){
////                map[i][j]=1;
////                copy_map[i][j]=1;
////            }else{
////                map[i][j]=0;
////                copy_map[i][j]=0;
////            }
////        }
////    }
////
////    int totalNum[32769] = {0};
////    //对第一排
////    for ( int i = 0; i < n; i ++ ) { //对第一排的每个格子
////        change_color(map,0,0,n-1);
////    }
////    return 0;
////}
////#include <iostream>
////#include <vector>
////#include <climits>
////
////using namespace std;
////
////int n;
////vector<vector<char>> wall;
////
////// 翻转砖块的颜色（黄变白，白变黄）
////void flip(int &mask, int j) {
////    mask ^= (1 << j);
////}
////
////// 计算最小操作次数
////int solve() {
////    int minOps = INT_MAX;
////
////    // 枚举第一行的所有涂画情况
////    for (int firstRowOps = 0; firstRowOps < (1 << n); ++firstRowOps) {
////        vector<int> mask(n);
////        int ops = 0;
////
////        // 将墙壁转换为行的状态
////        for (int i = 0; i < n; ++i) {
////            for (int j = 0; j < n; ++j) {
////                if (wall[i][j] == 'w') {
////                    mask[i] |= (1 << j);
////                }
////            }
////        }
////
////        // 执行第一行的涂画
////        int curMask = firstRowOps;
////        ops += __builtin_popcount(curMask);
////        mask[0] ^= curMask;
////
////        for (int j = 0; j < n; ++j) {
////            if (curMask & (1 << j)) {
////                if (j > 0) flip(mask[0], j - 1);
////                if (j < n - 1) flip(mask[0], j + 1);
////                if (n > 1) flip(mask[1], j);
////            }
////        }
////
////        // 逐行计算涂画情况
////        for (int i = 1; i < n; ++i) {
////            curMask = mask[i - 1];
////            ops += __builtin_popcount(curMask);
////            mask[i] ^= curMask;
////
////            for (int j = 0; j < n; ++j) {
////                if (curMask & (1 << j)) {
////                    if (j > 0) flip(mask[i], j - 1);
////                    if (j < n - 1) flip(mask[i], j + 1);
////                    if (i < n - 1) flip(mask[i + 1], j);
////                }
////            }
////        }
////
////        // 检查最后一行是否全部为黄色
////        if (mask[n - 1] == 0) {
////            minOps = min(minOps, ops);
////        }
////    }
////
////    return minOps == INT_MAX ? -1 : minOps;
////}
////
////int main() {
////    cin >> n;
////    wall = vector<vector<char>>(n, vector<char>(n));
////
////    for (int i = 0; i < n; ++i) {
////        for (int j = 0; j < n; ++j) {
////            cin >> wall[i][j];
////        }
////    }
////
////    int result = solve();
////    if (result == -1) {
////        cout << "inf" << endl;
////    } else {
////        cout << result << endl;
////    }
////
////    return 0;
////}
//#include <iostream>
//#include <climits>
//
//using namespace std;
//
//int n;
//char wall[50][50]; // 假设 n 的最大值为 50
//
//// 翻转砖块的颜色（黄变白，白变黄）
//void flip(int &mask, int j) {
//    mask ^= (1 << j);
//}
//
//// 计算最小操作次数
//int solve() {
//    int minOps = INT_MAX;
//
//    // 枚举第一行的所有涂画情况
//    for (int firstRowOps = 0; firstRowOps < (1 << n); ++firstRowOps) {
//        int mask[50] = {0}; // 使用数组代替 vector
//        int ops = 0;
//
//        // 将墙壁转换为行的状态
//        for (int i = 0; i < n; ++i) {
//            for (int j = 0; j < n; ++j) {
//                if (wall[i][j] == 'w') {
//                    mask[i] |= (1 << j);
//                }
//            }
//        }
//
//        // 执行第一行的涂画
//        int curMask = firstRowOps;
//        ops += __builtin_popcount(curMask);
//        mask[0] ^= curMask;
//
//        for (int j = 0; j < n; ++j) {
//            if (curMask & (1 << j)) {
//                if (j > 0) flip(mask[0], j - 1);
//                if (j < n - 1) flip(mask[0], j + 1);
//                if (n > 1) flip(mask[1], j);
//            }
//        }
//
//        // 逐行计算涂画情况
////        for (int i = 1; i < n; ++i) {
////            curMask = mask[i - 1];
////            ops += __builtin_popcount(curMask);
////            mask[i] ^= curMask;
////
////            for (int j = 0; j < n; ++j) {
////                if (curMask & (1 << j)) {
////                    if (j > 0) flip(mask[i], j - 1);
////                    if (j < n - 1) flip(mask[i], j + 1);
////                    if (i < n - 1) flip(mask[i + 1], j);
////                }
////            }
////        }
//
//        // 检查最后一行是否全部为黄色
//        if (mask[n - 1] == 0) {
//            minOps = min(minOps, ops);
//        }
//    }
//
//    return minOps == INT_MAX ? -1 : minOps;
//}
//
//int main() {
//    //输入
//    cin >> n;
//
//    for (int i = 0; i < n; ++i) {
//        for (int j = 0; j < n; ++j) {
//            cin >> wall[i][j];
//        }
//    }
//    //调用函数
//    int result = solve();
//
//    //输出
//    if (result == -1) {
//        cout << "inf" << endl;
//    } else {
//        cout << result << endl;
//    }
//
//    return 0;
//}
#include <iostream>
#include <climits>
using namespace std;

int n;
char c_map[16][16];

void flip(int map[],int i,int j){
    map[i]^=(1<<j);
}

void change_map(int map[],int i,int j){
    if(j>0)flip(map,i,j-1);
    if(j<n-1)flip(map,i,j+1);
    if(i>0)flip(map,i-1,j);
    if(i<n-1)flip(map,i+1,j);
};

int painter(){

    int iwant=INT_MAX;
    for (int methods = 0; methods < (1<<n); methods++) {
        int map[16]={0};
        int result=0;

        for(int i = 0; i < n; i++) {
            for( int j = 0; j < n;  j++ ) {
                if(c_map[i][j]=='w'){
                    map[i]^=(1<<j);
                }
            }
        }
        int method=methods;
        map[0]^=methods;//第一行完成对应的方法

        //第一行涂画并对第二行翻转
        for( int j = 0; j < n; ++ j ) {
            if(methods&(1<<j)){
                change_map(map,0,j);
                result++;
            }
        }

        //剩下的每一行
        for(int i=1;i<n;i++){
            method=map[i-1];
            map[i]^=method;
            for(int j=0;j<n;j++){
                if(method&(1<<j)){
                    change_map(map,i,j);
                    result++;
                }
            }
        }
        if (map[n - 1] == 0) {
            iwant = min(result, iwant);
        }

    }
    return iwant==INT_MAX?-1:iwant;
}

int main(){
    cin >> n;
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            cin >> c_map[i][j];
        }
    }

    int result=painter();
    if(result==-1)cout<<"inf";
    else cout<<result;

    return 0;
}