#include "../../../../verify/contest_preamble.hpp"
#include "../../../../../template/graph/堆优化最短路.cpp"

int main() {
    ios::sync_with_stdio(0); cin.tie(0);
    int n, m, s; cin >> n >> m >> s; V < V < pair < int, ll > > > g(n + 1);
    while (m --) {
        int u, v; ll w; cin >> u >> v >> w; g[u].push_back({v, w});
    }
    auto dis = dijkstra(g, s);
    for (int i = 1; i <= n; ++ i) cout << (dis[i] == (1ll << 62) ? -1 : dis[i]) << ' ';
    cout << '\n';
}
