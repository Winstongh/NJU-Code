//
// Created by chenwang on 2024/4/17.
//
// MyList.h
#include<iostream>
using namespace std;
// 单向链表实现的队列
class MyList {
private:
    struct Node
    {
        char content;
        Node *next;
    } *head; // 链表的头节点

public:
    MyList();  // 构造函数
    ~MyList(); // 析构函数
    void add(char c);  // 添加新的节点
    void removeNode(char c); // TODO: 移除所有content为c的节点
    void printList(); // 从表头开始顺序打印元素
};




// 构造函数
MyList::MyList()
{
    head = NULL;
}

// 析构函数
MyList::~MyList()
{
    while (head != NULL)
    {
        Node *n = head;
        head = head->next;
        delete n;
    }
}

// 添加新的节点
void MyList::add(char c)
{
    Node *n = new Node;
    if (n == NULL)
    {
        cout << "Overflow\n";
        exit(-1);
    }
    else {
        n->content = c;
        n->next = NULL;
        if (head == NULL) {
            head = n;
        }
        else {
            Node *tail = head;
            while (tail->next != NULL) {
                tail = tail->next;
            }
            tail->next = n;
        }
    }
}

/* TODO:
 * 移除所有content等于c的节点，没有则不移除
 * 确保 head 仍是新链表的头部，且未删除节点的顺序保持一致
 * 输出移除的节点数量(number)
 */
void MyList::removeNode(char c)
{
    int number = 0;
    Node *pre=NULL;
    Node *n=head;
    if(n==NULL){
        cout<<"0"<<endl;
        return;
    }
    while(n!=NULL){
        if(n->content==c){
            ++number;
            if(pre==NULL){
                head=n->next;
            }else{
                pre->next=n->next;
            }
            n=n->next;
        }else{
            pre=n;
            n=n->next;
        }
    }
    cout << number << endl;
}

// 从表头开始按加入顺序打印元素
void MyList::printList()
{
    Node* n = head;
    while (n != NULL)
    {
        cout << n->content << " ";
        n = n->next;
    }
    cout << endl;
}
int main() {
    MyList mylist;
    mylist.add('N');
    mylist.add('N');
    mylist.add('J');
    mylist.add('J');
    mylist.add('U');
    mylist.add('U');
    mylist.removeNode('J'); // 移除2个含'J'的节点
    mylist.printList(); // 从头部遍历打印mylist
    return 0;
}