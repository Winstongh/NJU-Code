#include<bits/stdc++.h>

using namespace std;

int main () {
    string s;
    string t;
    cin>>s;
    int num1 = 0, num2 = 0;
    float res = 0;
    for( int i = 0; i < s . length (); i ++ ) {
        int k = 0;
        if( s[ i ] >= '0' && s[ i ] <= '9' ) {
            num1 += s[ i ] - '0';
            for( int j = i;; j ++ ) {
                if( s[ j ] >= '0' && s[ j ] <= '9' ) {
                    num1 += num1 * 10 + s[ j ] - '0';
                } else {
                    i = j;
                    for( k = j + 1;; k ++ ) {
                        if( s[ k ] >= '0' && s[ k ] <= '9' )num2 += num2 * 10 + s[ k ] - '0';
                        else break;
                    }
                    break;
                }
            }
            switch (s[ i ]) {
                case '+':
                    res += num1 + num2;
                    break;
                case '-':
                    res += num1 - num2;
                    break;
                case '*':
                    res += num1 * num2;
                    break;
                case '/':
                    res += num1 / num2;
                    break;
            }
            i = k;
            if( s[ i ] != '+' && s[ i ] != '*' && s[ i ] != '/' && s[ i ] != - '-' ) {
                cout << "XXX";
                return 0;
            }
        }
        }
            cout << res;
            return 0;
        }
