//
// Created by chenwang on 2024/5/29.
//
#include <vector>
using namespace std;

typedef int (*map_func)(int);
typedef bool (*filter_func)(int);

class Vector {
public:
    Vector(const vector<int> &vec) : vec_(vec) {}

    Vector filter(filter_func f) const;
    Vector map(map_func f) const;
    Vector &for_each(map_func f);

    void output() const;

private:
    vector<int> vec_;
};

#include <iostream>

Vector Vector::map(map_func f) const {
    Vector *m = new Vector(vector<int>());
    int size=vec_.size();
    for(int i=0;i<size;i++){
        m->vec_.push_back(f(vec_[i]));
    }
    return *m;
}

Vector Vector::filter(filter_func f) const {
    Vector *fi = new Vector(vector<int>());
    int size=vec_.size();
    for(int i=0;i<size;i++){
        if(f(vec_[i])){
            fi->vec_.push_back(vec_[i]);
        }
    }
    return *fi;
}

Vector &Vector::for_each(map_func f) {
    int size = vec_.size();
    for (int i = 0; i < size; i++) {
        vec_[i] = f(vec_[i]);
    }
    return *this;
}

void Vector::output() const {
    int size=vec_.size();
    for(int i=0;i<size;i++){
        cout<<vec_[i]<<" ";
    }
    cout<<endl;
}
// map func
int neg(int x) { return -x; }
// filter func
bool is_neg(int x) { return x < 0; }

int main(){
    Vector foo({-1, -2, 0, 1, 3});
    foo.for_each(neg).filter(is_neg).output();
    foo.output();
    return 0;
}