#include <iostream>
#include <string>

using namespace std;

// 定义一个学生结构体  
struct Student {
    string name;
    int age;
    double gpa;

    // 重载 << 运算符  
    friend ostream& operator<<(ostream& os, const Student& student) {
        os << "姓名: " << student.name
           << ", 年龄: " << student.age
           << ", GPA: " << student.gpa;
        return os;
    }
};

int main() {
    Student student1;
    student1.name = "张三";
    student1.age = 20;
    student1.gpa = 3.8;

    // 使用重载的 << 运算符输出学生信息  
    cout << student1 << endl;

    return 0;
}  