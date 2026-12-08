/*
依赖「NTT 与多项式乘法」。Bostan-Mori 求 [x^k] P(x)/Q(x) 或线性递推第 k 项（k 0-based，任意 ull）。
模 NTT::mod，Q[0] 非零。时间 O(D log D log k)。
*/

int bostan_mori(V < int > p, V < int > q, ull k) {
    int mod = NTT::mod;
    while (k && !p.empty()) {
        V < int > neg = q;
        for (int i = 1; i < int(neg.size()); i += 2)
            if (neg[i]) neg[i] = mod - neg[i];
        auto a = NTT::mul(p, neg), b = NTT::mul(q, neg);
        p.clear(); q.clear();
        for (int i = int(k & 1); i < int(a.size()); i += 2) p.push_back(a[i]);
        for (int i = 0; i < int(b.size()); i += 2) q.push_back(b[i]);
        k >>= 1;
    }
    return p.empty() ? 0 : 1ll * p[0] * NTT::power(q[0], mod - 2) % mod;
}

int linear_kth(const V < int > &init, const V < int > &rec, ull k) {
    int mod = NTT::mod, d = int(rec.size());
    if (k < init.size()) return init[int(k)];
    if (!d) return 0;
    V < int > q(d + 1, 1);
    for (int i = 0; i < d; i ++) q[i + 1] = rec[i] ? mod - rec[i] : 0;
    auto p = NTT::mul(init, q);
    p.resize(d);
    return bostan_mori(p, q, k);
}

/*
int ans = linear_kth({0, 1}, {1, 1}, 1000000000000000000ull);
int coef = bostan_mori({1}, {1, NTT::mod - 1}, k);
*/
