#include <iostream>
#include <string>

using namespace std;

// TODO: 补全TimeParser类并实现以下函数
class TimeParser {
    string time;
    int single;
public:
    TimeParser(string s);  // 有参构造函数
    int getHour(); // 返回时
    int getMin(); // 返回分
    int getSec(); // 返回秒
};

TimeParser::TimeParser(string s)
{
    time=s;
    string hour=time.substr(0,2);
    int h=stoi(hour,nullptr,10);
    if(time.size()!=8){
        single=0;
        return;
    }
    string min=time.substr(3,2);
    int m= stoi(min,nullptr,10);
    string sec=time.substr(6,2);
    int se=stoi(sec,nullptr,10);
    string s1=time.substr(2,1);
    string s2=time.substr(5,1);
    if(h>=24||h<0||m<0||se<0||m>=60||se>=60||s1[0]!=':'||s2[0]!=':'||time.size()!=8){
        single=0;
    } else{single=1;}
}

int TimeParser::getHour()
{
    if(single==1){
        string hour=time.substr(0,2);
        int h=stoi(hour,nullptr,10);
        return h;}else{
        return -1;
    }
}

int TimeParser::getMin()
{if(single==1){
        string min=time.substr(3,2);
        int m= stoi(min,nullptr,10);
        return m;
    }else{return -1;}
}

int TimeParser::getSec()
{if(single==1){
        string sec=time.substr(6,2);
        int s=stoi(sec,nullptr,10);
        return s;}else{
        return -1;
    }
}
int main() {
    std::string s;
    std::cin >> s;
    TimeParser tp(s);
    std::cout << tp.getHour() << ' ';
    std::cout << tp.getMin() << ' ';
    std::cout << tp.getSec() << endl;
    return 0;
}