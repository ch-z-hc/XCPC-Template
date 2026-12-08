/*
点从 1 编号，选点须选其父亲，点费用 w[u] 为非负整数。求总费用不超过 m 的最大价值，可不选。
按 DFS 先序转移，不选 u 就跳过整棵子树，时间、空间 O(nm)。
*/

ll dependency_knapsack(const V < V < int > > &g, const V < int > &w,
                       const V < ll > &val, int m, int root = 1) {
    int n = int(g.size()) - 1, cnt = 0;
    V < int > seq(n + 1), nxt(n + 1);
    auto dfs = [&](auto &&self, int u, int fa) -> void {
        int i = ++ cnt;
        seq[i] = u;
        for (int v : g[u]) if (v != fa) self(self, v, u);
        nxt[i] = cnt + 1;
    };
    dfs(dfs, root, 0);

    V < V < ll > > dp(n + 2, V < ll >(m + 1));
    for (int i = n; i >= 1; i --) {
        int u = seq[i];
        for (int j = 0; j <= m; j ++) {
            dp[i][j] = dp[nxt[i]][j];
            if (w[u] <= j)
                dp[i][j] = max(dp[i][j], val[u] + dp[i + 1][j - w[u]]);
        }
    }
    return dp[1][m];
}

/*
ll ans = dependency_knapsack(g, w, val, m);
*/
