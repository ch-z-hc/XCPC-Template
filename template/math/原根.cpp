/*
先复制「素性测试与整数分解」。primitive_root(p) 求 ull 范围质数 p 的最小原根。
min_root(m, phi) 用于正 ll 模数，无原根返回 -1。m = 1 约定为 0。
分解欧拉函数值后，枚举到答案 g 需 O(g t log m)，t 为欧拉函数值的不同质因子数。
*/

ull primitive_root(ull m, ull phi) {
    auto f = factor(phi);
    f.erase(unique(f.begin(), f.end()), f.end());
    for (ull g = 1;; g ++) {
        if (gcd(g, m) != 1) continue;
        bool ok = 1;
        for (ull p : f)
            if (pow_u64(g, phi / p, m) == 1) { ok = 0; break; }
        if (ok) return g;
    }
}

ull primitive_root(ull p) { return primitive_root(p, p - 1); }

ll min_root(ll m, ll &phi) {
    phi = 1;
    if (m == 1) return 0;
    auto f = factor(m);
    f.erase(unique(f.begin(), f.end()), f.end());
    if ((m % 4 == 0 && m != 4) || int(f.size()) > 1 + (m % 2 == 0)) return -1;
    phi = m;
    for (ll p : f) phi -= phi / p;
    return primitive_root(m, phi);
}

V < int > all_roots(int m) {
    ll phi, g = min_root(m, phi);
    if (g < 0) return {};
    V < int > ans;
    ll x = 1;
    for (int k = 1; k <= phi; k ++) {
        x = x * g % m;
        if (gcd(k, int(phi)) == 1) ans.push_back(int(x));
    }
    sort(ans.begin(), ans.end());
    return ans;
}

/*
ull root = primitive_root(998244353);
ll phi, g = min_root(18, phi);
auto roots = all_roots(18);
*/
