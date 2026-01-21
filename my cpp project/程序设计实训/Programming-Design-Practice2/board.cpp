//
// Created by chenwang on 24-9-10.
//
#include<iostream>
#include <iomanip>
#include <cstring>
#include<cmath>
#include <climits>

using namespace std;
#define MAX 100000

int board[9][9];
int sum[9][9];
int record[15][9][9][9][9];


int return_sum (int x1, int y1, int x2, int y2) {
    return sum[ x2 ][ y2 ] - sum[ x1 - 1 ][ y2 ] - sum[ x2 ][ y1 - 1 ] + sum[ x1 - 1 ][ y1 - 1 ];
}

int mse (int n, int x1, int y1, int x2, int y2) {
    int res, col, row, res1, res2,Min = 10000000;


    if( record[ n ][ x1 ][ y1 ][ x2 ][ y2 ] != - 1 )return record[ n ][ x1 ][ y1 ][ x2 ][ y2 ];
    if( n == 1 ) {
        res = return_sum (x1, y1, x2, y2);
        record[ n ][ x1 ][ y1 ][ x2 ][ y2 ] = res * res;
        return res * res;
    }
    if( x2- x1+ y2- y1< n - 1 )return record[ n ][ x1 ][ y1 ][ x2 ][ y2 ]=MAX;
        //横着切
        for( col = x1; col < x2; col ++ ) {
            res2 = return_sum (col + 1, y1, x2, y2);
            res1 = return_sum (x1, y1, col, y2);

            res = min (mse (n - 1, col + 1, y1, x2, y2) + res1 * res1, mse (n - 1, x1, y1, col, y2) + res2 * res2);
            if( Min > res )Min = res;
        }
    //竖着切
    for( row = y1; row < y2; row ++ ) {
        res1 = return_sum (x1, y1, x2, row);
        res2 = return_sum (x1, row + 1, x2, y2);
        res = min (mse (n - 1, x1, row + 1, x2, y2) + res1 * res1, mse (n - 1, x1, y1, x2, row) + res2 * res2);
        if( Min > res )Min = res;
    }
    record[ n ][ x1 ][ y1 ][ x2 ][ y2 ] = Min;
    return Min;
}


int main () {
    //读入数据
    int n;
    memset (record, - 1, sizeof (record));
    memset (sum, 0, sizeof (sum));
    cin >> n;
    for( int i = 1; i <= 8; i ++ ) {
        for( int j = 1, rowsum = 0; j <= 8; j ++ ) {
            cin >> board[ i ][ j ];
            rowsum += board[ i ][ j ];
            sum[ i ][ j ] += rowsum + sum[ i - 1 ][ j ];
        }
    }

    double result = n * mse (n, 1, 1, 8, 8) - sum[ 8 ][ 8 ] * sum[ 8 ][ 8 ];
    cout << fixed << setprecision (3) << sqrt (result / (n * n)) << endl;
    return 0;
}