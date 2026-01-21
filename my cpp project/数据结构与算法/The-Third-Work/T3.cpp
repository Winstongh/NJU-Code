#include <bits/stdc++.h>
using namespace std;

int dp[1005][1005]; // dp[i][j]表示前i个字符转化为前j个字符所需的最小次数

bool func(string s, string t, int q) {
    int len1 = s.length();
    int len2 = t.length();

    for (int i = 0; i <= len1; i++) dp[i][0] = i;
    for (int i = 0; i <= len2; i++) dp[0][i] = i;

    for (int i = 1; i <= len1; i++) {
        for (int j = 1; j <= len2; j++) {
            if (s[i - 1] == t[j - 1]) {
                dp[i][j] = dp[i - 1][j - 1];
            } else {
                dp[i][j] = min({dp[i - 1][j] + 1, // 删除
                                dp[i][j - 1] + 1, // 插入
                                dp[i - 1][j - 1] + 1}); // 替换
            }
        }
    }
    return dp[len1][len2] <= q;
}

int main() {
    int n, m;
    cin >> n >> m;
    vector<string> s(n + 1);
    for (int i = 1; i <= n; i++) {
        cin >> s[i];
    }

    vector<string> target(m + 1);
    vector<int> q(m + 1);
    for (int i = 1; i <= m; i++) {
        cin >> target[i] >> q[i];
        int count = 0;
        for (int j = 1; j <= n; j++) {
            if (func(s[j], target[i], q[i])) count++;
        }
        cout << count << endl;
    }

    return 0;
}