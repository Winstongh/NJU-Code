//
// Created by chenwang on 24-11-10.
//
#include<bits/stdc++.h>
using namespace std;
int main() {
    int count;
    cin >> count;
    for (int i = 0; i < count; i++) {
        int n;
        string s;
        cin >> n >> s;
        bool issquare = false;
        int row;
        for (int i = 1; i * i <= n; i++) {
            if (i * i == n) {
                row = i;
                issquare = true;
                break;
            }
        }
        if (!issquare) {
            cout << "No" << endl;
            continue;
        }
        for (int i = 0; i < row; i++) {
            for (int j = 0; j < row; j++) {
                if (i == 0 || j == 0 || i == row - 1 || j == row - 1) {
                    if (s[i * row + j] != '1') {
                        issquare = false;
                        break;
                    }
                } else {
                    if (s[i * row + j] == '1') {
                        issquare = false;
                        break;
                    }
                }
            }
            if (!issquare)break;
        }
        if (issquare) {
            cout << "Yes" << endl;
        } else {
            cout << "No" << endl;
        }
    }
    return 0;
}
// 64 位输出请用 printf("%lld")