//
// Created by chenwang on 24-9-29.
//
#include<iostream>
using namespace std;
int t=0;
struct DblNode{
    int id;
    int data;
    DblNode *lLink;
    DblNode *rLink;

    DblNode(DblNode *left=NULL,DblNode * right=NULL)
            :lLink(left),rLink(right){id=t;}//构造函数

    DblNode(int value,DblNode* left=NULL, DblNode* right=NULL )
            :data(value),lLink(left),rLink(right){id=t;}//构造函数
};

class DblList{
private:
    DblNode* first;
public:
    DblList ( int value=0 ) ;
    ~DblList(){
        DblNode* cur=first->rLink;
        while(cur!=first){
            DblNode* nextNode = cur->rLink;
            delete cur;
            cur = nextNode;
        }
        delete first;
    }
    DblNode* search(int k);
    void insertLeft(int x);
    void insertRight(int x);

    void remove(int k);
    void insertKleft(int k,int x);
    void insertKright(int k,int x);
    friend ostream& operator<<(ostream& out,DblList& l);
};

DblList::DblList (int value) {
    first=new DblNode(value);
    t+=1;
    first->lLink=first;
    first->rLink=first;
}

void DblList::insertLeft (int x) {
    DblNode* newnode=new DblNode(x);
    t+=1;
    if(first->lLink==first){
        first->lLink=newnode;
        newnode->lLink=first;
        first->rLink=newnode;
        newnode->rLink=first;
    }else{
        newnode->rLink=first->rLink;
        first->rLink=newnode;
        newnode->rLink->lLink=newnode;
        newnode->lLink=first;
    }

}

void DblList::insertRight (int x) {
    DblNode* newnode=new DblNode(x);
    t+=1;
    if(first->rLink==first){
        first->rLink=newnode;
        newnode->rLink=first;
        first->lLink=newnode;
        newnode->lLink=first;
    }else{
        newnode->lLink=first->lLink;
        first->lLink=newnode;
        newnode->lLink->rLink=newnode;
        newnode->rLink=first;
    }
}

DblNode *DblList::search (int k) {
    DblNode* cur=first;
    while(cur->id!=k){
        cur=cur->rLink;
    }
    return cur;
}

void DblList::remove (int k) {
    DblNode* cur= search (k);
    cur->lLink->rLink=cur->rLink;
    cur->rLink->lLink=cur->lLink;
    delete cur;
}

void DblList::insertKleft (int k,int x) {
    DblNode* cur= search (k);
    DblNode* newnode=new DblNode(x);
    t+=1;
    newnode->lLink=cur->lLink;
    cur->lLink=newnode;
    newnode->lLink->rLink=newnode;
    newnode->rLink=cur;
}

void DblList::insertKright (int k,int x) {
    DblNode* cur= search (k);
    DblNode* newnode=new DblNode(x);
    t+=1;
    newnode->rLink=cur->rLink;
    cur->rLink=newnode;
    newnode->rLink->lLink=newnode;
    newnode->lLink=cur;

}

ostream &operator<< (ostream &out, DblList &l) {
    DblNode* cur=l.first->rLink;
    while(cur!=l.first){
        out<<cur->data<<" ";
        cur=cur->rLink;
    }
    out<<endl;
    return out;
}


int main(){
    DblList l(0);
    int m;
    cin>>m;
    string s;
    for(int i=0;i<m;i++){
        int x=0, k=0;
        cin>>s;
        if(s=="L"){
            cin>>x;
            l.insertLeft (x);
        }else if(s=="R"){
            cin>>x;
            l.insertRight (x);
        }else if(s=="D"){
            cin>>k;
            l.remove (k);
        }else if(s=="IL"){
            cin>>k>>x;
            l. insertKleft (k,x);
        }else if(s=="IR"){
            cin>>k>>x;
            l. insertKright (k,x);
        }
    }
    cout<<l;
    return 0;
}