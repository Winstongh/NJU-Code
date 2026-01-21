//
// Created by chenwang on 24-9-29.
//
#include<iostream>
template<class T>
struct DblNode{
    T data;
    DblNode<T> *lLink;
    DblNode<T> *rLink;

    DblNode(DblNode<T> *left=NULL,DblNode<T> * right=NULL)
    :lLink(left),rLink(right){}//构造函数

    DblNode(T value,DblNode<T>* left=NULL, DblNode<T>* right=NULL )
    :data(value),lLink(left),rLink(right){}//构造函数
};

template <class T>
class DblList { //链表类定义
private:
    DblNode<T> *first; //表头指针
public:
    DblList ( T value ) { //构造函数
        first = new DblNode<T> (value);
        first->rLink = first->lLink = first;
    };
    DblNode<T> *getFirst () const { return first; }
    void setFirst ( DblNode<T> *ptr ) { first = ptr; }
    DblNode<T> *Search ( T x, int d);
//在链表中按d指示方向寻找等于给定值x的结点,
//d=0按前驱方向,d≠0按后继方向
    DblNode<T> *Locate ( int i, int d );
//在链表中定位序号为i(≥0)的结点, d=0按前驱方
//向,d≠0按后继方向
    bool Insert ( int i, T x, int d );
//在第i个结点后插入一个包含有值x的新结点,d=0
//按前驱方向,d≠0按后继方向
    bool Remove ( int i, T& x, int d ); //删除第i个结点
    bool IsEmpty() { return first->rlink == first; }
//判双链表空否

};
template <class T>
DblNode<T> *DblList<T>::Search (T x, int d) {
//在双向循环链表中寻找其值等于x的结点。
    DblNode<T> *current = (d == 0)?
                          first->lLink : first->rLink; //按d确定搜索方向
    while ( current != first && current->data != x )
        current = (d == 0) ? current->lLink : current->rLink;
    if ( current != first ) return current; //搜索成功
    else return NULL; //搜索失败
};

template <class T>
bool DblList<T>::Insert ( int i, T x, int d ) {
//建立一个包含有值x的新结点, 并将其按 d 指定的
//方向插入到第i个结点之后。
    DblNode<T> *current = Locate(i, d);
//按d指示方向查找第i个结点
    if ( current == NULL ) return false; //链太短，插入失败
    DblNode<T> *newNd = new DblNode<T>(x);
    if (d == 0) { //前驱方向:插在第i个结点左侧
        newNd->lLink = current->lLink; //链入lLink链
        current->lLink = newNd;
        newNd->lLink->rLink = newNd; //链入rLink链
        newNd->rLink = current;
    } else { //后继方向:插在第i个结点后面
        newNd->rLink = current->rLink; //链入rLink链
        current->rLink = newNd;
        newNd->rLink->lLink = newNd; //链入lLink链
        newNd->lLink = current;
    }
    return true; //插入成功
};

template <class T>
bool DblList<T>::Remove( int i, T& x, int d ) {
//在双向循环链表中按d所指方向删除第i个结点。
    DblNode<T> *current = Locate (i, d);
    if (current == NULL) return false; //删除失败
    current->rLink->lLink = current->lLink;
    current->lLink->rLink = current->rLink;
//从lLink链和rLink链中摘下
    x = current->data; delete current; //删除
    return true; //删除成功
};