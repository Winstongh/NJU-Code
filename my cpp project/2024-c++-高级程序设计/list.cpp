//
// Created by chenwang on 2024/5/11.
//
#include <iostream>
using namespace  std;
struct Element
{
    int num;
    // 可以添加任何你需要的数据类型,但与本关测评无关
    bool operator==(const Element e) const{
        if(num==e.num)return true;
        return false;
    }
};
class ListNode
{
    Element e;
    ListNode *back = nullptr;
    ListNode *next = nullptr;
    ListNode(){}
    ListNode(const Element &e_){e=e_;}
    friend class List; // 为便于测评，这里设置为友元
};

class List
{
    ListNode head; // 加入默认头节点,使得代码逻辑更统一
    // 在进行链表操作时,你需要对head取地址
    size_t size_;  // 可以自行使用,不做要求
public:
    // 构造和析构
    List();                         // 默认构造函数,head的next和back应该指向自己
    List(const List &l_);           // 拷贝构造函数,内部深拷贝
    ~List();                        // 析构函数,要求释放空间,析构后的head和size变量不做要求
    void operator=(const List &l_); // 赋值操作符,内部深拷贝

    size_t size() { return size_; };

    // 访问和更改,返回访问或更改是否成功
    bool push_front(const Element &e); // 在头节点的next处插入e,分配空间失败时返回false
    bool push_back(const Element &e);
    bool pop_front(); // 弹出头节点的next节点并释放,不可弹出时返回false
    bool pop_back();
    bool remove(const Element &e);               // 删除链表中所有值为e的节点并释放,成功删除返回true
    bool insert(const Element &e, ListNode *ln); // 在节点ln后插入e,分配空间失败时返回false,测试用例中给定的ln均合法
    void erase(ListNode *ln);                    // 从链表中删除节点ln,释放ln的空间,测试用例中给定的ln均合法

    ListNode *operator[](size_t i); // 获取正向第i个节点(从0开始,不包括head)的指针,不存在则返回空

    // 遍历输出
    void print(); // 正向(next)输出链表中的元素num,不包括head,空格分隔,换行符结尾;空则输出换行符
};
List::List()
{
    head.next = &head;
    head.back = &head;
}

List::List(const List &l_) {
    if(this==&l_)return;
    size_ = l_.size_;

    head = l_.head;
    ListNode *l_node = l_.head.next;
    ListNode *this_node = &head;

    while (l_node != &l_.head) {
        ListNode *new_node = new ListNode(l_node->e);

        this_node->next = new_node;
        new_node->back = this_node;

        this_node = new_node;

        l_node = l_node->next;
    }

    this_node->next = &head;
    head.back = this_node;
}

List::~List()
{
    while(head.next!=&head){
        ListNode *l=head.next;
        head.next=head.next->next;
        delete l;
    }
    delete &head;
}

void List::operator=(const List &l_)
{
    if(this==&l_)return;
    size_ = l_.size_;

    head = l_.head;
    ListNode *l_node = l_.head.next;
    ListNode *this_node = &head;

    while (l_node != &l_.head) {
        ListNode *new_node = new ListNode(l_node->e);

        this_node->next = new_node;
        new_node->back = this_node;

        this_node = new_node;

        l_node = l_node->next;
    }

    this_node->next = &head;
    head.back = this_node;
}


bool List::push_front(const Element &e)
{
    ListNode *newnode=new ListNode(e);
    if(newnode==NULL){
        return false;
    }else{
        newnode->next=head.next;
        newnode->back=&head;
        if(head.next==&head&&head.back==&head){
            head.back=newnode;
            head.next=newnode;
        }else{
            head.next->back=newnode;
            head.next=newnode;

        }
        return true;
    }
}

bool List::push_back(const Element &e)
{
    ListNode *newnode=new ListNode(e);
    if(newnode==NULL){
        return false;
    }else{
        newnode->back=head.back;
        newnode->next=&head;
        if(head.next==&head&&head.back==&head){
            head.back=newnode;
                    head.next=newnode;
        }else{
            head.back->next=newnode;
            head.back=newnode;

        }
        return true;
    }
}

bool List::pop_front()
{
    head.next=head.next->next;
    head.next->back=&head;
    return true;
}

bool List::pop_back()
{
    head.back=head.back->back;
    head.back->next=&head;
    return true;
}

bool List::remove(const Element &e)
{
    ListNode* n=head.next;
    while(n!=&head){
        if(n->e==e){
            n->back->next=n->next;
            n->next->back=n->back;
        }
        n=n->next;
    }
    return true;
}

bool List::insert(const Element &e, ListNode *ln)
{
    ListNode *newnode=new ListNode(e);
    newnode->next=ln->next;
    newnode->back=ln;
    ln->next->back=newnode;
    ln->next=newnode;
    return true;
}

void List::erase(ListNode *ln)
{
    ln->back->next=ln->next;
    ln->next->back=ln->back;
    delete ln;
}

ListNode *List::operator[](size_t i)
{
    ListNode* h=head.next;
    int num=0;
    while(i!=num){
        h=h->next;
        num++;
    }
    return h;
}

void List::print()
{
    ListNode *h=head.next;
    while(h!=&head){
        cout<<h->e.num<<" ";
        h=h->next;
    }
    cout<<endl;
}
int main(){
    List l;
    l.push_front({1});
    l.push_front({2});
    l.push_front({3});
    l.push_front({1});
    l.push_front({3});
    l.push_front({1});
    l.print();
    l.remove({1});
    l.print();
    l.remove({2});
    l.print();
    return 0 ;
}