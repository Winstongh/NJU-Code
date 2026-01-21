//
// Created by chenwang on 24-9-3.
//
#include<iostream>
using namespace std;
int reverse_integer(int n) {
    int reversed=0;
    while (n!=0) {
        int digit=n%10;
        reversed=reversed*10+digit;
        n/=10;
    }
    return reversed;
}
int func_base(int num,int base){
    int a=0;
    int choice=3;
    while(choice>0){
        a+=num%base;
        a*=10;
        num=num/base;
        choice--;
    }
    return reverse_integer(a/=10);
}

int main(){
   int num=49;
   int base_9;
   int base_7;
   while(num<=342){
       base_7=func_base(num,7);
       base_9= func_base(num,9);
       if(base_7==reverse_integer(base_9))break;
       num++;
   }
   cout<<num<<endl;
   cout<<base_7<<endl;
   cout<<base_9;
    return 0;
}