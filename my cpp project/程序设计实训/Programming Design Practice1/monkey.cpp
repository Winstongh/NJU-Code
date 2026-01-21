//
// Created by chenwang on 24-9-3.
//
#include<iostream>

using namespace std;

int func (int num, int n, int record) {
    if( num <= 0 )return 0;
    if( record == n + 2 )return 1;
    if( num % n == 1 ) {
        return func (num - 1 - num / n, n, record + 1);
    }
    return 0;
}

int main () {
    int n;
    cin >> n;
    int num;
    num = n + 1;
    int a = 0;
    while ( a == 0 ) {
        a = func (num, n, 1);
        if( a == 0 ) {
            num ++;
        }
    }
    cout << num;
    return 0;
}
//int main(){
//    int n;
//    cin>>n;
//    int k=n;
//    int num=n;
//    if(n==2){
//        cout<<"7";
//        return 0;
//    }
//    while(k>1){
//        num*=n;
//        k--;
//    }
//    cout<<num-n+1;
//    return 0;
//}