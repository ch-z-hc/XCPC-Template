#include "contest_types.hpp"
#include "../../template/ds/吉司机线段树.cpp"
#include "../../template/ds/可持久化数组.cpp"

void check_beats(Beats &tr, const V < ll > &a, int l, int r) {
    __int128_t sum = 0;
    ll mn = a[l], mx = a[l];
    for (int i = l; i <= r; ++ i) {
        sum += a[i]; mn = min(mn, a[i]); mx = max(mx, a[i]);
    }
    assert(LLONG_MIN <= sum && sum <= LLONG_MAX);
    assert(tr.query(l, r) == sum);
    assert(tr.query_min(l, r) == mn && tr.query_max(l, r) == mx);
}

void check_ranges(Beats &tr, const V < ll > &a) {
    for (int l = 1; l < int(a.size()); ++ l)
        for (int r = l; r < int(a.size()); ++ r) check_beats(tr, a, l, r);
}

void apply_beats(Beats &tr, V < ll > &a, int op, int l, int r, ll val) {
    if (op == 0) tr.add(l, r, val);
    if (op == 1) tr.chmin(l, r, val);
    if (op == 2) tr.chmax(l, r, val);
    for (int i = l; i <= r; ++ i) {
        if (op == 0) a[i] += val;
        if (op == 1) a[i] = min(a[i], val);
        if (op == 2) a[i] = max(a[i], val);
    }
}

void test_beats(mt19937 &rng) {
    Beats tr;
    for (int test = 0; test < 2000; ++ test) {
        int n = int(rng() % 30) + 1;
        V < ll > a(n + 1);
        for (int i = 1; i <= n; ++ i) {
            if (test % 4 == 0) a[i] = -7;
            else if (test % 4 == 1) a[i] = i % 2 ? -9 : 11;
            else a[i] = int(rng() % 201) - 100;
        }
        tr.init(a); check_ranges(tr, a);
        for (int step = 0; step < 100; ++ step) {
            int l = int(rng() % n) + 1, r = int(rng() % n) + 1;
            if (l > r) swap(l, r);
            if (step % 7 == 0) l = 1, r = n;
            if (step % 7 == 1) r = l;
            ll val = int(rng() % 201) - 100;
            apply_beats(tr, a, step % 3, l, r, val);
            check_beats(tr, a, l, r); check_beats(tr, a, 1, n);
            l = int(rng() % n) + 1; r = int(rng() % n) + 1;
            if (l > r) swap(l, r);
            check_beats(tr, a, l, r);
        }
        check_ranges(tr, a);
        tr.init(V < ll > {0});
        tr.init(V < ll > {0, -123});
        assert(tr.query(1, 1) == -123);
    }
    const ll big = 1ll << 59;
    V < ll > a{0, -big, big, big - 1, -big + 1, 0};
    tr.init(a); check_ranges(tr, a);
    for (int step = 0; step < 50; ++ step) {
        apply_beats(tr, a, 1, 1, 5, big - 100 - step);
        check_beats(tr, a, 1, 5);
        apply_beats(tr, a, 0, 1, 5, -37);
        check_beats(tr, a, 1, 5);
        apply_beats(tr, a, 2, 2, 4, -big + 100 + step);
        check_beats(tr, a, 2, 4); check_beats(tr, a, 1, 5);
        apply_beats(tr, a, 0, 2, 4, 19);
        check_beats(tr, a, 2, 4); check_beats(tr, a, 1, 5);
        check_ranges(tr, a);
    }
}

