/*
带权与异或并查集，点从 1 编号。初始化 O(n)，其余操作近似 O(1)。
WDSU 维护 a[v] - a[u] = w；XDSU 维护 a[u] ^ a[v] = w。
merge 在已有关系矛盾时返回 0；query 在未连通时返回 0。
*/

struct WDSU {
    V < int > fa, siz;
    V < ll > dis;

    WDSU(int n = 0) { init(n); }
    void init(int n) {
        fa.resize(n + 1);
        iota(fa.begin(), fa.end(), 0);
        siz.assign(n + 1, 1);
        dis.assign(n + 1, 0);
    }

    int find(int u) {
        if (fa[u] == u) return u;
        int p = fa[u];
        fa[u] = find(p); dis[u] += dis[p];
        return fa[u];
    }

    bool same(int u, int v) { return find(u) == find(v); }

    bool merge(int u, int v, ll w) {
        int a = find(u), b = find(v);
        if (a == b) return dis[v] - dis[u] == w;
        ll d = dis[u] + w - dis[v];
        if (siz[a] < siz[b]) swap(a, b), d = -d;
        fa[b] = a; dis[b] = d;
        siz[a] += siz[b];
        return 1;
    }

    bool query(int u, int v, ll &ans) {
        if (find(u) != find(v)) return 0;
        ans = dis[v] - dis[u];
        return 1;
    }
};

struct XDSU {
    V < int > fa, siz;
    V < ull > dis;

    XDSU(int n = 0) { init(n); }
    void init(int n) {
        fa.resize(n + 1);
        iota(fa.begin(), fa.end(), 0);
        siz.assign(n + 1, 1);
        dis.assign(n + 1, 0);
    }

    int find(int u) {
        if (fa[u] == u) return u;
        int p = fa[u];
        fa[u] = find(p); dis[u] ^= dis[p];
        return fa[u];
    }

    bool same(int u, int v) { return find(u) == find(v); }

    bool merge(int u, int v, ull w) {
        int a = find(u), b = find(v);
        if (a == b) return (dis[u] ^ dis[v]) == w;
        ull d = dis[u] ^ dis[v] ^ w;
        if (siz[a] < siz[b]) swap(a, b);
        fa[b] = a; dis[b] = d;
        siz[a] += siz[b];
        return 1;
    }

    bool query(int u, int v, ull &ans) {
        if (find(u) != find(v)) return 0;
        ans = dis[u] ^ dis[v];
        return 1;
    }
};

/*
WDSU d(3); bool ok = d.merge(1, 2, 7);
ll w; if (d.query(1, 2, w)) cout << w;
XDSU x(3); x.merge(1, 2, 5);
ull v; if (x.query(1, 2, v)) cout << v;
*/
