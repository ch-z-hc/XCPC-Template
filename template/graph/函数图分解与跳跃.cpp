/*
函数图（每个点恰有一条出边）分解环与入环树，1-based。
预处理 O(n log n)，跳任意 ull 步 O(log n)，有向距离 O(log n)（不可达返回 -1）。
entry 为入环点，dep 为到环步数，cycles[bel[u]] 为所在环（pos 为环内 0-based 位置）。
*/

struct FuncGraph {
    int n = 0, lg = 1;
    V < V < int > > g, cycles, up;
    V < int > bel, pos, entry, dep;

    void dfs(int u) {
        for (int v : g[u])
            if (pos[v] == -1) {
                bel[v] = bel[u]; entry[v] = entry[u];
                dep[v] = dep[u] + 1;
                dfs(v);
            }
    }

    void build(const V < int > &to) {
        n = max(0, int(to.size()) - 1);
        lg = n > 0 ? __lg(n) + 1 : 1;
        g.assign(n + 1, {}); cycles.clear();
        bel.assign(n + 1, -1); pos.assign(n + 1, -1);
        entry.assign(n + 1, 0); dep.assign(n + 1, 0);
        V < int > deg(n + 1, 0);
        up.assign(lg, V < int >(n + 1));
        up[0] = to;
        for (int u = 1; u <= n; u ++) g[to[u]].push_back(u), deg[to[u]] ++;
        queue < int > q;
        for (int u = 1; u <= n; u ++) if (!deg[u]) q.push(u);
        while (!q.empty()) {
            int u = q.front(); q.pop();
            if (!-- deg[to[u]]) q.push(to[u]);
        }
        for (int u = 1; u <= n; u ++)
            if (deg[u] && bel[u] == -1) {
                int id = int(cycles.size()), v = u;
                V < int > ring;
                do {
                    bel[v] = id; pos[v] = int(ring.size()); entry[v] = v;
                    ring.push_back(v);
                    v = to[v];
                } while (v != u);
                cycles.push_back(ring);
            }
        for (auto &ring : cycles)
            for (int u : ring) dfs(u);
        for (int k = 1; k < lg; k ++)
            for (int u = 1; u <= n; u ++) up[k][u] = up[k - 1][up[k - 1][u]];
    }

    int jump(int u, ull k) {
        if (k >= ull(dep[u])) {
            k -= dep[u];
            u = entry[u];
            auto &ring = cycles[bel[u]];
            return ring[(pos[u] + k % ring.size()) % ring.size()];
        }
        for (int i = 0; i < lg; i ++)
            if (k >> i & 1) u = up[i][u];
        return u;
    }

    ll dis(int u, int v) {
        if (bel[u] != bel[v]) return -1;
        if (dep[v]) {
            if (dep[u] < dep[v]) return -1;
            int d = dep[u] - dep[v];
            return jump(u, d) == v ? d : -1;
        }
        int len = int(cycles[bel[u]].size());
        return ll(dep[u]) + (pos[v] - pos[entry[u]] + len) % len;
    }
};

/*
FuncGraph g; g.build({0, 2, 3, 2});
int v = g.jump(1, 100); ll d = g.dis(1, 3);
*/
