// 树上距离和（换根 DP），O(n)。g[u] 存 {v, w}，点从 1 编号，允许负权，答案须放入 ll。

V < ll > reroot(const V < V < pair < int, ll > > > &g) {
    int n = int(g.size()) - 1;
    if (n <= 0) return {};
    V < ll > siz(n + 1, 1), ans(n + 1);
    __int128_t total = 0;
    auto dfs1 = [&](auto &&self, int u, int fa) -> void {
        for (auto [v, w] : g[u])
            if (v != fa) {
                self(self, v, u);
                siz[u] += siz[v];
                total += (__int128_t)siz[v] * w;
            }
    };
    auto dfs2 = [&](auto &&self, int u, int fa) -> void {
        for (auto [v, w] : g[u])
            if (v != fa) {
                ans[v] = ans[u] + (__int128_t)(n - 2 * siz[v]) * w;
                self(self, v, u);
            }
    };
    dfs1(dfs1, 1, 0);
    ans[1] = total;
    dfs2(dfs2, 1, 0);
    return ans;
}

/*
V < V < pair < int, ll > > > g(n + 1);
g[u].push_back({v, w}); g[v].push_back({u, w});
V < ll > sum = reroot(g);
*/
