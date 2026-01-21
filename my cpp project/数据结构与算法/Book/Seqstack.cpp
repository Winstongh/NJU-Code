//
// Created by chenwang on 24-9-26.
//

#include"stack.h"
#include<assert.h>
#include<iostream>
const int stackIncreament=20;
template<class T>
class SeqStack:public Stack<T>{
    int maxsize;
    int top;
    T *elements;
    void overflowProcess();
public:
    SeqStack(int sz=50);
    ~SeqStack(){delete []elements;}
    void push(const T& x);
    bool pop(T& x);
    bool getTop( T& x);
    bool isEmpty()const{return (top ==-1);}
    bool isFull()const {return (top==maxsize-1);}
    int getSize()const{return top+1;}
    void makeEmpty(){top=-1;}
};

template<class T>
SeqStack<T>::SeqStack(int sz){
    top=-1;
    maxsize=sz;
    elements=new T[maxsize];
    assert(elements!=NULL);
}

template<class T>
void SeqStack<T>::overflowProcess () {
    T *newArray =new T[maxsize+stackIncreament];
    if(newArray==NULL)exit(-1);
    for(int i=0;i<=top;i++)newArray[i]=elements[i];
    maxsize=maxsize+stackIncreament;
    delete []elements;
    elements=newArray;
}

template<class T>
void SeqStack<T>::push(const T& x){
    if(isFull()==true){
        overflowProcess();
    }
    elements[++top]=x;
}

template<class T>
bool SeqStack<T>::pop(T& x){
    if(isEmpty()==true)return false;
    x=elements[top--];
    return true;
}
template<class T>
bool SeqStack<T>::getTop ( T &x) {
    if(isEmpty()==true)return false;
    x=elements[top];
    return true;
}
