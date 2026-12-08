/*
依赖「最大流」。求可行循环流或有源汇可行流、最大流、最小流，O(n²m)。0 <= lo <= hi。
solve() 求可行循环流；指定 s != t 时 mode = 0 / 1 / -1 分别求可行流、最大流、最小流。
返回 {是否可行, 源点净流出量}，成功后 f[id] 为第 id 条边的流量。
*/

struct LRFlow {
    struct Edge {
        int u, v;
        ll lo, hi;
    };
    int n = 0;
    V < Edge > edges;
    V < ll > f;

    LRFlow(int n_ = 0) { init(n_); }

    void init(int n_) {
        n = n_;
        edges.clear(); f.clear();
    }

    int add_edge(int u, int v, ll lo, ll hi) {
        edges.push_back({u, v, lo, hi});
        return int(edges.size()) - 1;
    }

    pair < bool, ll > solve(int s = 0, int t = 0, int mode = 0) {
        int ss = n + 1, tt = n + 2;
        Dinic net(n + 2);
        V < ll > bal(n + 1);
        V < int > id, extra;
        ll sum = 0, need = 0;
        f.clear();
        for (auto &e : edges) {
            id.push_back(net.add_edge(e.u, e.v, e.hi - e.lo));
            bal[e.u] -= e.lo; bal[e.v] += e.lo;
            sum += e.hi;
        }
        int a = -1, b = -1;
        if (s) a = net.add_edge(t, s, sum), b = net.add_edge(s, t, sum);
        for (int u = 1; u <= n; u ++) {
            if (bal[u] > 0) extra.push_back(net.add_edge(ss, u, bal[u])), need += bal[u];
            else if (bal[u] < 0) extra.push_back(net.add_edge(u, tt, -bal[u]));
        }
        if (net.flow(ss, tt) != need) return {0, 0};
        auto kill = [&](int e) { net.edges[e].cap = net.edges[e ^ 1].cap = 0; };
        ll ans = 0;
        if (s) {
            ans = net.edges[b].cap - net.edges[a].cap;
            kill(a); kill(b);
        }
        for (int e : extra) kill(e);
        if (s && mode == 1) ans += net.flow(s, t);
        if (s && mode == -1) ans -= net.flow(t, s);
        for (int i = 0; i < int(edges.size()); i ++)
            f.push_back(edges[i].hi - net.edges[id[i]].cap);
        return {1, ans};
    }
};

/*
LRFlow g(2); int id = g.add_edge(1, 2, 1, 3);
auto [ok, val] = g.solve(1, 2, 1);
if (ok) cout << g.f[id];
*/
