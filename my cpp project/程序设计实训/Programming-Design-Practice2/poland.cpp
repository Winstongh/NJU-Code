//
// Created by chenwang on 24-9-10.
//
#include<iostream>
#include<stack>
#include<iomanip>
using namespace std;

double exp () {
    char s[10086];
    cin >> s;
    switch (s[ 0 ]){
        case '+':
            return exp () + exp ();
        case '-':
            return exp () - exp ();
        case '*':
            return exp () * exp ();
        case '/':
            return exp () / exp ();
        default:return atof(s);
    }

}

int main () {
    cout << fixed << setprecision(1) <<exp();
    return 0;
}