//
// Created by chenwang on 24-9-26.
//

#ifndef MY_CPP_PROJECT_STACK_H
#define MY_CPP_PROJECT_STACK_H

#endif //MY_CPP_PROJECT_STACK_H
const int maxSize=50;

template<class T>//T代表Type
class Stack{
public:
    Stack(){};
    virtual void push(const T& x) = 0 ;
    //这表示该函数是一个纯虚函数。这意味着你不能直接实例化这个类（即纯虚函数所在的类是抽象类）。所有派生自这个基类的类必须提供 push 函数的实现。
    virtual bool pop(const T& x)=0;
    virtual bool getTop(const T& x)=0;
    virtual bool isEmpty() const = 0;
    //const 关键字:这表示该成员函数不会修改类的任何成员变量。也就是说，该函数可以在 const 对象上调用。这是一种良好的编程实践，可以保证调用这个函数不会改变对象的状态。
    //= 0:这表明该函数是一个纯虚函数，意味着这个类是一个抽象类，无法被实例化。所有派生自这个基类的类都必须提供该函数的具体实现。
    virtual bool isFull() const=0;
    virtual int  getSize()const=0;
};