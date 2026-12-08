// Kruskal 最小生成树，O(m log m)。ok 表示图连通，sum、ids 为选中边总权和编号，总权须放入 ll。

struct MST {
    struct Edge {
        int u, v;
        ll w;
        int id = 0;
    };
    ll sum = 0;
    V < int > ids;
    bool ok = 0;
};

MST kruskal(int n, V < MST::Edge > edges) {
    sort(edges.begin(), edges.end(), [](const MST::Edge &a, const MST::Edge &b) {
        if (a.w != b.w) return a.w < b.w;
        return a.id < b.id;
    });
    V < int > fa(n + 1), siz(n + 1, 1);
    iota(fa.begin(), fa.end(), 0);
    auto find = [&](auto &&self, int x) -> int {
        return fa[x] == x ? x : fa[x] = self(self, fa[x]);
    };
    MST ans;
    __int128_t total = 0;
    for (auto &e : edges) {
        int a = find(find, e.u), b = find(find, e.v);
        if (a == b) continue;
        if (siz[a] < siz[b]) swap(a, b);
        fa[b] = a; siz[a] += siz[b];
        total += e.w;
        ans.ids.push_back(e.id);
        if (int(ans.ids.size()) == n - 1) break;
    }
    ans.sum = total;
    ans.ok = n <= 1 || int(ans.ids.size()) == n - 1;
    return ans;
}

/*
V < MST::Edge > edges; edges.push_back({u, v, w, id});
auto mst = kruskal(n, edges);
*/
