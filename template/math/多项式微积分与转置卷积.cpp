/*
依赖「NTT 与多项式乘法」。模 NTT::mod，低次在前且已取模。
求导、积分、按 x^k - 1 折叠为 O(n)；相关（转置卷积）c[t] = Σ a[t + j] b[j] 为 O(n log n)；
sparse_power 求稀疏多项式 a^k 前 n 项（a[0] != 0），O(|a| + n * 非零项数 + log k)。
*/

V < int > poly_deriv(const V < int > &a) {
    V < int > f;
    for (int i = 1; i < int(a.size()); i ++) f.push_back(1ll * i * a[i] % NTT::mod);
    return f;
}

V < int > poly_integ(const V < int > &a) {
    int mod = NTT::mod;
    V < int > inv(a.size() + 1, 1), f(a.size() + 1);
    for (int i = 1; i <= int(a.size()); i ++) {
        if (i > 1) inv[i] = mod - 1ll * (mod / i) * inv[mod % i] % mod;
        f[i] = 1ll * a[i - 1] * inv[i] % mod;
    }
    return f;
}

V < int > cyclic_fold(const V < int > &a, int k) {
    V < int > f(k);
    for (int i = 0; i < int(a.size()); i ++) f[i % k] = (f[i % k] + a[i]) % NTT::mod;
    return f;
}

V < int > poly_corr(const V < int > &a, V < int > b) {
    if (b.empty()) return V < int >(a.size());
    reverse(b.begin(), b.end());
    auto h = NTT::mul(a, b);
    if (h.empty()) return {};
    return V < int >(h.begin() + b.size() - 1, h.end());
}

V < int > sparse_power(const V < int > &a, ull k, int n) {
    if (!n) return {};
    int mod = NTT::mod, inv0 = NTT::power(a[0], mod - 2);
    V < pii > terms;
    for (int j = 1; j < min(n, int(a.size())); j ++)
        if (a[j]) terms.push_back({j, int(1ll * a[j] * inv0 % mod)});
    V < int > f(n), inv(n, 1);
    f[0] = NTT::power(a[0], int(k % (mod - 1)));
    ll exp = (k % mod + 1) % mod;
    for (int i = 1; i < n; i ++) {
        if (i > 1) inv[i] = mod - 1ll * (mod / i) * inv[mod % i] % mod;
        ll v = 0;
        for (auto [j, w] : terms) {
            if (j > i) break;
            ll c = (exp * j - i + mod) % mod;
            v = (v + c * w % mod * f[i - j]) % mod;
        }
        f[i] = v * inv[i] % mod;
    }
    return f;
}

/*
auto d = poly_deriv({1, 2, 3}), a = poly_integ(d);
auto f = cyclic_fold({1, 2, 3}, 2), g = poly_corr({1, 2, 3}, {2, 1});
auto h = sparse_power({1, 0, 1}, 100, 50);
*/
