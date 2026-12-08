/*
无向图点双连通分量与圆方树，O(n + m)。允许重边，忽略自环，孤立点自成一块。
bcc[i] 存第 i 个点双的顶点列表（0-based）。
block_cut_tree() 返回圆方树：1 ~ n 为圆点，n + 1 ~ n + bcc.size() 为方点。
*/

struct VBCC {
    int n = 0, tim = 0;
    V < V < int > > g, bcc;
    V < int > dfn, low, stk;

    VBCC(int n_ = 0) { init(n_); }

    void init(int n_) {
        n = n_; tim = 0;
        g.assign(n + 1, {}); bcc.clear();
        dfn.assign(n + 1, 0); low.assign(n + 1, 0);
        stk.clear();
    }

    void add_edge(int u, int v) {
        if (u == v) return;
        g[u].push_back(v); g[v].push_back(u);
    }

    void dfs(int u, int root) {
        dfn[u] = low[u] = ++ tim;
        stk.push_back(u);
        if (u == root && g[u].empty()) {
            bcc.push_back({u});
            return;
        }
        for (int v : g[u]) {
            if (!dfn[v]) {
                dfs(v, root);
                low[u] = min(low[u], low[v]);
                if (low[v] >= dfn[u]) {
                    bcc.push_back({u});
                    while (1) {
                        int x = stk.back(); stk.pop_back();
                        bcc.back().push_back(x);
                        if (x == v) break;
                    }
                }
            } else {
                low[u] = min(low[u], dfn[v]);
            }
        }
    }

    void build() {
        tim = 0;
        fill(dfn.begin(), dfn.end(), 0);
        fill(low.begin(), low.end(), 0);
        stk.clear(); bcc.clear();
        for (int u = 1; u <= n; u ++)
            if (!dfn[u]) dfs(u, u);
    }

    V < V < int > > block_cut_tree() {
        int m = int(bcc.size());
        V < V < int > > tree(n + m + 1);
        for (int i = 0; i < m; i ++) {
            int s = n + i + 1;
            for (int u : bcc[i]) {
                tree[s].push_back(u);
                tree[u].push_back(s);
            }
        }
        return tree;
    }
};

/*
VBCC vbcc(n); vbcc.add_edge(u, v);
vbcc.build();
auto tree = vbcc.block_cut_tree();
*/
