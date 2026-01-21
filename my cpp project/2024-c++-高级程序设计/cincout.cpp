#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

class Polynomial {
    friend Polynomial add(const Polynomial &p1, const Polynomial &p2);
    friend Polynomial derivate(const Polynomial &p);

public:
    Polynomial() {}

    explicit Polynomial(const vector<int> &coefficients);
    Polynomial(const Polynomial &other);

public:
    void output() const;

private:
    vector<int> coefficients_;
};

Polynomial::Polynomial(const vector<int> &coefficients) {
    coefficients_ = coefficients;
}

Polynomial::Polynomial(const Polynomial &other) {
    coefficients_ = other.coefficients_;
}

Polynomial add(const Polynomial &p1, const Polynomial &p2) {
    int maxsize = max(p1.coefficients_.size(), p2.coefficients_.size());
    vector<int> result(maxsize,0);
    int length1=p1.coefficients_.size();
    int length2=p2.coefficients_.size();
    if(length1>=length2){
        while(length2>=0){
            result[length1-1]=p1.coefficients_[length1-1]+p2.coefficients_[length2-1];
            length1-=1;
            length2-=1;
        }
        while(length1>=0){
            result[length1-1]=p1.coefficients_[length1-1];
            length1--;
        }
    }else{
        while(length1>=0){
            result[length2-1]=p1.coefficients_[length1-1]+p2.coefficients_[length2-1];
            length1-=1;
            length2-=1;
        }
        while(length2>=0){
            result[length2-1]=p1.coefficients_[length2-1];
            length2--;
        }
    }
    return Polynomial(result);
}

Polynomial derivate(const Polynomial &p) {
    vector<int> resultqiudao(p.coefficients_.size() - 1);
    for (int i = 0; i < p.coefficients_.size()-1; ++i) {
        resultqiudao[i] = p.coefficients_[i] *(p.coefficients_.size() -i-1) ;
    }
    return Polynomial(resultqiudao);
}

void Polynomial::output() const {
    bool isFirstTerm = true;
    for (int i = 0; i <= coefficients_.size() - 1; ++i) {
        if(coefficients_.size()==0){
            return ;
        }
        if (coefficients_[i] != 0) {
            if (!isFirstTerm) {
                cout << " ";
            }
            cout << coefficients_[i] << "(" << coefficients_.size() - 1-i << ")";
            isFirstTerm = false;
        }
    }
    cout << endl;
}
int main() {
    // add something...

        Polynomial t({1,0});
        t.output(); // nothing!

        Polynomial t2({-1, -2});
        t2.output(); // -x - 2

        Polynomial t3({3, 0, 0});
        add(t2 ,t3).output(); // 3x^2 - x - 2



    return 0;
}