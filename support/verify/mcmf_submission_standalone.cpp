#include "contest_types.hpp"
#include "../../template/graph/最大流.cpp"
#include "../../template/graph/势能最短路费用流.cpp"
#include "../../template/graph/上下界最小费用流.cpp"

int main() {
    ios::sync_with_stdio(0);
    cin.tie(0);

    int n, m, s, t;
    if (! (cin >> n >> m >> s >> t)) return 0;

    Dinic net(n);
    LRCostFlow mcf(n);
    for (int i = 1; i <= m; ++ i) {
        int u, v;
        ll cap, cost;
        cin >> u >> v >> cap >> cost;
        net.add_edge(u, v, cap);
        mcf.add_edge(u, v, 0, cap, cost);
    }

    ll flow = net.flow(s, t);
    mcf.add_supply(s, flow); mcf.add_supply(t, -flow);
    auto [ok, cost] = mcf.solve();
    assert(ok);
    cout << flow << ' ' << cost << '\n';
    return 0;
}
