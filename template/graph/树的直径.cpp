// 非负权连通树的最远点与直径，O(n)。邻接表 g[u] 存 {v, w}。

pair < int, ll > tree_farthest(const V < V < pair < int, ll > > > &g, int s) {
    pair < int, ll > ans = {s, 0};
    auto dfs = [&](auto &&self, int u, int fa, ll dis) -> void {
        if (dis > ans.se) ans = {u, dis};
        for (auto [v, w] : g[u])
            if (v != fa) self(self, v, u, dis + w);
    };
    dfs(dfs, s, 0, 0);
    return ans;
}

tuple < int, int, ll > tree_diameter(const V < V < pair < int, ll > > > &g) {
    if (g.size() <= 1) return {0, 0, 0};
    int u = tree_farthest(g, 1).fi;
    auto [v, len] = tree_farthest(g, u);
    return {u, v, len};
}

/*
V < V < pair < int, ll > > > g(3);
g[1].push_back({2, 7}); g[2].push_back({1, 7});
auto [far, dist] = tree_farthest(g, 1);
auto [u, v, len] = tree_diameter(g);
*/
