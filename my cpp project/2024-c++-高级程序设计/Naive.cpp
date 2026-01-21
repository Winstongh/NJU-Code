//
// Created by chenwang on 2024/6/12.
//
// 请在测评文件的Class.cpp中完成你的实现
#include <string>
#include <iostream>
#include<algorithm>
#include<numeric>
/* 加入你需要的头文件 */
#include <vector>

using namespace std;

class Class;
struct Function;
struct CallSite;
void call(CallSite cs);

struct CallSite
{
    const Class &base;
    string function_name;//函数名
    const Class &arg;//函数类型
};

class Class
{
private:
    string name;//类名
    const Class *parent;
    /* 你可以使用其他的数据结构来存储成员函数，也可以添加其他成员变量 */
    vector<Function> funcs;
    int func_num=0;

public:
    Class(const string &name_)
    {
        name = name_;
        parent = nullptr;
    }//构造
    bool operator==(const Class &c) const {
   return name==c.name;

    }//重载“++”
    string get_name() const { return name; };//类的名字

    /* 需要实现的接口,不可修改 */
    void add_function(const Function &f);
    void inherit(const Class &c); // 在构造Class时,如果有父类,那么inherit是第一步
    int is_ancestor(const Class &c) const;
    friend void call(CallSite cs);
};

struct Function
{
    string name;
    const Class &arg;
    bool operator==(const Function &f_) const
    {

        return name == f_.name && arg.get_name() == f_.arg.get_name();
    }
    bool operator<(const Function &f_) const
    {
        return name < f_.name || (name == f_.name && arg.get_name() < f_.arg.get_name());
    }

};

void Class::add_function(const Function &f)
{
//    cout<<name<<"::"<<f.name<<"("<<f.arg.name<<")"<<endl;
    funcs.push_back(f);
    func_num++;
}
void Class::inherit(const Class &c)
{
    parent=&c;
}
void call(CallSite cs)
{
    int position;

    const Class *tempclass=&cs.base;
    while(tempclass){
        int ancestornum[10]={10086};
        for(int i=0;i<=10;i++){
            ancestornum[i]=10086;
        }
        Function *match=nullptr;
        for(int i=0;i<tempclass->func_num;i++){
            if(cs.function_name==tempclass->funcs[i].name&&(cs.arg==tempclass->funcs[i].arg||tempclass->funcs[i].arg.is_ancestor(cs.arg)>=1)){
                ancestornum[i]=tempclass->funcs[i].arg.is_ancestor(cs.arg);
            }
        }
        int n = sizeof(ancestornum) / sizeof(ancestornum[0]);
        int* minPosition = min_element(ancestornum, ancestornum + n);
        position = minPosition - ancestornum;
        if(ancestornum[position]!=10086){
        break;
        }
            tempclass=tempclass->parent;
    }
    const Class *temp_class=&cs.base;
    while(temp_class){
        for(int i=0;i<temp_class->func_num;i++){
            if(temp_class->funcs[i]==tempclass->funcs[position] ){
                cout<<temp_class->name<<"::"<<cs.function_name<<"("<<tempclass->funcs[position].arg.name<<")"<<endl;
                return;
            }
        }
        temp_class=temp_class->parent;
    }


        cout<<"Function not found."<<endl;
}
int Class::is_ancestor(const Class &c)const
{
    const Class *tempclass=this;
    int num=0;
    while(tempclass){
        if(tempclass==&c){
            return num;
        }else{
            tempclass=tempclass->parent;
            num++;
        }
    }
    return -1;
}
int main() {\
Class A("A");
    Class B("B");
    B.inherit(A);
    Class C("C");
    C.inherit(B);
// A->B->C
    Class X("X");
    X.add_function({"func",A});
    X.add_function({"func",C});
    Class Y("Y");
//    Y.add_function({"func",A});
    Y.inherit(X);
    Y.add_function({"funcc",B});
    call({Y,"func",A});
    call({Y,"func",B});
    call({Y,"func",C});
return 0;
}