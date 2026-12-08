/*
依赖「势能最短路费用流」。求满足边上下界和顶点净供给的最小费用流，支持有界负环。
0 <= lo <= hi，增广 A 次耗时 O(nm + A m log n)。solve 成功后 f[id] 为第 id 条边流量。
*/

struct LRCostFlow {
    struct Edge {
        int u, v;
        ll lo, hi, cost;
    };
    int n = 0;
    V < Edge > edges;
    V < ll > supply, f;

    LRCostFlow(int n_ = 0) { init(n_); }

    void init(int n_) {
        n = n_;
        edges.clear(); f.clear();
        supply.assign(n + 1, 0);
    }

    int add_edge(int u, int v, ll lo, ll hi, ll cost) {
        edges.push_back({u, v, lo, hi, cost});
        return int(edges.size()) - 1;
    }

    void add_supply(int u, ll b) { supply[u] += b; }

    pair < bool, ll > solve() {
        f.clear();
        ll sum = 0;
        for (int u = 1; u <= n; u ++) sum += supply[u];
        if (sum) return {0, 0};

        int ss = n + 1, tt = n + 2;
        MCMF net(n + 2);
        V < ll > bal = supply;
        V < int > eid;
        for (auto &e : edges) {
            bool neg = e.cost < 0;
            ll x = neg ? e.hi : e.lo;
            bal[e.u] -= x; bal[e.v] += x;
            int u = neg ? e.v : e.u, v = neg ? e.u : e.v;
            eid.push_back(net.add_edge(u, v, e.hi - e.lo, neg ? -e.cost : e.cost));
        }
        ll need = 0;
        for (int u = 1; u <= n; u ++) {
            if (bal[u] > 0) net.add_edge(ss, u, bal[u], 0), need += bal[u];
            else if (bal[u] < 0) net.add_edge(u, tt, -bal[u], 0);
        }
        if (net.flow(ss, tt).fi != need) return {0, 0};
        ll ans = 0;
        for (int i = 0; i < int(edges.size()); i ++) {
            auto &e = edges[i];
            ll rest = net.edges[eid[i]].cap;
            ll x = e.cost < 0 ? e.lo + rest : e.hi - rest;
            f.push_back(x);
            ans += x * e.cost;
        }
        return {1, ans};
    }
};

/*
LRCostFlow g(n); int id = g.add_edge(u, v, lo, hi, w);
g.add_supply(s, k); g.add_supply(t, -k);
auto [ok, cost] = g.solve();
*/
