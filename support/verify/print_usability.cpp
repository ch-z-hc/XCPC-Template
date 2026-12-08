#include "contest_types.hpp"

#define main contest_entry_main
#include "../tools/contest_main.cpp"
#undef main

#include "../../template/ds/李超线段树.cpp"
#include "../../template/ds/线段树与树上二分.cpp"
#include "../../template/graph/树链剖分.cpp"
#include "../../template/graph/势能最短路费用流.cpp"
#include "../../template/graph/上下界最小费用流.cpp"
#include "../../template/math/高斯消元.cpp"
#include "../../template/math/积性函数求和.cpp"

int main() {
    {
        HLD hld(3);
        hld.add_edge(1, 3); hld.add_edge(1, 2); hld.build();
        V < ll > a{0, 10, 20, 30}, b(4);
        for (int u = 1; u <= 3; ++ u) b[hld.in[u]] = a[u];
        SegTree seg; seg.init(b); ll ans = 0;
        hld.path(1, 3, [&](int l, int r) { ans += seg.query(l, r); });
        assert(ans == 40);
    }
    {
        LiChao tree(1001, 1001);
        assert(tree.query(1001) == LLONG_MIN);
        tree.add_line(1000000000000000ll, 1);
        assert(tree.query(1001) == 1000000000000000ll * 1001 + 1);
        tree.add_line(1000000000000000ll, 2);
        assert(tree.query(1001) == 1000000000000000ll * 1001 + 2);
        tree.init(1001, 1001);
        assert(tree.query(1001) == LLONG_MIN);
        tree.add_line(-1000000000000000ll, -1);
        assert(tree.query(1001) == -1000000000000000ll * 1001 - 1);

        LiChao wide(-1000000000, 1000000000);
        assert(wide.query(0) == LLONG_MIN);
        wide.add_line(3, -2);
        wide.add_seg(1, 5, -1, 10);
        assert(wide.query(-1000000000) == -3000000002ll);
        assert(wide.query(2) == 8);
        assert(wide.query(4) == 10);
        assert(wide.query(6) == 16);
    }
    {
        LRCostFlow flow(2);
        int id = flow.add_edge(1, 2, 1, 3, 5);
        flow.add_supply(1, 2); flow.add_supply(2, -2);
        auto [ok, cost] = flow.solve();
        assert(ok && cost == 10 && flow.f[id] == 2);
    }
    {
        const int N = 1005; int n = 2, m = 2;
        V < bitset < N > > c(n);
        c[0][0] = c[0][1] = 1; c[0][m] = 1;
        c[1][1] = 1; c[1][m] = 0;
        V < int > z; int op = gauss_xor(c, m, z);
        assert(op == 1 && z == V < int > ({1, 0}));
    }
    {
        Min25 sieve;
        for (ll modulus : {2, 6, 1000000007}) {
            for (int n = 0; n <= 100; ++ n) {
                sieve.init(n, modulus);
                ll ans = sieve.sum({2, 0, 0}, [](ll, int e) -> ll { return e + 1; });
                ll expected = 0;
                for (int i = 1; i <= n; ++ i)
                    for (int d = 1; d <= i; ++ d) expected += i % d == 0;
                assert(ans == expected % modulus);
            }
        }
    }
    cout << "PASS: print usage, HLD order, dynamic integer Li Chao, LRCostFlow, Gauss, Min25\n";
}
