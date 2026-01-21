//
// Created by chenwang on 2024/5/10.
//
// Vector.h
// Note: The current file is Vector.h. Please implement each function in the Vector.cpp!
// Note: The current file is Vector.h. Please implement each function in the Vector.cpp!
// Note: The current file is Vector.h. Please implement each function in the Vector.cpp!
#include <iostream>
/*
In this assignment, you will need to implement a simplified
version of std::vector, which supports some modifiers
*/
class Vector {
public:
    Vector();
    Vector(size_t count, int value = 0);
    Vector(const Vector &);
    ~Vector();

    Vector &operator=(const Vector &);

    int &operator[](size_t n);

    size_t size() const;
    size_t capacity() const;

    void push_back(const int &);
    void pop_back();

private:
    int *arr_;
    size_t sz_; // the size of vector
    size_t cap_; // the capacity of vector
};
Vector::Vector() {
    arr_=nullptr;
    sz_=0;
    cap_=0;
}

Vector::Vector(size_t count, int value) {
    sz_=count;
    cap_=count;
    arr_=new int[cap_];
    for(int i=0;i<cap_;i++){
        arr_[i]=value;
    }
}

Vector::Vector(const Vector &v) {
    sz_=v.sz_;
    cap_=v.sz_;
    arr_=new int[cap_];
    for(int i=0;i<cap_;i++){
        arr_[i]=v.arr_[i];
    }
}

Vector::~Vector() {

    delete []arr_;
    arr_=NULL;
}

Vector &Vector::operator=(const Vector &v) {
    if(this==&v)return *this;
    sz_=v.sz_;
    cap_=v.cap_;
    arr_=new int[cap_];
   for(int i=0;i<cap_;i++){
       arr_[i]=v.arr_[i];
   }
    return *this;
}//???

int &Vector::operator[](size_t n) {
    return arr_[n];
}

size_t Vector::size() const {
    return sz_;
}

size_t Vector::capacity() const {
    return cap_;
}

void Vector::push_back(const int &v) {
    if(arr_==nullptr){
        cap_=1;
        arr_ = new int[cap_];
    }
    if(sz_==cap_){
        int *temp=new int[cap_];
        for(int i=0;i<cap_;i++){
            temp[i]=arr_[i];
        }
        arr_=new int[2*cap_];
        cap_*=2;
        for(int i=0;i<sz_;i++){
            arr_[i]=temp[i];
        }
        delete []temp;
        temp=NULL;
    }
    arr_[sz_]=v;
    sz_++;
}

void Vector::pop_back() {
    sz_--;
}
int main(){
    Vector v(2, 0); // sz_ = 2, cap_ = 2, arr_ = [0, 0]
    v.push_back(1); // sz_ = 3, cap_ = 4, arr_ = [0, 0, 1]
    v.push_back(2);
    v.push_back(3);
    v.push_back(4);
    v.push_back(5);
    v.push_back(6);
    v.push_back(7);
    v.push_back(8);
    return 0;
}