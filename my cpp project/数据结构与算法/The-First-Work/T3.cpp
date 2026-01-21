//
// Created by chenwang on 24-9-30.
//
#include<iostream>
#include<algorithm>
#include<climits>

using namespace std;

int Max (int a[], int k) {
    int max = - INT_MAX + 1;
    for( int i = 0; i < k; i ++ ) {
        if( a[ i ] >= max )max = a[ i ];
    }
    return max;
}

int Min (int a[], int k) {
    int min = INT_MAX;
    for( int i = 0; i < k; i ++ ) {
        if( a[ i ] <= min )min = a[ i ];
    }
    return min;
}

int main () {
    int n, k;
    cin >> n >> k;
    int *a = new int[1000001];
    int *max = new int[n - k + 2];
    int *min = new int[n - k + 2];
    for( int i = 0; i < n; i ++ ) {
        cin >> a[ i ];
    }
    int window[k];
    for( int i = 0; i < k; i ++ ) {
        window[ i ] = a[ i ];
    }
    int j = 0;
    max[ j ] = Max (window, k);
    min[ j ] = Min (window, k);
    for( int i = k; i < n; i ++ ) {
        int temp = window[ j % k ];
        window[ j % k ] = a[ i ];
        if( temp == max[ j ] ) {
            max[ j + 1 ] = Max (window, k);
            min[ j + 1 ] = min[ j ] >= a[ i ] ? a[ i ] : min[ j ];
        } else if( temp == min[ j ] ) {
            min[ j + 1 ] = Min (window, k);
            max[ j + 1 ] = max[ j ] >= a[ i ] ? max[ j ] : a[ i ];
        } else {
            max[ j + 1 ] = max[ j ] >= a[ i ] ? max[ j ] : a[ i ];
            min[ j + 1 ] = min[ j ] >= a[ i ] ? a[ i ] : min[ j ];
        }
        j ++;
    }
    j ++;
    for( int i = 0; i < j; i ++ ) {
        cout << min[ i ] << " ";
    }
    cout << endl;
    for( int i = 0; i < j; i ++ ) {
        cout << max[ i ] << " ";
    }


    delete a;
    delete min;
    delete max;
    return 0;
}