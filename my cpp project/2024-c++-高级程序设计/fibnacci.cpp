#include <iostream>
#include <string>
#include <vector>
#include <algorithm>

using namespace std;

struct Function
{
    string name;
    const Class &arg;
};

struct CallSite
{
    const Class &base;
    string function_name;
    const Class &arg;
};

class Class
{
private:
    string name;
    const Class *parent;
    vector<Function> funcs;

public:
    Class(const string &name_) : name(name_), parent(nullptr) {}

    void add_function(const Function &f)
    {
        funcs.push_back(f);
    }

    void inherit(const Class &c)
    {
        parent = &c;
    }

    int is_ancestor(const Class &c) const
    {
        const Class *tempClass = this;
        int num = 0;
        while (tempClass)
        {
            if (tempClass == &c)
            {
                return num;
            }
            else
            {
                tempClass = tempClass->parent;
                num++;
            }
        }
        return 0;
    }

    friend void call(CallSite cs);
};

void call(CallSite cs)
{
    const Class *tempClass = &cs.base;
    while (tempClass)
    {
        for (const Function &func : tempClass->funcs)
        {
            if (func.name == cs.function_name && (func.arg == cs.arg || func.arg.is_ancestor(cs.arg) > 0))
            {
                cout << tempClass->name << "::" << cs.function_name << "(" << cs.arg.get_name() << ")" << endl;
                return;
            }
        }
        tempClass = tempClass->parent;
    }

    cout << "Function not found." << endl;
}

int main()
{
    // Your test cases can go here
    return 0;
}