/*
无向图边双连通分量、桥与边双缩点树，O(n + m)，允许重边与自环。
边号 0-based（由 add_edge 返回），is_bridge[id] 标记桥。分量与 bcc 均 1-based（1 ~ cnt）。
bridge_tree() 返回边双缩点后的森林（1 ~ cnt），邻接表存 {目标分量, 原桥边号}。
*/

struct EBCC {
    int n = 0, tim = 0, cnt = 0;
    V < V < pii > > g;
    V < pii > edges;
    V < int > dfn, low, bel, stk;
    V < char > is_bridge;
    V < V < int > > bcc;

    EBCC(int n_ = 0) { init(n_); }

    void init(int n_) {
        n = n_; tim = cnt = 0;
        g.assign(n + 1, {}); edges.clear();
        dfn.assign(n + 1, 0); low.assign(n + 1, 0);
        bel.assign(n + 1, 0); stk.clear();
        is_bridge.clear(); bcc.clear();
    }

    int add_edge(int u, int v) {
        int id = int(edges.size());
        edges.push_back({u, v});
        g[u].push_back({v, id}); g[v].push_back({u, id});
        return id;
    }

    void dfs(int u, int pe) {
        dfn[u] = low[u] = ++ tim;
        stk.push_back(u);
        for (auto [v, id] : g[u]) {
            if (id == pe) continue;
            if (!dfn[v]) {
                dfs(v, id);
                low[u] = min(low[u], low[v]);
                if (low[v] > dfn[u]) is_bridge[id] = 1;
            } else {
                low[u] = min(low[u], dfn[v]);
            }
        }
        if (low[u] == dfn[u]) {
            cnt ++;
            bcc.push_back({});
            while (1) {
                int v = stk.back(); stk.pop_back();
                bel[v] = cnt;
                bcc[cnt].push_back(v);
                if (v == u) break;
            }
        }
    }

    void build() {
        tim = cnt = 0;
        fill(dfn.begin(), dfn.end(), 0);
        fill(low.begin(), low.end(), 0);
        fill(bel.begin(), bel.end(), 0);
        is_bridge.assign(edges.size(), 0);
        stk.clear();
        bcc.assign(1, {});
        for (int u = 1; u <= n; u ++)
            if (!dfn[u]) dfs(u, -1);
    }

    V < V < pii > > bridge_tree() {
        V < V < pii > > tree(cnt + 1);
        for (int id = 0; id < int(edges.size()); id ++) {
            int a = bel[edges[id].fi], b = bel[edges[id].se];
            if (a != b) {
                tree[a].push_back({b, id});
                tree[b].push_back({a, id});
            }
        }
        return tree;
    }
};

/*
EBCC ebcc(n); int e = ebcc.add_edge(u, v);
ebcc.build();
bool bridge = ebcc.is_bridge[e]; int id = ebcc.bel[u];
auto tree = ebcc.bridge_tree();
*/
