#include<bits/stdc++.h>

using namespace std;

const int INF = 0x3f3f3f3f;

int main() {
    int n, m, s;
    cin >> n >> m >> s;

    vector<vector<pair<int, int>>> edge(n + 1);

    int v1, v2, w;
    for (int i = 0; i < m; i++) {
        cin >> v1 >> v2 >> w;
        edge[v1].push_back({v2, w});
    }

    vector<int> dist(n + 1, INF);
    vector<bool> a(n + 1, false);
    dist[s] = 0;

    for (auto& edge_info : edge[s]) {
        int v = edge_info.first;
        int weight = edge_info.second;
        dist[v]=weight;
    }

    for (int t = 1; t <= n - 1; t++) {

        int min_dist = INF;
        int min_v = -1;

        for (int i = 1; i <= n; i++) {
            if (!a[i] && dist[i] < min_dist) {
                min_dist = dist[i];
                min_v = i;
            }
        }

        if (min_v == -1) break;

        a[min_v] = true;

        for (auto& edge_info : edge[min_v]) {
            int v = edge_info.first;
            int weight = edge_info.second;

            if (dist[min_v] + weight < dist[v]) {
                dist[v] = dist[min_v] + weight;
            }
        }
    }

    // 输出结果
    for (int i = 1; i <= n; i++) {
        if (dist[i] == INF) {
            cout << "NA ";
        } else {
            cout << dist[i] << " ";
        }
    }

    return 0;
}
