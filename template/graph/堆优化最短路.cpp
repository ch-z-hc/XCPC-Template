// 非负边权单源最短路，O((n + m) log(n + m))。g[u] 存 {v, w}，不可达记 inf。

V < ll > dijkstra(const V < V < pair < int, ll > > > &g, int s, ll inf = (1ll << 62)) {
    using pli = pair < ll, int >;
    int n = int(g.size()) - 1;
    V < ll > dis(n + 1, inf);
    priority_queue < pli, V < pli >, greater < pli > > q;
    dis[s] = 0; q.push({0, s});
    while (!q.empty()) {
        auto [d, u] = q.top(); q.pop();
        if (d != dis[u]) continue;
        for (auto [v, w] : g[u])
            if (dis[v] > d + w) {
                dis[v] = d + w;
                q.push({dis[v], v});
            }
    }
    return dis;
}

/*
V < V < pair < int, ll > > > g(n + 1);
g[u].push_back({v, w});
V < ll > dis = dijkstra(g, s);
*/
