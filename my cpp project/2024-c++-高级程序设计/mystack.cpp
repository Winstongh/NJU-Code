#include<iostream>
using namespace std;
class MyStack {
private:
    struct Node
    {
        char content;
        Node *next;
    } *top;

public:
    MyStack();  // 构造函数
    ~MyStack(); // 析构函数，你需要在这里归还额外申请的资源
    void push(char c);  // 字符c入栈
    char pop();         // 栈顶元素出栈，返回出栈元素（我们没有定义空栈pop操作，测试用例中不会涉及）
    int size();         // 返回栈的大小（栈内元素数量）

    // 请注意，以上函数的函数体请你在MyStack.cpp中实现！
};
// MyStack.cpp



// 构造函数
MyStack::MyStack()
{
    top=new Node;
    top=NULL;
    // TODO
}

// 析构函数，你需要在这里归还额外申请的资源
MyStack::~MyStack(){
    delete top;
}

// 字符c入栈
void MyStack::push(char c) {
    Node *newnode=new Node;
    newnode->content=c;
    newnode->next=top;
    top=newnode;
}
// 栈顶元素出栈，返回出栈元素（我们没有定义空栈pop操作，测试用例中不会涉及）
char MyStack::pop()
{
    char result = 0;
    result=top->content;
    top=top->next;
    return result;
}

// 返回栈的大小（栈内元素数量）
int MyStack::size()
{
    int result = 0;
    Node *count=top;
    while(count!=NULL){
        result++;
        count=count->next;
    }
    return result;
}
int main(){
    MyStack s;
    s.push('N');
    s.push('J');
    s.push('U');
    cout << s.size() << endl; // 3
    cout << s.pop() << endl; // U
    cout << s.pop() << endl; // J
    cout << s.pop() << endl; // N
    return 0;
}