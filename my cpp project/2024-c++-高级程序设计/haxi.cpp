//
// Created by chenwang on 2024/6/16.
//
#include <map>
#include <string>
#include <unordered_map>
#include <vector>
#include<iostream>
using namespace std;
class DataClass {
private:
    std::vector<std::string> data_;

public:
    DataClass(const std::vector<std::string> &data) : data_(data) {}

    std::string HashKey() const {
        std::string haxi;
        for (const auto &str : data_) {
            haxi += str + ".";
        }
        return haxi;
    }

    bool operator==(const DataClass &dc) const {
        return data_ == dc.data_;
    }
};

// 不需要修改
struct DataClassHash {
    size_t operator()(const DataClass &dc) const {

        std::string str = dc.HashKey();

        return std::hash<std::string>()(str);
    }
};
int main() {
    std::unordered_map<DataClass, int, DataClassHash> data_map;
    DataClass d({"a", "b"});
    DataClass d2({"a", "b"});
    data_map[d]++;
    data_map[d2]++;

    DataClass test({"a", "b"});
    std::cout << data_map[test] << std::endl; // 2
    return 0;
}