void test_beats_overflow() {
    const ll b = (1ll << 60) - 1;
    for (int sign : {-1, 1}) {
        ll v = sign * b, half = sign * (1ll << 59);
        auto cap = [&](Beats &tr, int r, ll x) {
            if (sign > 0) tr.chmin(1, r, x);
            else tr.chmax(1, r, x);
        };

        Beats tr(V < ll > (10, -half));
        tr.add(1, 9, 2 * half);
        check_beats(tr, V < ll > (10, half), 1, 9);
        tr.init(V < ll > (10, half));
        cap(tr, 9, -half);
        check_beats(tr, V < ll > (10, -half), 1, 9);

        auto repeat = [&](int r, int count, ll delta, ll limit) {
            for (int i = 0; i < count; ++ i) {
                tr.add(1, r, delta); cap(tr, r, limit);
            }
        };
        for (int n : {1, 2}) {
            tr.init(n); repeat(n, 9, v, 0);
            check_ranges(tr, V < ll > (n + 1));
        }
        // 下传到长度为 2 的儿子时，临时和为 10v。
        tr.init(V < ll > (5, v)); cap(tr, 4, 0);
        repeat(4, 4, v, 0);
        check_ranges(tr, V < ll > (5));

        // 下传到叶子时，先得到 8v，再截断到 -v。
        tr.init(2); cap(tr, 2, -v);
        repeat(2, 4, 2 * v, -v);
        check_ranges(tr, V < ll > (3, -v));

        tr.init(2); repeat(1, 5, v, 0); repeat(2, 4, v, 0);
        check_ranges(tr, V < ll > (3));

        V < ll > a(21, v);
        fill(a.begin() + 11, a.end(), -v);
        tr.init(a); check_beats(tr, a, 1, 20);

        tr.init(V < ll > (3, v)); cap(tr, 2, 0);
        repeat(2, 8, v, 0);
        check_ranges(tr, V < ll > (3));

        a.assign(10, v); a[9] = sign > 0 ? 7 : -8;
        tr.init(a); check_beats(tr, a, 1, 9);

        // 树上各节点的和都能用 ll 表示，查询左半边的贡献为 12v。
        a.assign(33, 0);
        fill(a.begin() + 1, a.begin() + 5, -v);
        fill(a.begin() + 5, a.begin() + 17, v);
        fill(a.begin() + 17, a.begin() + 25, -v);
        tr.init(a); check_beats(tr, a, 5, 24);
    }
}

void test_beats_large_random(mt19937 &rng) {
    const ll b = (1ll << 60) - 1;
    uniform_int_distribution < ll > value(-b, b);
    for (int test = 0; test < 500; ++ test) {
        int n = 1 + rng() % 30;
        V < ll > a(n + 1);
        for (int i = 1; i <= n; ++ i) a[i] = value(rng);
        Beats tr(a);
        for (int step = 0; step < 200; ++ step) {
            int l = 1, r = n;
            if (step % 10 >= 7) {
                l = 1 + rng() % n; r = 1 + rng() % n;
                if (l > r) swap(l, r);
            }
            int op = rng() % 3;
            ll v = value(rng);
            if (op == 0) {
                auto [mn, mx] = minmax_element(a.begin() + l, a.begin() + r + 1);
                v = uniform_int_distribution < ll > (-b - *mn, b - *mx)(rng);
            }
            apply_beats(tr, a, op, l, r, v);
            if (step % 10 >= 7) {
                l = 1 + rng() % n;
                r = l + rng() % min(8, n - l + 1);
                check_beats(tr, a, l, r);
            }
        }
        for (int i = 1; i <= n; ++ i) check_beats(tr, a, i, i);
    }
}

void check_version(PArray &tr, int root, const V < ll > &a) {
    for (int i = 1; i < int(a.size()); ++ i) assert(tr.query(root, i) == a[i]);
}

void test_persistent(mt19937 &rng) {
    PArray tr; tr.init({});
    assert(tr.root == 0 && tr.n == 0);
    for (int test = 0; test < 2000; ++ test) {
        int n = int(rng() % 30) + 1;
        V < ll > a(n + 1);
        for (int i = 1; i <= n; ++ i) a[i] = int(rng() % 201) - 100;
        tr.init(a);
        int first = tr.root;
        V < int > roots{first};
        V < V < ll > > history{a};
        for (int step = 0; step < 50; ++ step) {
            int old = rng() % roots.size(), pos = int(rng() % n) + 1;
            ll val = int(rng() % 2001) - 1000;
            if (step % 11 == 0) val = numeric_limits < ll > ::min();
            if (step % 11 == 1) val = numeric_limits < ll > ::max();
            a = history[old]; a[pos] = val;
            int root = tr.modify(roots[old], pos, val);
            assert(tr.root == first);
            check_version(tr, roots[old], history[old]);
            check_version(tr, root, a);
            roots.push_back(root); history.push_back(a);
            int id = rng() % roots.size();
            check_version(tr, roots[id], history[id]);
        }
        for (int i = 0; i < int(roots.size()); ++ i)
            check_version(tr, roots[i], history[i]);
        tr.init(V < ll > {0});
        tr.init(V < ll > {0, numeric_limits < ll > ::min()});
        int root = tr.modify(tr.root, 1, numeric_limits < ll > ::max());
        assert(tr.query(tr.root, 1) == numeric_limits < ll > ::min());
        assert(tr.query(root, 1) == numeric_limits < ll > ::max());
    }
}

int main() {
    mt19937 rng(20261011);
    test_beats(rng); test_persistent(rng);
    test_beats_overflow(); test_beats_large_random(rng);
    return 0;
}
