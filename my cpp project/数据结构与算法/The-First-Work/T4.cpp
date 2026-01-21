//
// Created by chenwang on 24-10-1.
//
#include<iostream>
#include<stack>
#include <unordered_map>
#include<vector>
#include<cmath>
using namespace std;
unordered_map<char,int> isp,icp;

void init(){
    isp['#'] = 0;
    isp['^'] = 5;
    isp['('] = 1;
    isp['*'] = 5;
    isp['/'] = 5;
    isp['%'] = 5;
    isp['+'] = 3;
    isp['-'] = 3;
    isp[')'] = 7;
    icp['#'] = 0;
    icp['^'] = 6;
    icp['('] = 7;
    icp['*'] = 4;
    icp['/'] = 4;
    icp['%'] = 4;
    icp['+'] = 2;
    icp['-'] = 2;
    icp[')'] = 1;
}

string postfix(string s){
    string pf;
    stack<char> t;
    char ch='#';//读入操作符
    char op;//栈顶操作符
    t.push(ch);
    int i=0;
    while(i<s.length()){
        if(s[i]=='+'||s[i]=='-'||s[i]=='*'||s[i]=='/'||s[i]=='^'||s[i]=='('||s[i]==')'){
            ch=s[i];
            op=t.top();
            if(icp[ch]==1){
                while(op!='('){
                    pf+=op;
                    t.pop();
                    op=t.top();
                }
                i++;
                t.pop();
                continue;
            }//出现右括号
            if(icp[ch]>isp[op] ){
                t.push(ch);
                i++;
            }//进栈
            else if(icp[ch]<isp[op]){
                while(icp[ch]<isp[op]){
                    t.pop();
                    pf+=op;
                    op=t.top();
                }
                t.push(ch);
                i++;
            }else{
                t.pop();
                i++;
                if(op=='(')ch=s[i];
            }
        }else{
            pf+=s[i];
            i++;
        }
    }
    while(t.top()!='#'){
        pf+=t.top();
        t.pop();
    }
    return pf;
}

vector<string> print1(vector<string> t){
    string s=t[0];
    vector<string> new_s;
    string k;
    int i=0;
    for(;i<s.length();i++){
        if(s[i]=='+'||s[i]=='-'||s[i]=='*'||s[i]=='/'||s[i]=='^'){
            switch(s[i]){
                case '*':
                    k= to_string ((s[i-1]-'0')*(s[i-2]-'0'));
                    break;
                case '+':
                    k= to_string ((s[i-1]-'0')+(s[i-2]-'0'));
                    break;
                case '/':
                    k= to_string ((s[i-2]-'0')/(s[i-1]-'0'));
                    break;
                case '-':
                    k= to_string ((s[i-2]-'0')-(s[i-1]-'0'));
                    break;
                case '^':k= to_string (int(pow(s[i-2]-'0',s[i-1]-'0')));
            }
            break;
        }
    }
    for(int j=0;j<s.length();j++){
        if(j!=(i-1)&&j!=i&&j!=i-2){
            string temp;
            temp+=s[j];
            new_s. push_back (temp);
        }else if(j==i-2){
            new_s. push_back (k);
        }
    }
    for(int j=0;j<new_s.size();j++){
        cout<<new_s[j]<<" ";
    }
    cout<<endl;
    return new_s;
}

vector<string> print2(vector<string> s){
    vector<string> new_s;
    string k;
    int i=0;
    for(;i<s.size();i++){
        if(s[i]=="+"||s[i]=="-"||s[i]=="*"||s[i]=="/"||s[i]=="^"){
            char temp=s[i][0];
            switch(temp){
                case '*':
                    k= to_string ((stoi(s[i-1]))*(stoi(s[i-2])));
                    break;
                case '+':
                    k= to_string (stoi(s[i-1])+(stoi(s[i-2])));
                    break;
                case '/':
                    k= to_string (stoi(s[i-2])/stoi(s[i-1]));
                    break;
                case '-':
                    k= to_string (stoi(s[i-2])-(stoi(s[i-1])));
                    break;
                case '^':k= to_string (int(pow(stoi(s[i-2]),stoi(s[i-1]))));
            }
            break;
        }
    }
    for(int j=0;j<s.size();j++){
        if(j!=(i-1)&&j!=i&&j!=i-2){
            string temp;
            temp+=s[j];
            new_s. push_back (temp);
        }else if(j==i-2){
            new_s. push_back (k);
        }
    }
    for(int j=0;j<new_s.size();j++){
        cout<<new_s[j]<<" ";
    }
    cout<<endl;
    return new_s;
}

int main(){
    vector<string> res;
    init();
    string s;
    cin>>s;
    string pf=postfix(s);
    for(int i=0;i<pf.length();i++){
        cout<<pf[i]<<" ";
    }
    cout<<endl;
    res. push_back (pf);
    res=print1(res);

    while(res.size()!=1){
        res=print2(res);
    }
    return 0;
}