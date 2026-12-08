/*
势能最短路费用流（Primal-Dual），容量非负，可有负费用边但残量网络须无负环。
最短距离及增广时的折算距离须小于 2^60，所有中间量须放入 ll。
初始 SPFA 最坏 O(nm)，A 次 Dijkstra 增广 O(A m log n)。add_edge 返回正向边编号 id。
*/

struct MCMF {
    struct Edge {
        int to;
        ll cap, cost;
    };
    int n = 0;
    V < Edge > edges;
    V < V < int > > g;

    MCMF(int n_ = 0) { init(n_); }
    void init(int n_) {
        n = n_;
        edges.clear();
        g.assign(n + 1, {});
    }

    int add_edge(int u, int v, ll cap, ll cost) {
        int id = int(edges.size());
        edges.push_back({v, cap, cost});
        edges.push_back({u, 0, -cost});
        g[u].push_back(id); g[v].push_back(id ^ 1);
        return id;
    }

    pair < ll, ll > flow(int s, int t) {
        if (s == t) return {0, 0};
        using pli = pair < ll, int >;
        const ll inf = 1ll << 60;
        V < ll > h(n + 1, inf), dis(n + 1);
        V < int > pre(n + 1), pe(n + 1);
        V < char > vis(n + 1);
        queue < int > q;
        h[s] = 0; q.push(s); vis[s] = 1;
        while (!q.empty()) {
            int u = q.front(); q.pop();
            vis[u] = 0;
            for (int id : g[u]) {
                auto [v, cap, cost] = edges[id];
                if (cap && h[u] + cost < h[v]) {
                    h[v] = h[u] + cost;
                    if (!vis[v]) vis[v] = 1, q.push(v);
                }
            }
        }
        ll ans_flow = 0, ans_cost = 0;
        while (1) {
            dis.assign(n + 1, inf);
            priority_queue < pli, V < pli >, greater < pli > > pq;
            dis[s] = 0; pq.push({0, s});
            while (!pq.empty()) {
                auto [du, u] = pq.top(); pq.pop();
                if (du != dis[u]) continue;
                for (int id : g[u]) {
                    auto [v, cap, cost] = edges[id];
                    if (!cap) continue;
                    ll w = cost + h[u] - h[v];
                    if (du + w < dis[v]) {
                        dis[v] = du + w;
                        pre[v] = u; pe[v] = id;
                        pq.push({dis[v], v});
                    }
                }
            }
            if (dis[t] == inf) break;
            for (int v = 1; v <= n; v ++)
                if (dis[v] < inf) h[v] += dis[v];
            ll f = LLONG_MAX;
            for (int v = t; v != s; v = pre[v]) f = min(f, edges[pe[v]].cap);
            for (int v = t; v != s; v = pre[v]) {
                edges[pe[v]].cap -= f;
                edges[pe[v] ^ 1].cap += f;
            }
            ans_flow += f;
            ans_cost += f * h[t];
        }
        return {ans_flow, ans_cost};
    }
};

/*
MCMF mcf(n);
int e = mcf.add_edge(u, v, cap, cost);
auto [flow, total_cost] = mcf.flow(s, t);
*/
