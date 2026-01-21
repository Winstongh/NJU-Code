//
// Created by chenwang on 24-9-15.
//
#include<iostream>

using namespace std;

class List;

//结点类
//class ListNode {
//    friend class List;
//
//private:
//    int data;
//    ListNode *link;
//public:
//    ListNode (int x) {
//        data = x;
//        link = NULL;
//    }
//};

template<class T>
struct LinkNode {
    T data;
    LinkNode<T> *link;

    LinkNode (LinkNode<T> *ptr = NULL) { link = ptr; }

    LinkNode (const T &item, LinkNode<T> *ptr = NULL) {
        data = item;
        link = ptr;
    }
};

template<class T>
        class List {
private:
    ListNode *first;
public:
    bool insert (int i, int x);

    bool remove (int i);
};

bool List::insert (int i, int x) {
    if( first == NULL || i == 0 ) {
        //插入首节点
        ListNode *newNode = new ListNode (x);
        newNode -> link = first;
        first = newNode;
    } else {
        ListNode *current = first;
        int k = 1;
        while ( k < i && current != NULL ) {
            current = current -> link;
            k ++;
        }
        if( current == NULL && first != NULL ) {
            cout << "link is short" << endl;
            return false;
        } else {
            ListNode *newnode = new ListNode (x);
            newnode -> link = current -> link;
            current -> link = newnode;
        }
    }
    return true;
}

bool List::remove (int i) {
    ListNode *del;
    if( i <= 1 ) {
        del = first;
        first = first -> link;
    } else {
        ListNode *current = first;
        int find = 1;
        while ( find < i - 1 && current != NULL ) {
            current = current -> link;
            find ++;
        }
        if( current == NULL || current -> link == NULL ) {
            cout << "num is not valid" << endl;
            return false;
        }
        del = current -> link;
        current -> link = del -> link;
    }
    delete del;
}
