//
// Created by chenwang on 2024/5/10.
//
#include<iostream>
#include<cstring>
using namespace std;

class String
{
private:
    int len;    // 字符串长度
    char *str_p;    // 字符串数据

public:
    const char* getStr_p() { return str_p; }
    String(){
        len=0;
        str_p=NULL;
    }
    String(const char *s){
        len=strlen(s);
        str_p=new char[strlen(s)+1];
        strcpy(str_p,s);
    };
    String(const String &s){
        len=s.len;
        str_p=new char[len+1];
        strcpy(str_p,s.str_p);
    };

    ~String(){
        len=0;
        delete []str_p;
        str_p=NULL;

    };     //注意内存泄漏和野指针问题

    void print(){
        if(len==0){
            cout<<endl;
            return ;
        }
        for(int i=0;i<len;i++){
            cout<<str_p[i];
        }
        cout<<endl;
    }  //输出字符串，最后输出换行符\n

    //重载操作符=，[]
    String& operator=(const String &s){
        if(this==&s)return *this;
        len=s.len;
        delete []str_p;
        str_p=new char[strlen(s.str_p)+1];
        strcpy(str_p,s.str_p);
        return *this;
    }
    String& operator=(const char* s){
        delete []str_p;
        str_p=new char[strlen(s)+1];
        strcpy(str_p,s);
        len=strlen(s);
        return *this;
    }
    char & operator[](int index){
        if(index<0||index>=len){
            exit(-1);
        }
        return str_p[index];
    }
    friend String operator +(const String &s,const String &s1){
        String str;
        if(s1.len==0&&s.len!=0){
            return s;
        }else if(s.len==0&&s1.len!=0){
            return s1;
        }else if(s1.len==0&&s.len==0){
            str.str_p=NULL;
            str.len=0;
            return str;
        }
        str.len=s.len+s1.len;
        str.str_p=new char[str.len+1];
        strcpy(str.str_p,s.str_p);
        strcat(str.str_p,s1.str_p);
        return str;
    }
    friend String operator +(const String &s,const char* s1){
        String str;
        str.len+=s.len+strlen(s1);
        str.str_p=new char[str.len+1];
        strcpy(str.str_p,strcat(s.str_p,s1));
        return str;
    }
    friend bool operator ==(const String &s,const String &s1);
    friend bool operator == (const String &s,const char* s1);
    friend bool operator !=(const String &s,const String &s1);
    friend bool operator != (const String &s,const char* s1);
    friend bool operator <(const String &s,const String &s1);
    friend bool operator < (const String &s,const char* s1);
    //TODO:+  字符串拼接 a+b=ab
    //TODO:==,!=,<  返回值为bool类型，按ASCII码值比较，约定 a<aa
};

//using namespace String;


bool operator ==(const String &s,const String &s1){
    if(s.len==0&&s1.len==0){
        return true;
    }else if(s.len==0||s1.len==0){
        return false;
    }
    return strcmp(s1.str_p,s.str_p)==0;
}
bool operator == (const String &s,const char* s1){
    return strcmp(s.str_p,s1)==0;
}
bool operator !=(const String &s,const String &s1){
    if(s.len==0&&s1.len==0){
        return false;
    }else if(s.len==0||s1.len==0){
        return true;
    }
    return strcmp(s1.str_p,s.str_p)!=0;
}
bool operator != (const String &s,const char* s1){
    return strcmp(s.str_p,s1)!=0;
}
bool operator <(const String &s,const String &s1){
    if(s.len==0&&s1.len==0){
        return false;
    }else if(s.len==0||s1.len!=0){
        return true;
    }else if(s.len!=0||s1.len==0){
        return false;
    }
    return strcmp(s.str_p,s1.str_p)<0;
}
bool operator < (const String &s,const char* s1){
    return strcmp(s.str_p,s1)<0;
}
int main(){
    String s0,s1,s2,s3; //构造函数
    s1="aidhaduahdiadabjdsjkas";
    s2=s0+s1;
    s3=s1+s0;
   s2.print();
   s3.print();

//    s0.print();
////输出：
//    s0="abc";
//    s0.print();
////输出：abc
//    String s1(s0);  //构造函数
//    s1.print();
////输出：abc
//    s1.~String(); //析构函数，s1的析构不会影响s0
//    s0.print();
////输出：abc
//    String s2("d");  //构造函数
//    s2.print();
////输出：d
//    String s3 = s2;  //重载 =
//    s2.~String();  //析构函数，s2的析构不会影响s3
//    s3.print();
////输出：d
//    String s4 = s3 + s3 + s3;  //重载 +，加法会考察连续+，且加法不会影响加数
//    s4.print();
////输出：ddd
//    cout << s4[2] << endl;  //重载 []
////输出：d
//    cout << (s4 == s3) << endl;  //重载 ==
////输出0
//    cout << (s4 != s3) << endl;  //重载 !=
////输出1
//    cout << (s4 < s3) << endl;  //重载 <
////输出0
return 0;
}