// 倍增求最近公共祖先、k 级祖先与树上距离。预处理 O(n log n)，查询 O(log n)。

struct LCA {
    int n = 0, lg = 1;
    V < V < int > > g, up;
    V < int > dep;

    LCA(int n_ = 0) { init(n_); }

    void init(int n_) {
        n = n_;
        lg = n > 0 ? __lg(n) + 1 : 1;
        g.assign(n + 1, {});
        up.assign(lg, V < int >(n + 1));
        dep.assign(n + 1, 0);
    }

    void add_edge(int u, int v) {
        g[u].push_back(v); g[v].push_back(u);
    }

    void dfs(int u, int p) {
        up[0][u] = p;
        for (int j = 1; j < lg; j ++) up[j][u] = up[j - 1][up[j - 1][u]];
        for (int v : g[u])
            if (v != p) {
                dep[v] = dep[u] + 1;
                dfs(v, u);
            }
    }

    void build(int root = 1) {
        dep[root] = 0;
        if (n) dfs(root, 0);
    }

    int kth(int u, int k) {
        for (int j = 0; j < lg && u; j ++)
            if (k >> j & 1) u = up[j][u];
        return u;
    }

    int lca(int u, int v) {
        if (dep[u] < dep[v]) swap(u, v);
        u = kth(u, dep[u] - dep[v]);
        if (u == v) return u;
        for (int j = lg - 1; j >= 0; j --)
            if (up[j][u] != up[j][v]) u = up[j][u], v = up[j][v];
        return up[0][u];
    }

    int dist(int u, int v) { return dep[u] + dep[v] - 2 * dep[lca(u, v)]; }
};

/*
LCA tree(n); tree.add_edge(u, v); tree.build(1);
int p = tree.lca(u, v), anc = tree.kth(u, 2), d = tree.dist(u, v);
*/
