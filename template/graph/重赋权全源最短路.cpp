/*
Johnson 全源最短路（含负边有向图），遇负环返回 0，不可达记 inf。
时间 O(nm + n(n + m) log(n + m))。
*/

struct Johnson {
    static const ll inf = 1ll << 62;
    int n = 0;
    V < V < pair < int, ll > > > g;

    Johnson(int n_ = 0) { init(n_); }

    void init(int n_) {
        n = n_;
        g.assign(n + 1, {});
    }

    void add_edge(int u, int v, ll w) { g[u].push_back({v, w}); }

    bool solve(V < V < ll > > &ans) {
        using pli = pair < ll, int >;
        V < ll > h(n + 1);
        for (int i = 1; i <= n; i ++) {
            bool upd = 0;
            for (int u = 1; u <= n; u ++)
                for (auto [v, w] : g[u])
                    if (h[v] > h[u] + w) h[v] = h[u] + w, upd = 1;
            if (!upd) break;
            if (i == n) return 0;
        }

        ans.assign(n + 1, V < ll >(n + 1, inf));
        for (int s = 1; s <= n; s ++) {
            V < ll > dis(n + 1, inf);
            priority_queue < pli, V < pli >, greater < pli > > q;
            dis[s] = 0; q.push({0, s});
            while (!q.empty()) {
                auto [d, u] = q.top(); q.pop();
                if (d != dis[u]) continue;
                for (auto [v, w] : g[u]) {
                    ll nd = d + w + h[u] - h[v];
                    if (dis[v] > nd) dis[v] = nd, q.push({nd, v});
                }
            }
            for (int v = 1; v <= n; v ++)
                if (dis[v] != inf) ans[s][v] = dis[v] - h[s] + h[v];
        }
        return 1;
    }
};
const ll Johnson::inf;

/*
Johnson g(n); g.add_edge(u, v, w);
V < V < ll > > dis; bool ok = g.solve(dis);
*/
