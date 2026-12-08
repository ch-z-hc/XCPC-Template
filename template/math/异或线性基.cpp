/*
63 位异或线性基（0 <= x < 2^63），rk 为基的秩。
插入、查询、最大/最小异或 O(63)，合并 O(63²)。
查第 k 小前先调用 rebuild()（O(63²)），之后每次 kth(k, ans) O(63)，k 从 0 数含 0，无解返回 0。
*/

struct Basis {
    array < ull, 63 > p{};
    V < ull > d;
    int rk = 0;

    void clear() { p.fill(0); d.clear(); rk = 0; }

    bool insert(ull x) {
        for (int i = 62; i >= 0; i --)
            if (x >> i & 1ull) {
                if (p[i]) x ^= p[i];
                else { p[i] = x; rk ++; return 1; }
            }
        return 0;
    }

    void merge(const Basis &o) {
        for (int i = 62; i >= 0; i --)
            if (o.p[i]) insert(o.p[i]);
    }

    bool contains(ull x) {
        for (int i = 62; i >= 0; i --)
            if (x >> i & 1ull) {
                if (!p[i]) return 0;
                x ^= p[i];
            }
        return 1;
    }

    ull max_xor(ull x = 0) {
        for (int i = 62; i >= 0; i --) x = max(x, x ^ p[i]);
        return x;
    }

    ull min_xor(ull x = 0) {
        if (!x) {
            for (int i = 0; i < 63; i ++) if (p[i]) return p[i];
            return 0;
        }
        for (int i = 62; i >= 0; i --) x = min(x, x ^ p[i]);
        return x;
    }

    void rebuild() {
        auto a = p;
        d.clear();
        for (int i = 0; i < 63; i ++)
            if (a[i]) {
                for (int j = 0; j < i; j ++)
                    if (a[i] >> j & 1ull) a[i] ^= a[j];
                d.push_back(a[i]);
            }
    }

    bool kth(ull k, ull &ans) {
        if (int(d.size()) != rk) rebuild();
        if (k >= (1ull << rk)) return 0;
        ans = 0;
        for (int i = 0; i < rk; i ++)
            if (k >> i & 1ull) ans ^= d[i];
        return 1;
    }
};

/*
Basis base; base.insert(5); base.insert(3);
ull hi = base.max_xor(), lo = base.min_xor(), x;
if (base.kth(1, x)) cout << x;
*/
