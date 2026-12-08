/*
点从 1 编号，每点费用为 1，选点须选其父亲。
dp[u][j] 为 u 子树恰选 j 个点的最大价值，非空时必选 u，无解为 LLONG_MIN。
按两侧点数限制合并范围，时间、空间 O(nk)。
*/

V < V < ll > > tree_knapsack(const V < V < int > > &g, const V < ll > &val,
                             int k, int root = 1) {
    V < V < ll > > dp(g.size(), V < ll >(k + 1, LLONG_MIN));
    auto dfs = [&](auto &&self, int u, int fa) -> int {
        dp[u][0] = 0;
        if (k) dp[u][1] = val[u];
        int siz = min(k, 1);
        for (int v : g[u]) if (v != fa) {
            int cnt = self(self, v, u), lim = min(k, siz + cnt);
            for (int j = lim; j >= 2; j --)
                for (int t = max(1, j - siz); t <= min(cnt, j - 1); t ++)
                    dp[u][j] = max(dp[u][j], dp[u][j - t] + dp[v][t]);
            siz = lim;
        }
        return siz;
    };
    dfs(dfs, root, 0);
    return dp;
}

/*
auto dp = tree_knapsack(g, val, k);
ll ans = dp[1][k];
*/
