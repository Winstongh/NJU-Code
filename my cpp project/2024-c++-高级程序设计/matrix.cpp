//
// Created by chenwang on 2024/4/19.
//
#include <iostream>
using namespace std;
// 补充代码
#include <vector>
class Matrix{
private:
    int row;
    int line;
//    vector<vector<int>> p_data;
    int** data;
public:
    Matrix(int r=0,int l=0,int **p_data=NULL){
        row=r;
        line=l;
        data=new int*[row];
        for(int i=0;i<row;++i){
            data[i]=new int[line];
        }
    }
    ~Matrix(){
        for(int i=0;i<row;++i){
            delete []data[i];
        }
        delete[] data;
    }
    Matrix& operator = (const Matrix& m){
        if(&m==this)return *this;
        for(int i=0;i<row;++i){
            delete []data[i];
        }
        delete[] data;
        row=m.row;
        line=m.line;

//        data.resize(row);
//        for (int i = 0; i < row; ++i) {
//            data[i].resize(line);
//        }
        data=new int*[row];
        for(int i=0;i<row;++i){
            data[i]=new int[line];
        }

        for(int i=0;i<row;++i){
            for(int j=0;j<line;++j){
                data[i][j]=m.data[i][j];
            }
        }
        return *this;
    }
    int& operator ()(int i,int j){
        return data[i][j];
    }
    int* operator[](int j) {
        return data[j];
    }
};
int main(){
    Matrix m1(3,4);
    int i, j;
    for(i = 0; i < 3; ++i){
        for(j = 0; j < 4; j++){
            m1[i][j] = i * 4 + j;
        }
    }
    for(i = 0; i < 3; ++i){
        for(j = 0; j < 4; j++){
            cout << m1(i,j) << ", ";
        }
        cout << endl;
    }
    cout << "next" << endl;
    Matrix m2;
    m2 = m1;
    for(i = 0; i < 3; ++i){
        for(j = 0; j < 4; j++){
            cout << m2[i][j] << ",";
            m2[i][j] += 1;
        }
        cout << endl;
    }
    cout << "next" << endl;
    for(i = 0; i < 3; ++i){
        for(j = 0; j < 4; j++){
            cout << m1(i,j) << ", ";
        }
        cout << endl;
    }
    cout << "next" << endl;
    for(i = 0; i < 3; ++i){
        for(j = 0; j < 4; j++){
            cout << m2(i,j) << ", ";
        }
        cout << endl;
    }
    return 0;
}
// your code here
//class Matrix{
//private:
//    int row;
//    int line;
//    vector<vector<int>> p_data;
//public:
//    Matrix(int r=0,int l=0,int **p_data=NULL):p_data(r, vector<int>(l)){
//        row=r;
//        line=l;
//
//    }
//    Matrix& operator = (const Matrix& m){
//        if(&m==this)return *this;
//        row=m.row;
//        line=m.line;
//        p_data.resize(row);
//        for (int i = 0; i < row; ++i) {
//            p_data[i].resize(line);
//        }
//        for(int i=0;i<row;++i){
//            for(int j=0;j<line;++j){
//                p_data[i][j]=m.p_data[i][j];
//            }
//        }
//        return *this;
//    }
//    int& operator ()(int i,int j){
//        return p_data[i][j];
//    }
//    vector<int>& operator[](int j) {
//        return p_data[j];
//    }
//};