/*
无向图欧拉路，O(n + m)。顶点从 1 编号，n >= 1，每条边只给一次。最深递归 O(m)。
返回顶点序列，无解时为空，无边时为 {1}。
*/

#include <bits/stdc++.h>

#define V vector
#define pii pair < int, int >
using namespace std;

V < int > euler_u(int n, const V < pii > &edges) {
    V < V < pii > > g(n + 1);
    V < int > cur(n + 1);
    for (int i = 0; i < int(edges.size()); i ++) {
        auto [u, v] = edges[i];
        g[u].push_back({v, i});
        g[v].push_back({u, i});
    }
    int s = 0, odd = 0;
    for (int u = 1; u <= n; u ++) {
        if (!s && !g[u].empty()) s = u;
        if (g[u].size() & 1) {
            ++ odd;
            s = u;
        }
    }
    if (odd > 2) return {};
    if (!s) return {1};
    V < char > vis(edges.size());
    V < int > ans;
    auto dfs = [&](auto &&self, int u) -> void {
        while (cur[u] < int(g[u].size())) {
            auto [v, id] = g[u][cur[u] ++];
            if (vis[id]) continue;
            vis[id] = 1;
            self(self, v);
        }
        ans.push_back(u);
    };
    dfs(dfs, s);
    if (int(ans.size()) != int(edges.size()) + 1) return {};
    reverse(ans.begin(), ans.end());
    return ans;
}

// auto path = euler_u(3, {{1, 2}, {2, 3}});
