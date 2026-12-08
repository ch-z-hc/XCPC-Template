// 质数模预处理组合数、排列数与单点逆元，0 <= n < mod <= 2^31。建表 O(n + log mod)，查询 O(1)。

struct Comb {
    ll mod = 1;
    V < ll > fac, ifac;

    Comb() {}
    Comb(int n, ll mod_) { init(n, mod_); }

    void init(int n, ll mod_) {
        mod = mod_;
        fac.assign(n + 1, 1); ifac.assign(n + 1, 1);
        for (int i = 1; i <= n; i ++) fac[i] = fac[i - 1] * i % mod;
        auto qpow = [&](ll a, ll b) {
            ll res = 1;
            for (; b; b >>= 1, a = a * a % mod)
                if (b & 1) res = res * a % mod;
            return res;
        };
        ifac[n] = qpow(fac[n], mod - 2);
        for (int i = n; i >= 1; i --) ifac[i - 1] = ifac[i] * i % mod;
    }

    ll C(int n, int k) {
        if (n < 0 || k < 0 || k > n || n >= int(fac.size())) return 0;
        return fac[n] * ifac[k] % mod * ifac[n - k] % mod;
    }
    ll choose(int n, int k) { return C(n, k); }
    ll A(int n, int k) {
        if (n < 0 || k < 0 || k > n || n >= int(fac.size())) return 0;
        return fac[n] * ifac[n - k] % mod;
    }
    ll inv(int x) { return fac[x - 1] * ifac[x] % mod; }
};

/*
Comb comb(n, mod);
ll c = comb.C(n, k), a = comb.A(n, k), iv = comb.inv(5);
*/
