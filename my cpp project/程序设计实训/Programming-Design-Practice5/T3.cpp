#include<bits/stdc++.h>
using namespace std;

const int M = 2004; // 假设的最大边数

int n, r;
int q;
int fa[M];
int head[M];
int tot=0;
int ver[M];
int Next[M];
int ans[M];
int v[M];
vector<int> query[M], query_id[M];

void addEdge(int u, int v) {
    ver[++tot] = v;
    Next[tot] = head[u];
    head[u] = tot;
}

void addQuery(int u, int v, int id) {
    query[u].push_back(v);
    query_id[u].push_back(id);
    query[v].push_back(u);
    query_id[v].push_back(id);
}

int find(int x) {
    return fa[x] == x ? x : fa[x] = find(fa[x]);
}

void tarjan(int x) {
    v[x] = 1;
    for (int i = head[x]; i; i = Next[i]) {
        int y = ver[i];
        if (v[y]) continue; // 如果 y 已经被访问, 就跳过
        tarjan(y);
        fa[y] = x; // 设定 y 的父节点为 x
    }
    for (size_t i = 0; i < query[x].size(); i++) {
        int y = query[x][i], id = query_id[x][i];
        if (v[y] == 2) {
            ans[id] = find(y); // 将答案保存下来
        }
    }
    v[x] = 2;
}

int main() {
    cin >> n >> r;
    memset(v, 0, sizeof(v));
    for (int i = 0; i <= n; i++) fa[i] = i;

    // 读取边
    for (int i = 0; i < n-1; i++) {
        int u, v;
        cin >> u >> v;
        addEdge(u, v);
        addEdge(v, u); // 这里可考虑合并成一级函数调用
    }

    cin >> q;
    for (int i = 1; i <= q; i++) {
        int u, v;
        cin >> u >> v;
        if (u == v) ans[i] = u; // 自己到自己
        else addQuery(u, v, i);
    }

    tarjan(r);

    for (int i = 1; i <= q; i++)
        cout << ans[i] << endl; // 输出所有答案
    return 0;
}