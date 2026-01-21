#include <iostream>
#include <vector>
using namespace std;

class Matrix {
private:
    int row;
    int line;
    vector<vector<int>> p_data;

public:
    Matrix(int r = 0, int l = 0) : row(r), line(l), p_data(r, vector<int>(l)) {}

    int& operator()(int i, int j) {
        return p_data[i][j];
    }

    vector<int>& operator[](int j) {
        return p_data[j];
    }

};

int main() {
    Matrix m1(3, 4);
    int i, j;
    for (i = 0; i < 3; ++i) {
        for (j = 0; j < 4; j++) {
            m1[i][j] = i * 4 + j;
        }
    }

    for (i = 0; i < 3; ++i) {
        for (j = 0; j < 4; j++) {
            cout << m1(i, j) << ", ";
        }
        cout << endl;
    }

    return 0;
}