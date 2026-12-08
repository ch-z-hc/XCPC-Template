/*
有根无序树哈希，点从 1 编号，O(n)。返回 h[1 ~ n]，h[u] 为 u 子树哈希值。
求无根树所有根哈希时，二次 DFS 换根：g[v] = h[v] + shift(g[u] - shift(h[v]))。
*/

ull tree_shift(ull x) {
    x ^= x << 13;
    x ^= x >> 7;
    x ^= x << 17;
    return x;
}

V < ull > tree_hash(const V < V < int > > &g, int root = 1) {
    int n = int(g.size()) - 1;
    V < ull > h(n + 1);
    auto dfs = [&](auto &&self, int u, int fa) -> void {
        h[u] = 1;
        for (int v : g[u]) {
            if (v == fa) continue;
            self(self, v, u);
            h[u] += tree_shift(h[v]);
        }
    };
    if (n) dfs(dfs, root, 0);
    return h;
}

/*
auto h = tree_hash(g, 1);
ull root_hash = h[1];
*/
