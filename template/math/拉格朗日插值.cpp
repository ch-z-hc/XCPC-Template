/*
质数模拉格朗日插值：一般点集 O(n²)，等距点集 y[0 ~ n - 1]（x = 0 ~ n - 1）O(n)。
横坐标模意义下互异，mod <= 2^31 为质数，坐标可负。
*/

ll lagrange(const V < ll > &x, const V < ll > &y, ll at, ll mod) {
    auto qpow = [mod](ll a, ll b) {
        ll res = 1;
        for (; b; b >>= 1, a = a * a % mod) if (b & 1) res = res * a % mod;
        return res;
    };
    int n = int(x.size());
    at %= mod;
    ll ans = 0;
    for (int i = 0; i < n; i ++) {
        ll num = 1, den = 1;
        for (int j = 0; j < n; j ++)
            if (i != j) {
                num = num * ((at - x[j] % mod) % mod + mod) % mod;
                den = den * ((x[i] % mod - x[j] % mod) % mod + mod) % mod;
            }
        ans = (ans + (y[i] % mod + mod) * num % mod * qpow(den, mod - 2)) % mod;
    }
    return ans;
}

ll lagrange_eq(const V < ll > &y, ll at, ll mod) {
    int n = int(y.size());
    if (!n) return 0;
    at = (at % mod + mod) % mod;
    if (at < n) return (y[int(at)] % mod + mod) % mod;
    V < ll > pre(n + 1, 1), suf(n + 1, 1), ifac(n, 1);
    for (int i = 0; i < n; i ++) pre[i + 1] = pre[i] * ((at - i + mod) % mod) % mod;
    for (int i = n - 1; i >= 0; i --) suf[i] = suf[i + 1] * ((at - i + mod) % mod) % mod;
    ll fac = 1;
    for (int i = 1; i < n; i ++) fac = fac * i % mod;
    ll b = mod - 2, iv = 1;
    for (; b; b >>= 1, fac = fac * fac % mod) if (b & 1) iv = iv * fac % mod;
    ifac[n - 1] = iv;
    for (int i = n - 1; i >= 1; i --) ifac[i - 1] = ifac[i] * i % mod;
    ll ans = 0;
    for (int i = 0; i < n; i ++) {
        ll v = (y[i] % mod + mod) % mod * pre[i] % mod * suf[i + 1] % mod;
        v = v * ifac[i] % mod * ifac[n - 1 - i] % mod;
        if ((n - 1 - i) & 1) v = (mod - v) % mod;
        ans = (ans + v) % mod;
    }
    return ans;
}

/*
ll v1 = lagrange({0, 1, 2}, {0, 1, 4}, 10, 1000000007);
ll v2 = lagrange_eq({0, 1, 4}, 10, 1000000007);
*/
