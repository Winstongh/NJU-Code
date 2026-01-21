//
// Created by chenwang on 24-9-30.
//
#include<iostream>
#include<stack>
using namespace std;

string func(string& s,int &loc){
    stack<char> t;
    t. push (s[loc]);
    int index=loc;//记录操作到了哪个元素
    bool type;
    if(s[loc]=='('){
        type=1;
    }else{
        type=0;
    }

    if(type){
        //往右走
        index+=1;
        while(!t.empty()){
            if(s[index]=='(')t. push (s[index]);
            else{
                t.pop();
            }
            index++;

            if(index>=s.length())index--;
        }
    }else{
        //往左走
        index-=1;
        while(!t.empty()){
            if(s[index]==')')t. push (s[index]);
            else{
                t.pop();
            }
            index--;
        }
    }
    if(index>loc){
        string s1=s. substr (0,loc);
        string s2=s. substr (index);
        s=s1+s2;
        loc=loc;
    }else{
        string s1=s. substr (0,index+1);
        string s2=s. substr (loc+1);
        s=s1+s2;
        loc=index+1;
    }
    return s;
}

int main(){
    int n,m,p;
    cin>>n>>m>>p;
    string s;
    string op;
    cin>>s;
    cin>>op;
    p-=1;
    for(int i=0;i<op.length();i++){
        if(op[i]=='R'){
            p+=1;
        }else if(op[i]=='L'){
            p-=1;
        }else if(op[i]=='D'){
            s=func(s,p);
        }
    }
    cout<<s;
    return 0;
}