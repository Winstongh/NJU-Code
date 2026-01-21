//
// Created by chenwang on 24-9-15.
//

#ifndef MY_CPP_PROJECT_SEQLIST_H
#define MY_CPP_PROJECT_SEQLIST_H

#endif //MY_CPP_PROJECT_SEQLIST_H

#include<iostream>
using namespace std;
#include<stdlib.h>

const int defaultSize = 100;

template<class T, class E>
class SeqList {
protected:
    E *data;
    int maxSize;
    int n;

    void reSize (int newSize);

public:
    SeqList (int sz = defaultSize);

    SeqList (SeqList<T, E> &L);

    ~SeqList () { delete[] data; }

    int Size () const { return maxSize; }

    int Length () const { return n; }

    int Search(T x) const ;

    int Locate(int i)const;

    bool Insert(int i,E x);

    bool Remove(int i,E& x);

};



