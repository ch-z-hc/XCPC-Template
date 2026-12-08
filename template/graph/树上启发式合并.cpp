/*
树上启发式合并（DSU on Tree），1-based 闭区间 DFS 序 [in[u], out[u]]。
增删回调传顶点，互逆，调用 query(u) 时恰好保留 u 整棵子树。共 O(n log n) 次增删、n 次查询。
*/

struct DSUOnTree {
    int n = 0, tim = 0;
    V < V < int > > g;
    V < int > siz, son, in, out, ord;

    DSUOnTree(int n_ = 0) { init(n_); }

    void init(int n_) {
        n = n_; tim = 0;
        g.assign(n + 1, {});
        siz.assign(n + 1, 0); son.assign(n + 1, 0);
        in.assign(n + 1, 0); out.assign(n + 1, 0);
        ord.assign(n + 1, 0);
    }

    void add_edge(int u, int v) {
        g[u].push_back(v); g[v].push_back(u);
    }

    void dfs_size(int u, int fa) {
        in[u] = ++ tim; ord[tim] = u;
        siz[u] = 1; son[u] = 0;
        for (int v : g[u])
            if (v != fa) {
                dfs_size(v, u);
                siz[u] += siz[v];
                if (siz[v] > siz[son[u]]) son[u] = v;
            }
        out[u] = tim;
    }

    template < class A, class D, class Q >
    void solve(int root, A add, D del, Q query) {
        if (!n) return;
        tim = 0;
        dfs_size(root, 0);
        auto dfs = [&](auto &&self, int u, int fa, bool keep) -> void {
            for (int v : g[u])
                if (v != fa && v != son[u]) self(self, v, u, 0);
            if (son[u]) self(self, son[u], u, 1);
            for (int v : g[u])
                if (v != fa && v != son[u])
                    for (int i = in[v]; i <= out[v]; i ++) add(ord[i]);
            add(u);
            query(u);
            if (!keep)
                for (int i = in[u]; i <= out[u]; i ++) del(ord[i]);
        };
        dfs(dfs, root, 0, 0);
    }
};

/*
DSUOnTree dsu(n);
for (auto [u, v] : edges) dsu.add_edge(u, v);
V < int > cnt(m + 1), ans(n + 1); int kinds = 0;
dsu.solve(1,
    [&](int u) { if (cnt[color[u]] ++ == 0) kinds ++; },
    [&](int u) { if (-- cnt[color[u]] == 0) kinds --; },
    [&](int u) { ans[u] = kinds; });
*/
