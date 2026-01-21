//
// Created by chenwang on 24-8-9.
//
#include <iostream>
#include <string>
#include <vector>
#include <algorithm>

using namespace std;
typedef struct{
    char *name;
    int age;
}stu1,stu2;

int main(){
    stu1 stu3={"123",1};
    stu2 stu4={"123",1};
    cout<<stu4.name;
    stu1 s;
    return 0;
}