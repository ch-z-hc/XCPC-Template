/*
线段树分治：时间为 1 ~ q，在 l 加入、在 d 删除的操作覆盖 [l, d - 1]，一直有效覆盖 [l, q]。
依赖「可撤销并查集」，动态连通性总时间 O(n + (m log q + q) log n)。换题时改 edge / ask / dfs。
*/

struct SegDiv {
    int q = 0;
    V < V < int > > tr;
    RollbackDSU dsu;
    V < pii > edge, ask;
    V < int > ans;

    void init(int n, int q_) {
        q = max(0, q_);
        tr.assign(q * 4 + 5, {});
        dsu.init(n);
        edge.clear();
        ask.assign(q + 1, {0, 0});
        ans.assign(q + 1, 0);
    }

    void add(int p, int l, int r, int x, int y, int id) {
        if (x <= l && r <= y) { tr[p].push_back(id); return; }
        int mid = (l + r) / 2;
        if (x <= mid) add(p * 2, l, mid, x, y, id);
        if (y > mid) add(p * 2 + 1, mid + 1, r, x, y, id);
    }

    void add(int l, int r, int id) {
        if (q && l <= r) add(1, 1, q, l, r, id);
    }

    void dfs(int p, int l, int r) {
        int snap = dsu.snapshot();
        for (int id : tr[p]) dsu.merge(edge[id].fi, edge[id].se);
        if (l == r) {
            auto [u, v] = ask[l];
            if (u) ans[l] = dsu.same(u, v);
        } else {
            int mid = (l + r) / 2;
            dfs(p * 2, l, mid);
            dfs(p * 2 + 1, mid + 1, r);
        }
        dsu.rollback(snap);
    }

    void solve() { if (q) dfs(1, 1, q); }
};

/*
SegDiv seg; seg.init(3, 4);
seg.edge = {{1, 2}, {2, 3}};
seg.add(1, 3, 0); seg.add(2, 4, 1);
for (int t = 1; t <= seg.q; t ++) seg.ask[t] = {1, 3};
seg.solve();
*/
