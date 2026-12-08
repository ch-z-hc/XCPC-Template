#include "contest_types.hpp"

#include "../../template/graph/树上启发式合并.cpp"

int main() {
    std::mt19937 rng(712367);
    for (int test = 0; test < 500; ++test) {
        int n = int(rng() % 50) + 1;
        DSUOnTree dsu(n);
        for (int u = 2; u <= n; ++u) {
            int parent = int(rng() % (u - 1)) + 1;
            dsu.add_edge(parent, u);
        }

        int root = int(rng() % n) + 1;
        std::vector<int> color(n + 1, 0);
        for (int u = 1; u <= n; ++u) color[u] = int(rng() % 10);

        std::vector<int> parent(n + 1), order{root};
        for (int i = 0; i < int(order.size()); ++i) {
            int u = order[i];
            for (int v : dsu.g[u]) if (v != parent[u]) {
                parent[v] = u;
                order.push_back(v);
            }
        }

        std::vector<int> expected(n + 1);
        for (int u = 1; u <= n; ++u) {
            std::set<int> colors;
            for (int x = 1; x <= n; ++x) {
                int y = x;
                while (y && y != u) y = parent[y];
                if (y == u) colors.insert(color[x]);
            }
            expected[u] = int(colors.size());
        }

        std::vector<int> frequency(10, 0), answer(n + 1, 0);
        int distinct = 0;
        auto run = [&]() {
            dsu.solve(root,
                [&](int u) { if (frequency[color[u]]++ == 0) ++distinct; },
                [&](int u) {
                    assert(frequency[color[u]] > 0);
                    if (--frequency[color[u]] == 0) --distinct;
                },
                [&](int u) { answer[u] = distinct; });
        };

        run();
        assert(answer == expected);
        assert(distinct == 0);
        for (int count : frequency) assert(count == 0);
        assert(dsu.in[root] == 1 && dsu.out[root] == n);
        for (int u = 1; u <= n; ++u) {
            assert(1 <= dsu.in[u] && dsu.in[u] <= dsu.out[u] && dsu.out[u] <= n);
            assert(dsu.out[u] - dsu.in[u] + 1 == dsu.siz[u]);
            assert(dsu.ord[dsu.in[u]] == u);
        }

        std::fill(answer.begin(), answer.end(), 0);
        run();
        assert(answer == expected);
        assert(distinct == 0);
    }
    return 0;
}
