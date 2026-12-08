/*
离线处理树上路径询问（1-based），增删回调传顶点编号。先 build 再记录询问。
建表 O(n log n)，排序 O(q log q)，移动 O(n sqrt(q) + q) 次。
*/

struct MoTree {
    struct Query {
        int l, r, extra, id;
    };
    int n = 0, lg = 0, timer = 0;
    V < V < int > > g, up;
    V < int > in, out, ord, dep;
    V < Query > qs;

    MoTree(int n_ = 0) { init(n_); }
    void init(int n_) {
        n = n_;
        g.assign(n + 1, {});
        qs.clear();
    }
    void add_edge(int u, int v) {
        g[u].push_back(v);
        g[v].push_back(u);
    }
    void dfs(int u, int fa) {
        up[0][u] = fa;
        dep[u] = dep[fa] + 1;
        for (int j = 1; j < lg; j ++) up[j][u] = up[j - 1][up[j - 1][u]];
        in[u] = ++ timer;
        ord[timer] = u;
        for (int v : g[u])
            if (v != fa) dfs(v, u);
        out[u] = ++ timer;
        ord[timer] = u;
    }
    void build(int root = 1) {
        lg = n > 0 ? __lg(n) + 1 : 1;
        up.assign(lg, V < int >(n + 1));
        in.assign(n + 1, 0);
        out = dep = in;
        ord.assign(2 * n + 1, 0);
        timer = 0;
        qs.clear();
        if (n) dfs(root, 0);
    }
    int lca(int u, int v) {
        if (dep[u] < dep[v]) swap(u, v);
        int d = dep[u] - dep[v];
        for (int j = 0; j < lg; j ++)
            if (d >> j & 1) u = up[j][u];
        if (u == v) return u;
        for (int j = lg - 1; j >= 0; j --)
            if (up[j][u] != up[j][v]) u = up[j][u], v = up[j][v];
        return up[0][u];
    }
    int query(int u, int v) {
        if (in[u] > in[v]) swap(u, v);
        int z = lca(u, v), id = int(qs.size());
        if (z == u) qs.push_back({in[u], in[v], 0, id});
        else qs.push_back({out[u], in[v], z, id});
        return id;
    }
    template < class A, class D, class Q >
    void solve(A add, D del, Q answer) {
        if (qs.empty()) return;
        auto queries = qs;
        int B = max(1, int(2 * n / sqrt(double(qs.size()))));
        sort(queries.begin(), queries.end(), [&](Query a, Query b) {
            int ba = (a.l - 1) / B, bb = (b.l - 1) / B;
            if (ba != bb) return ba < bb;
            return (ba & 1) ? a.r > b.r : a.r < b.r;
        });
        V < char > vis(n + 1);
        auto toggle = [&](int u) {
            if (vis[u]) del(u);
            else add(u);
            vis[u] ^= 1;
        };
        int l = 1, r = 0;
        for (auto q : queries) {
            while (l > q.l) toggle(ord[-- l]);
            while (r < q.r) toggle(ord[++ r]);
            while (l < q.l) toggle(ord[l ++]);
            while (r > q.r) toggle(ord[r --]);
            if (q.extra) toggle(q.extra);
            answer(q.id);
            if (q.extra) toggle(q.extra);
        }
    }
};

/*
MoTree mo(n);
for (auto [u, v] : edges) mo.add_edge(u, v);
mo.build(); int id = mo.query(u, v);
V < int > cnt(m + 1), ans(mo.qs.size()); int kinds = 0;
mo.solve(
    [&](int u) { if (cnt[color[u]] ++ == 0) kinds ++; },
    [&](int u) { if (-- cnt[color[u]] == 0) kinds --; },
    [&](int id) { ans[id] = kinds; });
*/
