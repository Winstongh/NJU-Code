//
// Created by chenwang on 24-12-26.
//
#include<bits/stdc++.h>
using namespace std;

int max_difference_after_sorting(int n, int p, int q, vector<int>& A) {
    vector<int> temp=A;
    sort(temp.begin()+p-1,temp.begin()+q);
    int m=temp[q]-temp[p];
    bool use[200001]={0};
    //往右走
    for (int l = q-1; l <= n-1; ++l) {
        if(temp[l]<=temp[p-1]||temp[l]>=temp[q-1]){
            use[l]=true;
        }
    }
    //往左走
    for (int r = p-1; r >= 0; --r) {
        if(temp[r]>=temp[q-1]||temp[r]<=temp[p-1])use[r]=true;
    }

    for (int l = p-1; l >= 0; --l) {
        if(use[l]){
            for (int r = q-1; r < n; ++r) {
                if(use[r]){
                        sort(temp.begin() + l, temp.begin() + r+1);
                        int cur = temp[q - 1] - temp[p - 1];
                        m = max(m, cur);
                }
            }
        }

    }

    return m;
}

int main() {
    int n, p, q;
    cin >> n >> p >> q;
    vector<int> A(n);
    for (int i = 0; i < n; ++i) {
        cin >> A[i];
    }
    cout << max_difference_after_sorting(n, p, q, A) << endl;

    return 0;
}