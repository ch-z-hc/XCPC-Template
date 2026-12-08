#include "contest_types.hpp"

#include "../../template/ds/李超线段树.cpp"

struct BruteSeg {
    ll l, r, k, b;
};

ll brute_query(const V < BruteSeg > &segs, ll x, ll neg_inf) {
    ll best = neg_inf;
    for (const auto &s : segs)
        if (s.l <= x && x <= s.r) best = max(best, s.k * x + s.b);
    return best;
}

void check_all(LiChao &tree, const V < BruteSeg > &segs, ll L, ll R) {
    for (ll x = L; x <= R; ++ x)
        assert(tree.query(x) == brute_query(segs, x, LLONG_MIN));
}

int main() {
    mt19937_64 rng(821731);
    auto rnd = [&](ll l, ll r) -> ll {
        return l + ll(rng() % ull(r - l + 1));
    };

    {
        LiChao empty(5, 3);
        empty.add_line(2, 3);
        empty.add_seg(1, 10, -1, 5);
        assert(empty.query(4) == LLONG_MIN);

        LiChao single(-1000000000, -1000000000);
        assert(single.query(-1000000000) == LLONG_MIN);
        single.add_line(1000000000ll, 5);
        assert(single.query(-1000000000) == -1000000000000000000ll + 5);
        single.add_seg(-1000000000, -1000000000, -1000000000ll, 7);
        assert(single.query(-1000000000) == 1000000000000000000ll + 7);

        LiChao pos(1000000000);
        assert(pos.query(1) == LLONG_MIN && pos.query(1000000000) == LLONG_MIN);
        pos.add_seg(-50, 10, 3, -4);
        pos.add_seg(1000000000, 1000000050, -2, 3000000000ll);
        assert(pos.query(1) == -1 && pos.query(10) == 26);
        assert(pos.query(11) == LLONG_MIN);
        assert(pos.query(1000000000) == 1000000000ll);
    }

    // 小值域全点验证：直线、线段、越界、空段、重置
    for (int tc = 0; tc < 300; ++ tc) {
        const ll L = -20, R = 20;
        LiChao tree(L, R);
        V < BruteSeg > segs;
        check_all(tree, segs, L, R);

        for (int op = 0; op < 100; ++ op) {
            ll k = rnd(-25, 25), b = rnd(-60, 60);
            if (rng() % 2 == 0) {
                tree.add_line(k, b);
                segs.push_back({L, R, k, b});
            } else {
                ll l = rnd(-30, 30), r = rnd(-30, 30);
                if (op % 7 != 0 && l > r) swap(l, r);
                if (op % 11 == 0) r = l;
                tree.add_seg(l, r, k, b);
                ll cl = max(l, L), cr = min(r, R);
                if (cl <= cr) segs.push_back({cl, cr, k, b});
            }
            check_all(tree, segs, L, R);
        }

        tree.init(L, R);
        segs.clear();
        check_all(tree, segs, L, R);
    }

    // 大值域 [-10^9, 10^9] 动态开点，直线与线段混合对拍
    for (int tc = 0; tc < 200; ++ tc) {
        const ll L = -1000000000ll, R = 1000000000ll;
        LiChao tree(L, R);
        V < BruteSeg > segs;
        V < ll > hot{L, L + 1, -1, 0, 1, R - 1, R};

        for (int op = 0; op < 150; ++ op) {
            int type = int(rng() % 5);
            if (type == 0) {
                ll k = rnd(-1000000000ll, 1000000000ll);
                ll b = rnd(-1000000000000000000ll, 1000000000000000000ll);
                tree.add_line(k, b);
                segs.push_back({L, R, k, b});
            } else if (type <= 2) {
                ll l = rnd(L - 100, R + 100), r = rnd(L - 100, R + 100);
                if (op % 9 != 0 && l > r) swap(l, r);
                if (op % 13 == 0) r = l;
                ll k = rnd(-1000000000ll, 1000000000ll);
                ll b = rnd(-1000000000000000000ll, 1000000000000000000ll);
                tree.add_seg(l, r, k, b);
                ll cl = max(l, L), cr = min(r, R);
                if (cl <= cr) {
                    segs.push_back({cl, cr, k, b});
                    hot.push_back(cl);
                    hot.push_back(cr);
                    if (cl > L) hot.push_back(cl - 1);
                    if (cr < R) hot.push_back(cr + 1);
                }
            } else {
                ll x = (rng() % 2 == 0) ? hot[rng() % hot.size()] : rnd(L, R);
                assert(tree.query(x) == brute_query(segs, x, LLONG_MIN));
            }
        }
        for (ll x : hot)
            assert(tree.query(x) == brute_query(segs, x, LLONG_MIN));
    }

    cout << "li_chao_random OK: 300 small + 200 wide [-1e9, 1e9] cases\n";
    return 0;
}
