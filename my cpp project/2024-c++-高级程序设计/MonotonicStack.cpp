//
// Created by chenwang on 2024/4/18.
//
#include <iostream>
#include <stack>
using namespace std;

class MonotonicStack
{
private:
    stack<int> s;
public:
    int size();
    void pop();
    int top();
    int push(int element);
    int function(const int* arr,int n);
};


int MonotonicStack::size(){
    //TODO
    return s.size();
}

void MonotonicStack::pop(){
    //TODO
    s.pop();
}

int MonotonicStack::top(){
    //TODO
    if(s.empty()){
        return -1;
    }else{
        return s.top();
    }

}

int MonotonicStack::push(int element){
    //TODO
    if(s.empty()){
        s.push(element);
    }else {
        while (!s.empty()&&s.top() > element) {
            s.pop();
        }
        s.push(element);
    }
    return 0;
}

int MonotonicStack::function(const int* arr,int n){
    //TODO
    int sum=0;
    int temp;
    for(int i=0;i<n;i++){
        for(int j=i;j<n;++j){
            if(arr[i]>arr[j]) {
                sum += arr[i] - arr[j];
                break;
            }
        }
        if(sum==temp){
            sum+=arr[i];
        }
        temp=sum;
    }
    return sum;
}

/*
可以使用这个main函数在本地进行调试，但提交时请把这段内容注释*/
int main() {
    MonotonicStack* ms=new MonotonicStack;
    ms->push(8);
    ms->push(4);
    ms->push(6);
    ms->push(2);
    ms->push(3);
    cout<<ms->top()<<endl;
    ms->pop();
    cout<<ms->top()<<endl;
    ms->pop();
    cout<<ms->size()<<endl;
    int arr[]={8,4,6,2,3};
    cout<<ms->function(arr,5)<<endl;
    delete ms;
}
