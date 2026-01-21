// TODO: finish the following class, and override the corresponding operator
#include<iostream>
using namespace std;
class MyArray{
    int * arr;
    int size;
    bool xigou;
public:
    class Iterator{
        int *ptr;
        int *beginptr;
        int *endptr;
    public:
        Iterator(int *arr,int *begin,int *end):ptr(arr),beginptr(begin),endptr(end){};
        bool get(int & value) const;
        bool put(int value);
        Iterator operator + (int len);
        Iterator operator - (int len);
        bool operator != (const Iterator& m) const;
        bool operator == (const Iterator& m) const;
        Iterator& operator ++();
        Iterator operator ++(int);
        Iterator& operator --();
         Iterator operator --(int);
    };

public:
    MyArray(int sz);
    ~MyArray();
    Iterator begin();
    Iterator end();
};
MyArray::MyArray(int sz){
    size=sz;
    if(sz==0){arr=nullptr;}else{arr=new int[sz];}
}
MyArray::~MyArray(){
    for(int i=0;i<=size;i++){
        arr[i]=1658815651;
    }

}



bool MyArray::Iterator::get(int & value) const{
    if (ptr >= beginptr && ptr < endptr&&*ptr!=10086) {
        value = *ptr;
        return true;
    }
    return false;
}
bool MyArray::Iterator::put(int value) {
    if (ptr >= beginptr && ptr < endptr&&*ptr!=10086) {
        *ptr = value;
        return true;
    }
    return false;
}
MyArray::Iterator MyArray::begin() {
//    if(size==0) return Iterator(nullptr, nullptr, nullptr);
    return Iterator(arr,arr,arr+size);
}

MyArray::Iterator MyArray::end() {
    return Iterator(arr + size,arr,arr+size);
}
MyArray::Iterator  MyArray::Iterator::operator + (int len){
    return Iterator(ptr+len,beginptr,endptr);
}
MyArray::Iterator  MyArray::Iterator::operator - (int len){
    return Iterator(ptr-len,beginptr,endptr);
}
bool MyArray::Iterator::operator != (const Iterator& m) const{
    if(ptr!=m.ptr){
        return true;
    }
    return false;
}
bool MyArray::Iterator::operator == (const Iterator& m) const{
    if(ptr==m.ptr){
        return true;
    }
    return false;
}
MyArray::Iterator& MyArray::Iterator::operator++() {
    if (ptr < endptr) ++ptr;
    return *this;
}

MyArray::Iterator MyArray::Iterator::operator++(int) {
    Iterator temp = *this;
    if (ptr < endptr) ++ptr;
    return temp;
}

MyArray::Iterator& MyArray::Iterator::operator--() {
    --ptr;
    return *this;
}

MyArray::Iterator MyArray::Iterator::operator--(int) {
    Iterator temp=*this;
    ++ptr;
    return temp;
}

int main() {
    MyArray ma(10);
    MyArray::Iterator iter = ma.begin();
    iter.put(20); // true, set ma.arr[0]=20
    int v = -1;
    iter.get(v); // true, v=20
    cout << "First element: " << v << endl;

    // Initialize the array elements
    int value = 1;
    for (MyArray::Iterator iter = ma.begin(); iter != ma.end(); iter++) {
        iter.put(value);
        value++;
    }

    // Traverse and print array elements
    for (MyArray::Iterator iter = ma.begin(); iter != ma.end(); iter++) {
        int v;
        if (iter.get(v)) {
            cout << v << " ";
        }
    }
    cout << endl;
    ma.~MyArray();
    cout<<iter.get(v);

    return 0;
}