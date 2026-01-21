//
// Created by chenwang on 2024/4/10.
//
// MyQueue.cpp
// MyQueue.h
#include<iostream>
using namespace  std;

class MyQueue {
private:
    struct Node{
        char content;
        Node *next;
    }*top;
    struct Link{
        Node *head;
        Node *tail;
    }*link;
public:
    MyQueue();  // 构造函数
    // 我们对MyQueue的析构函数没有做具体要求，你可以按需自行定义实现。
    ~MyQueue();
    void push(char c); // 元素从队尾入队
    char pop();        // 队首元素出队，返回出队的元素（我们没有定义空队列pop操作，测试用例中不会涉及）
    int size();        // 返回队列的大小

    // 请注意，以上函数的函数体请你在MyQueue.cpp中实现！
};


MyQueue::MyQueue()
{
    link=new Link;
    link->head=new Node;
    link->tail=new Node;
    link->tail->next=NULL;
    link->head->next=NULL;
    top->next=NULL;
}

// 元素从队尾入队

MyQueue::~MyQueue(){
    delete link;
    delete top;
}

void MyQueue::push(char c)
{
    Node *newnode=new Node;
    newnode->content=c;
    if(link->head->next==NULL&&link->tail->next==NULL){
        link->tail=newnode;
        link->head=newnode;
        link->tail->next=link->head;
        link->head->next=link->tail;
    }else{
    link->tail->next=newnode;
    link->tail=newnode;
    link->tail->next=link->head;}

}

// 队首元素出队，返回出队的元素（我们没有定义空队列pop操作，测试用例中不会涉及）
char MyQueue::pop()
{
    char result;
    result=link->head->content;
    if(link->head==link->tail){
        link->head->next=NULL;
        link->tail->next=NULL;
        link->head->content='\0';
        link->tail->content='\0';
        return result;
    }
//    link->tail->next=link->head->next;
//    link->head=link->head->next;
    link->head=link->head->next;
    link->tail->next=link->head;

    return result;
}

// 返回队列的大小（队列内元素的个数）
int MyQueue::size()
{
    int result=0;

    if(link->head->next==NULL){
    return 0;
    }
    Node *node=link->head;
    do{
        node=node->next;
        ++result;
    }while(node!=link->head);
    return result;
}
int main() {
    MyQueue q;
    q.push('N');
    q.push('J');
    q.push('U');

    cout << q.size() << endl; // 0


    return 0;
}