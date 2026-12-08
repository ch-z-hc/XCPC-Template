/*
按快照撤销合并的并查集，cnt 维护当前连通块数。
初始化 O(n)，查找与合并 O(log n)，每次撤销 O(1)。
*/

struct RollbackDSU {
    int cnt = 0;
    V < int > fa, siz, stk;

    RollbackDSU(int n = 0) { init(n); }

    void init(int n) {
        cnt = n;
        fa.resize(n + 1);
        siz.assign(n + 1, 1);
        iota(fa.begin(), fa.end(), 0);
        stk.clear();
    }

    int find(int u) {
        while (fa[u] != u) u = fa[u];
        return u;
    }

    bool same(int u, int v) { return find(u) == find(v); }
    int size(int u) { return siz[find(u)]; }
    int snapshot() { return int(stk.size()); }

    bool merge(int u, int v) {
        u = find(u); v = find(v);
        if (u == v) return 0;
        if (siz[u] < siz[v]) swap(u, v);
        stk.push_back(v);
        fa[v] = u; siz[u] += siz[v];
        cnt --;
        return 1;
    }

    void rollback(int snap) {
        while (int(stk.size()) > snap) {
            int v = stk.back(); stk.pop_back();
            int u = fa[v];
            fa[v] = v; siz[u] -= siz[v];
            cnt ++;
        }
    }
};

/*
RollbackDSU dsu(3); int snap = dsu.snapshot();
bool merged = dsu.merge(1, 2); int blocks = dsu.cnt;
dsu.rollback(snap);
*/
