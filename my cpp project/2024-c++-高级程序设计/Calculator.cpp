//
// Created by chenwang on 2024/5/29.
//

#include <iostream>
#include <sstream>
using namespace std;

class BaseCalculator {
protected:
public:
    ostringstream oss;
    virtual void calculate(double, double){}
    friend ostream &operator<<(ostream &, const BaseCalculator*);
};

// 加法计算器类
class AddCalculator : public BaseCalculator {
    void calculate(double, double);
};

// 减法计算器类
class SubCalculator : public BaseCalculator {
    void calculate(double, double);
};




#include <iomanip>
ostream & operator<<(ostream & out, const BaseCalculator* cal) {
    // write your code here......
    out<<cal->oss.str();
    return out;
}

void AddCalculator::calculate(double a, double b) {
    double res=a+b;
    oss << fixed << setprecision(2) << res << endl;
}

void SubCalculator::calculate(double a, double b) {
    double res=a-b;
    oss << fixed << setprecision(2) << res << endl;
}

int main(){
    BaseCalculator* cal1 = new AddCalculator();
    BaseCalculator* cal2 = new SubCalculator();
    cal2->calculate(11.4, 51.4);
    cout << cal2;
    cal1->calculate(23.33, 15.51);
    cal1->calculate(3.14159, 2.71828);
    cout << cal1;
    cal2->calculate(834047409, 510756141);
    cout << cal2;
    return 0;

}
