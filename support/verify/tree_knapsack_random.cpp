#include "contest_types.hpp"
#include "../../template/graph/树上背包子树合并.cpp"
#include "../../template/graph/树上背包先序遍历.cpp"

void check(const V < int > &fa, const V < int > &w, const V < ll > &val,
           int k, int m, mt19937 &rng) {
    int n = int(fa.size()) - 1, root = 0;
    V < V < int > > g(n + 1);
    for (int u = 1; u <= n; u ++) {
        if (!fa[u]) { root = u; continue; }
        g[u].push_back(fa[u]);
        g[fa[u]].push_back(u);
    }
    for (auto &adj : g) shuffle(adj.begin(), adj.end(), rng);
    auto dp = tree_knapsack(g, val, k, root);
    V < V < ll > > best(n + 1, V < ll >(k + 1, LLONG_MIN));
    for (int u = 1; u <= n; u ++) best[u][0] = 0;
    ll ans = 0;
    for (int mask = 1; mask < (1 << n); mask ++) {
        ll sum = 0;
        int top = 0, roots = 0, cost = 0, cnt = 0;
        for (int u = 1; u <= n; u ++) if (mask >> (u - 1) & 1) {
            if (!fa[u] || !(mask >> (fa[u] - 1) & 1)) { roots ++; top = u; }
            cnt ++; cost += w[u]; sum += val[u];
        }
        if (roots != 1) continue;
        if (cnt <= k) best[top][cnt] = max(best[top][cnt], sum);
        if (top == root && cost <= m) ans = max(ans, sum);
    }
    for (int u = 1; u <= n; u ++) assert(dp[u] == best[u]);
    assert(dependency_knapsack(g, w, val, m, root) == ans);
}

int main() {
    mt19937 rng(20261209);
    check({0, 0, 1, 1, 2}, {0, 0, 0, 0, 0}, {0, -4, -3, 1, 15}, 4, 0, rng);
    check({0, 0, 1, 1}, {0, 6, 1, 1}, {0, -9, 30, 40}, 0, 5, rng);
    for (int t = 0; t < 1000; t ++) {
        int n = 1 + rng() % 11;
        V < int > id(n), fa(n + 1), w(n + 1);
        V < ll > val(n + 1);
        iota(id.begin(), id.end(), 1);
        shuffle(id.begin(), id.end(), rng);
        for (int i = 0; i < n; i ++) {
            int u = id[i];
            if (i) fa[u] = id[t % 3 == 0 ? 0 : t % 3 == 1 ? i - 1 : rng() % i];
            w[u] = rng() % 7;
            val[u] = int(rng() % 41) - 20;
        }
        check(fa, w, val, rng() % (n + 3), rng() % 20, rng);
    }
    cout << "PASS: tree knapsack vs subset enumeration\n";
}
