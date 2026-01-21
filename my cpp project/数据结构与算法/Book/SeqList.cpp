//
// Created by chenwang on 24-9-15.
//
#include"seqList.h"

template<class T,class E>
SeqList<T,E>::SeqList (int sz) {
    if(sz>0){
        maxSize=sz;
        n=0;
        data=new E[maxSize];
        if(data==NULL){
            cerr<<"error"<<endl;
            exit(1);
        }
    }
}

template<class T,class E>
SeqList<T,E>::SeqList (SeqList<T,E>& L) {
    maxSize=L.Size();
    n=L.Length();
    data=new E[maxSize];
    if(data==NULL){
        cerr<<"error"<<endl;
        exit(1);
    }
    for(int i=1;i<=n;i++){
        data[i-1]=L.getData(i);//?????????????????????????????????????????????????????
    }
}

template<class T,class E>
int SeqList<T,E>::Search(T x) const {
    for(int i=1;i<=n;i++){
        if(data[i-1]==x)return i;
    }
    return 0;
}


template<class T, class E>
int SeqList<T, E>::Locate (int i) const {

}

template<class T, class E>
bool SeqList<T, E>::Insert (int i, E x) {
    if(n==maxSize)return false;
    if(i<1||i>n+1)return false;
    for(int j=n;j>=i;j--){
        data[j]=data[j-1];
    }
    data[i-1]=x;
    n++;
    return true;
}



template<class T, class E>
bool SeqList<T, E>::Remove (int i, E &x) {
   if(n==0)return false;
   if(i<1||i>n)return false;
   x=data[i-1];
   for(int j=i-1;j<n-1;j++){
       data[j]=data[j+1];
   }
   n--;
   return true;
}




int main(){

    return 0;
}