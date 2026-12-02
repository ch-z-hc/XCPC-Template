// 求树上每个点到所有点的距离和，O(n)。输入为 1-based 连通树，可有负边权，距离及乘积须放入 ll。

#include <bits/stdc++.h>

#define V vector
typedef long long ll;
using namespace std;

using Graph = V < V < pair < int, ll > > >;

V < ll > reroot(const Graph &g) {
    int n = int(g.size()) - 1;
    if (n <= 0) return {};
    V < ll > siz(n + 1, 1), ans(n + 1);
    unsigned long long total = 0;
    auto dfs1 = [&](auto &&self, int u, int fa) -> void {
        for (auto [v, w] : g[u])
            if (v != fa) {
                self(self, v, u);
                siz[u] += siz[v];
                total += 1ull * siz[v] * w;
            }
    };
    auto dfs2 = [&](auto &&self, int u, int fa) -> void {
        for (auto [v, w] : g[u])
            if (v != fa) {
                ans[v] = ans[u] + (ll(n) - 2 * siz[v]) * w;
                self(self, v, u);
            }
    };
    dfs1(dfs1, 1, 0);
    ans[1] = ll(total);
    dfs2(dfs2, 1, 0);
    return ans;
}

// V < ll > sum = reroot(g);
