//
// Created by chenwang on 2024/5/11.
//
// MyMap.h
// 注意：当前文件为MyMap.h，请在MyMap.cpp中实现各成员函数！
// 注意：当前文件为MyMap.h，请在MyMap.cpp中实现各成员函数！
// 注意：当前文件为MyMap.h，请在MyMap.cpp中实现各成员函数！
#include<string>
#include<iostream>
#include<cstring>
// #include<vector>
// #include<list>
using namespace std;
/*
如果你要实现开散列哈希映射，你可以使用这个哈希函数，也可以自行设计哈希函数
inline unsigned hashFunc(const string & s)
{
    unsigned int seed = 131; // 31 131 1313 13131 131313 etc..
    unsigned int hash = 0;

    for (int i = 0; i < s.size(); ++i)
    {
        hash = hash * seed + (s[i]);
    }

    return (hash & 0x7FFFFFFF);
}
*/
struct MapNode {
    string k; // key
    int v; // value
};

class Map {
private:
    int sz;
    struct Node{
        MapNode n;
        Node *next;
    }*head;
public:
    Map(); // 构造函数，构造一个空映射表，初始化数据成员
    ~Map(); // 析构函数，释放申请的内存空间

    bool insert(const string& key, int value); // 插入键值到映射表中
    // 成功插入返回true；若对应键已存在旧值，插入失败，返回false

    bool erase(const string &key); // 删除该键的键值对
    // 成功删除返回true；若不存在对应键的键值对，删除失败，返回false

    bool find(const string &key); // 返回映射表中是否含有对应键的键值对

    int & operator[](const string &key); // 数组下标访问操作符重载
    // 可以通过下标访问的方式直接用键得到值的引用
    // 需要注意的是，如果用下标访问的方式访问了不存在的key，你需要为该key创建一个键值对
    // 此法创建的值初始为0，你需要返回该值的引用

    int size() const; // 返回映射表中当前记录的键值对总数
};
Map::Map() {
    sz=0;
    head=NULL;
}

Map::~Map() {
    while (head != NULL)
    {
        Node *n = head;
        head = head->next;
        delete n;
    }
}

bool Map::insert(const string& key, int value) {
//    for(int i=0;i<sz;i++){
//        if(n[i].k==key){
//            return false;
//        }
//    }
//
//    n[sz].k=key;
//    sz++;
//    n=new MapNode[sz+1];
//    n[sz].v=value;
//    return true;
      if(find(key))return false;

      Node *newnode=new Node;
      newnode->n.k=key;
      newnode->n.v=value;

      if(head==NULL){
          head=newnode;
      }else{
          Node *cur=head;
          while (cur->next != NULL) {
              cur = cur->next;
          }
          cur->next=newnode;
      }
      sz++;
      return true;
}

bool Map::find(const string& key) {
//    for(int i=0;i<sz;i++){
//        if(n[i].k==key){
//            return true;
//        }
//    }
//    return false;
    Node *cur=new Node;
    cur=head;
    while(cur!=NULL){
        if(cur->n.k==key){
            return true;
        }else{
            cur=cur->next;
        }
    }
    return false;
}

bool Map::erase(const string& key) {
    Node *node=head;
    Node *pre=NULL;
    while(node!=NULL){
        if(node->n.k==key){
            if(node==head){
                head=head->next;
                delete node;
                sz--;
                return true;
            }else{
                pre->next=node->next;
                delete node;
                sz--;
                return true;
            }
        }else{
            pre=node;
            node=node->next;
        }
    }
    return false;
}

int & Map::operator[](const string &key) {
//    for(int i=0;i<sz;i++){
//        if(n[i].k==key){
//            *useless=n[i].v;
//            return *useless;
//        }
//    }
//    n[sz].k=key;
//    sz++;
//    *useless=0;
    Node *node=head;
    while(node!=NULL){
        if(node->n.k==key){
            return node->n.v;
        }else{
            node=node->next;
        }
    }
    Map::insert(key,0);
    return Map::operator[](key) ;
}

int Map::size() const {
    return sz;
}

int main(){
    Map id2grade;
// 插入两个键值对
    id2grade.insert("202200001", 99);
    id2grade.insert("202200002", 98);

// 删除一个已经存在的键："202200002"后查找不到改键；删除一个不存在的键；
    std::cout << id2grade.erase("202200002") << std::endl; // 1(true)
    std::cout << id2grade.find("202200002") << std::endl; // 0(false)
    std::cout << id2grade.erase("202200000") << std::endl; // 0(false)
    std::cout << id2grade.size() << std::endl; // 1
// 用下标访问方式查询键对应的值，包含已存在的键值对和不存在的键值对
// 注意，用下标访问的方式访问了不存在的key，你需要为该key创建一个键值对，值的初始值为0
    std::cout << id2grade["202200001"] << std::endl; // 99
    std::cout << id2grade["202200002"] << std::endl; // 0
    std::cout << id2grade.find("202200002") << std::endl; // 1(true)
    std::cout << id2grade.size() << std::endl; // 2
// 用insert插入键值对，但该键已存在，插入失败，原有的键值对不变
    std::cout << id2grade.insert("202200002", 100) << std::endl; // 0(false)
    std::cout << id2grade["202200002"] << std::endl; // 0
    std::cout << id2grade.size() << std::endl; // 2
// 用下标访问方式修改键值对
    id2grade["202200002"] = 95;
    id2grade["DZ00001"] = 100;
    std::cout << id2grade["202200002"] << std::endl; // 95
    std::cout << id2grade["DZ00001"] << std::endl; // 100
    std::cout << id2grade.size() << std::endl; // 3
    return 0;
}