/*
有向图欧拉路，O(n + m)。顶点从 1 编号，n >= 1，最深递归 O(m)。
返回顶点序列，无解时为空，无边时为 {1}。
*/

#include <bits/stdc++.h>

#define V vector
#define pii pair < int, int >
using namespace std;

V < int > euler_d(int n, const V < pii > &edges) {
    V < V < int > > g(n + 1);
    V < int > deg(n + 1), cur(n + 1);
    for (auto [u, v] : edges) {
        g[u].push_back(v);
        ++ deg[u]; -- deg[v];
    }
    int s = 0, starts = 0;
    for (int u = 1; u <= n; u ++) {
        if (!s && !g[u].empty()) s = u;
        if (abs(deg[u]) > 1) return {};
        if (deg[u] == 1) {
            if (++ starts > 1) return {};
            s = u;
        }
    }
    if (!s) return {1};
    V < int > ans;
    auto dfs = [&](auto &&self, int u) -> void {
        while (cur[u] < int(g[u].size())) self(self, g[u][cur[u] ++]);
        ans.push_back(u);
    };
    dfs(dfs, s);
    if (int(ans.size()) != int(edges.size()) + 1) return {};
    reverse(ans.begin(), ans.end());
    return ans;
}

// auto path = euler_d(3, {{1, 2}, {2, 3}});
