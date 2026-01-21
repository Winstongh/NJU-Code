////
//// Created by chenwang on 24-11-15.
////
//#include <bits/stdc++.h>
//using namespace std;
//
////数组转化为集合
//set<string> arrarToSet(const vector<string>& a) {
//    set<string> res;
//    for (const auto& str : a) {
//        res.insert(str);
//    }
//    return res;
//}
//
//unordered_map<string, int> countFrequency(set<string>& s_set,vector<string>& a) {
//    unordered_map<string, int> freq;
//    for (const auto& str : a) {
//        if(s_set.find(str)!=s_set.end()){
//            freq[str]++;
//        }
//    }
//    return freq;
//}
//
////判断交集的数量
//int intersection_num1(const vector<string>& s1, const set<string>& s2) {
//    int num = 0;
//    for (int i = 0; i < s1.size(); ++i) {
//        if (s2.find(s1[i]) != s2.end()) {
//            num++;
//        }
//    }
//    return num;
//}
//
//pair<int, int> findMin(vector<string>& s, vector<string>& a) {
//    set<string> s_set = arrarToSet(s);
//    unordered_map<string, int> s_freq = countFrequency(s_set, a);  // s 元素在 a 中出现的频率
//
//    for(int i=0;i<a.size();i++){
//        if(s_set.find(a[i])!=s_set.end()){
//            break;
//        }
//        a.erase(a.begin());
//    }
//
//    for(int i=a.size()-1;i>=0;i--){
//        if(s_set.find(a[i])!=s_set.end()){
//            break;
//        }
//        a. pop_back ();
//    }
//
//    int num_max = intersection_num1(s, arrarToSet(a));
//    int res_num = num_max;  // res_num
//    int res_len = a.size();
//
//    int cur_len = res_len - 1;
//
//    while (cur_len > 0) {
//        bool isfind = false;//找到当前长度满足条件的了
//
//        for (int l = 0; l <= res_len - cur_len; ++l) {
//            bool issatisfy=true;
//            int r = l + cur_len;
//            // 临时记录减去的元素
//            unordered_map<string, int> temp_decrements;
//            //左边
//            for (int i = 0; i < l; i++) {
//                if (s_set.find(a[i]) != s_set.end()) {
//                    s_freq[a[i]]--;
//                    temp_decrements[a[i]]++;
//                    if (s_freq[a[i]] == 0) {
//                        issatisfy=false;
//                        break;
//                    }
//                }
//            }
//
//            if(!issatisfy){
//                for (const auto& entry : temp_decrements) {
//                    s_freq[entry.first] += entry.second;  // 恢复元素的频率
//                }
//                continue;
//            }
//            //右边
//            for (int i = r; i < a.size(); i++) {
//                if (s_set.find(a[i]) != s_set.end()) {
//                    s_freq[a[i]]--;
//                    temp_decrements[a[i]]++;  // 记录被减去的元素
//                    if (s_freq[a[i]] == 0) {
//                        issatisfy=false;
//                        break;
//                    }
//                }
//            }
//            for (const auto& entry : temp_decrements) {
//                s_freq[entry.first] += entry.second;  // 恢复元素的频率
//            }
//            if(!issatisfy){
//                continue;
//            }else{
//                isfind=true;
//                break;
//            }
//        }
//
//        if (!isfind) {
//            return {res_num, cur_len+1};
//        }
//        cur_len--;
//    }
//
//    return {res_num, res_len};
//}
//
//int main() {
//    int n;
//    cin >> n;
//    vector<string> s(n);
//    for (int i = 0; i < n; ++i) {
//        cin >> s[i];
//    }
//
//    int m;
//    cin >> m;
//    vector<string> a(m);
//    for (int i = 0; i < m; ++i) {
//        cin >> a[i];
//    }
//
//    auto result = findMin(s, a);
//    cout << result.first << endl;
//    cout << result.second << endl;
//
//    return 0;
//}
//
// Created by chenwang on 24-11-15.
//
#include <bits/stdc++.h>
using namespace std;

//数组转化为集合
set<string> arrarToSet(const vector<string>& a) {
    set<string> res;
    for (const auto& str : a) {
        res.insert(str);
    }
    return res;
}

//判断交集的数量
int intersection_num(const vector<string>& s1, const set<string>& s2) {
    int num = 0;
    for (int i = 0; i < s1.size(); ++i) {
        if (s2.find(s1[i]) != s2.end()) {
            num++;
        }
    }
    return num;
}

pair<int, int> findMin(vector<string>& s, vector<string>& a) {

    set<string> s_set = arrarToSet(s);
    unordered_map<string, int> s_freq ;  // s 元素在 a 中出现的频率

    int res_num = intersection_num(s, arrarToSet(a));;  // res_num
    int cur_num=0;

    int res_len = a.size();
    int cur_len=0;

    int l=0;

    for(int r=0;r<a.size();r++){

        if(s_set.find(a[r])!=s_set.end()){
            if(s_freq[a[r]]==0)cur_num++;
            s_freq[a[r]]++;
        }

        while(cur_num==res_num){
            cur_len=r-l+1;
            res_len=min(cur_len,res_len);
            if (s_set.find(a[l]) != s_set.end()) {
                s_freq[a[l]]--;
                if (s_freq[a[l]] == 0) {
                    cur_num--; // 减少唯一字符串的计数
                }
            }
            l++;
        }

    }
    return {res_num, res_len};
}

int main() {
    int n;
    cin >> n;
    vector<string> s(n);
    for (int i = 0; i < n; ++i) {
        cin >> s[i];
    }

    int m;
    cin >> m;
    vector<string> a(m);
    for (int i = 0; i < m; ++i) {
        cin >> a[i];
    }

    auto result = findMin(s, a);
    cout << result.first << endl;
    cout << result.second << endl;

    return 0;
}