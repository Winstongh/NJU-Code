////
//// Created by chenwang on 24-9-24.
////
//#include<iostream>
//#include<string>
//#include<cstring>
//#include<limits>
//#include <climits>
//using namespace std;
//
//long long int dp[100][100];
//long long int sum(string n){
//    long long int res=0;
//    for(int i=0;i<n.length();i++){
//        res=res*10+(n[i]-'0');
//    }
//    return res;
//}
//long long int addMin(int m,string n){
//
//    long long Min=19999999999;
//    if(dp[m][n.length()]!=-1)return dp[m][n.length()];
//    if(m==0){
//        const string max = to_string(numeric_limits<int>::max());
//        if(n.length()>max.length()){
//            return -INT_MAX;
//        }
//        return dp[m][n.length()]=sum(n);
//    }
//    if(n.length()<=m)return 10000000;
//    for(int i=m;i<n.length();i++){
//        string s1 = n.substr(0, i);
//        string s2=n.substr(i);
//        const string max = to_string(numeric_limits<int>::max());
//        if(s2.length()>max.length()){
//            dp[i][s1.length()]= -INT_MAX;
//            continue;
//        }
//        long long temp1=addMin (m-1,s1);
//        long long temp2=sum(s2);
//        long long int temp=temp1+temp2;
//        if(Min>=temp&&temp>0){
//            Min=temp;
//        }
//    }
//
//    return dp[m][n.length()]=Min;
//}
//
//int main(){
//    int m;
//    string n;
//    while(cin>>m>>n){
//        memset(dp,-1,sizeof(dp));
//        cout<<addMin(m,n)<<endl;
//    }
//
//    return 0;
//}
#include <iostream>
#include <string>
#include <limits>
#include <unordered_map>
using namespace std;
unordered_map<string, string> memo;
string add(const string& s1, const string& s2) {
    int l1 = s1.length();
    int l2 = s2.length();

    int maxLength = max(l1, l2) + 1;
    string result(maxLength, '0');

    int carry = 0;
    int i = 0;

    while (i < min(l1, l2)) {
        int temp = (s1[l1 - 1 - i] - '0') + (s2[l2 - 1 - i] - '0') + carry;
        carry = temp / 10;
        result[maxLength - 1 - i] = (temp % 10) + '0';
        i++;
    }

    while (i < l1) {
        int temp = (s1[l1 - 1 - i] - '0') + carry;
        carry = temp / 10;
        result[maxLength - 1 - i] = (temp % 10) + '0';
        i++;
    }

    while (i < l2) {
        int temp = (s2[l2 - 1 - i] - '0') + carry;
        carry = temp / 10;
        result[maxLength - 1 - i] = (temp % 10) + '0';
        i++;
    }

    if (carry > 0) {
        result[maxLength - i - 1] = carry + '0';
    } else {
        result.erase(result.begin(), result.begin() + (maxLength - i));
    }
    return result;
}

string addMin(int m, string n) {
    string key = to_string(m) + "," + n;
    if (memo.find(key) != memo.end()) {
        return memo[key]; // 如果已计算，则返回缓存的结果
    }
    string Min = "999999999999999999999999999999999999999999999999999999";
    if (m == 0) return n;
    if (n.length() <= m) return "99999999999999999999999999999999999999999999999999";

    for (int i = m; i < n.length(); i++) {
        string s1 = n.substr(0, i);
        string s2 = n.substr(i);
        string temp1 = addMin(m - 1, s1);
        string temp = add(temp1, s2);
        if (Min.length() > temp.length() || (Min.length() == temp.length() && temp < Min)) {
            Min = temp;
        }
    }
    return  memo[key] = Min;
}

int main() {
    int m;
    string n;
    while (cin >> m >> n) {
        cout << addMin(m, n) << endl;
    }
    return 0;
}