//
// Created by chenwang on 2024/5/29.
//
#include <iostream>
using namespace std;

class MyArray {
    int *arr;
    int size;

public:
    class Iterator {
        int *ptr;
        int *begin_ptr;
        int *end_ptr;

    public:
        Iterator(int *p, int *begin, int *end) : ptr(p), begin_ptr(begin), end_ptr(end) {}

        bool get(int &value) const {
            if (ptr >= begin_ptr && ptr < end_ptr) {
                value = *ptr;
                return true;
            }
            return false;
        }

        bool put(int value) {
            if (ptr >= begin_ptr && ptr < end_ptr) {
                *ptr = value;
                return true;
            }
            return false;
        }

        Iterator operator + (int len) {
            return Iterator(ptr + len, begin_ptr, end_ptr);
        }

        Iterator operator - (int len) {
            return Iterator(ptr - len, begin_ptr, end_ptr);
        }

        bool operator != (const Iterator &m) const {
            return ptr != m.ptr;
        }

        bool operator == (const Iterator &m) const {
            return ptr == m.ptr;
        }

        Iterator &operator++() {
            ++ptr;
            return *this;
        }

        Iterator operator++(int) {
            Iterator temp = *this;
            ++ptr;
            return temp;
        }

        Iterator &operator--() {
            --ptr;
            return *this;
        }

        Iterator operator--(int) {
            Iterator temp = *this;
            --ptr;
            return temp;
        }
    };

public:
    MyArray(int sz) {
        size = sz;
        arr = new int[sz];
    }

    ~MyArray() {
        delete[] arr;
    }

    Iterator begin() {
        return Iterator(arr, arr, arr + size);
    }

    Iterator end() {
        return Iterator(arr + size, arr, arr + size);
    }
};

int main() {
    MyArray ma(10);
    MyArray::Iterator iter = ma.begin();
    iter.put(20); // true, set ma.arr[0]=20
    int v = -1;
    iter.get(v); // true, v=20
    cout << "First element: " << v << endl;

    for (MyArray::Iterator iter = ma.begin(); iter != ma.end(); iter++) {
        int v;
        if (iter.get(v)) {
            cout << v << " ";
        }
    }
    cout << endl;

    return 0;
}
