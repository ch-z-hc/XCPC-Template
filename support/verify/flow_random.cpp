#include "contest_types.hpp"
#include "../../template/graph/最大流.cpp"
#include "../../template/graph/势能最短路费用流.cpp"

struct TestEdge { int u, v, cap, cost; };

pair < ll, ll > brute_flow(int n, const V < TestEdge > &edges) {
    V < int > bal(n + 1);
    pair < ll, ll > ans{-1, 0};
    auto dfs = [&](auto &&self, int i, ll cost) -> void {
        if (i == int(edges.size())) {
            for (int u = 2; u < n; ++ u) if (bal[u]) return;
            if (bal[1] < 0 || bal[n] != -bal[1]) return;
            if (bal[1] > ans.first || (bal[1] == ans.first && cost < ans.second))
                ans = {bal[1], cost};
            return;
        }
        auto [u, v, cap, w] = edges[i];
        for (int f = 0; f <= cap; ++ f) {
            bal[u] += f; bal[v] -= f;
            self(self, i + 1, cost + f * w);
            bal[u] -= f; bal[v] += f;
        }
    };
    dfs(dfs, 0, 0);
    return ans;
}

int main() {
    mt19937 rng(20261010);
    for (int test = 0; test < 600; ++ test) {
        int n = int(rng() % 4) + 2, m = rng() % 8;
        V < TestEdge > edges;
        Dinic dinic(n);
        MCMF mcf(n);
        // 非负边费图或 DAG 可用常规费用流；任意有向图仍测试最大流与边池结构。
        bool ordinary = test % 3 != 2;
        for (int i = 0; i < m; ++ i) {
            int u = int(rng() % n) + 1, v = int(rng() % n) + 1;
            int cap = rng() % 3, cost = int(rng() % 9) - 4;
            if (test % 3 == 0) cost = abs(cost);
            if (test % 3 == 1) {
                if (u == v) continue;
                if (u > v) swap(u, v);
            }
            edges.push_back({u, v, cap, cost});
            int id = 2 * int(edges.size()) - 2;
            assert(dinic.add_edge(u, v, cap) == id);
            assert(mcf.add_edge(u, v, cap, cost) == id);
        }
        auto ans = brute_flow(n, edges);
        assert(dinic.flow(1, n) == ans.first);
        assert(dinic.flow(1, n) == 0);
        if (ordinary) {
            assert(mcf.flow(1, n) == ans);
            assert(mcf.flow(1, n) == make_pair(0LL, 0LL));
        }
        for (int u = 1; u <= n; ++ u) {
            for (int id : dinic.g[u]) {
                assert(dinic.edges[id ^ 1].to == u);
                assert(dinic.edges[id].cap >= 0);
                assert(dinic.edges[id].cap + dinic.edges[id ^ 1].cap == edges[id / 2].cap);
            }
            for (int id : mcf.g[u]) {
                assert(mcf.edges[id ^ 1].to == u);
                assert(mcf.edges[id].cap >= 0);
                assert(mcf.edges[id].cap + mcf.edges[id ^ 1].cap == edges[id / 2].cap);
                assert(mcf.edges[id].cost == -mcf.edges[id ^ 1].cost);
            }
        }
        dinic.init(2); int de = dinic.add_edge(1, 2, 7);
        assert(dinic.flow(1, 2) == 7 && dinic.edges[de ^ 1].cap == 7);
        mcf.init(2); int me = mcf.add_edge(1, 2, 3, -2);
        assert(mcf.flow(1, 2) == make_pair(3LL, -6LL) && mcf.edges[me ^ 1].cap == 3);
    }
    const ll big_cost = (1LL << 59) - 1;
    MCMF extreme(2);
    extreme.add_edge(1, 2, 1, -1); extreme.add_edge(1, 2, 1, big_cost);
    assert(extreme.flow(1, 2) == make_pair(2LL, big_cost - 1));
    return 0;
}
