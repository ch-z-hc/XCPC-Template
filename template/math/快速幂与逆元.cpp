/*
模幂 O(log b)，b >= 0，1 <= mod <= INT_MAX。
逆元须用质数模：单点 O(log mod)，连续 1 ~ n 为 O(n)，批量求逆 O(n + log mod)。
*/

ll pow_mod(ll a, ull b, ll mod) {
    a = (a % mod + mod) % mod;
    ll ans = 1 % mod;
    for (; b; b >>= 1, a = a * a % mod)
        if (b & 1) ans = ans * a % mod;
    return ans;
}

ll inv_mod(ll a, ll mod) { return pow_mod(a, mod - 2, mod); }

V < ll > linear_inverse(int n, ll mod) {
    V < ll > inv(n + 1);
    if (n) inv[1] = 1;
    for (int i = 2; i <= n; i ++) inv[i] = mod - (mod / i) * inv[mod % i] % mod;
    return inv;
}

V < ll > batch_inverse(const V < ll > &a, ll mod) {
    int n = int(a.size());
    V < ll > pre(n + 1, 1), ans(n);
    for (int i = 0; i < n; i ++) {
        ll x = (a[i] % mod + mod) % mod;
        pre[i + 1] = pre[i] * x % mod;
    }
    ll now = pow_mod(pre[n], mod - 2, mod);
    for (int i = n - 1; i >= 0; i --) {
        ll x = (a[i] % mod + mod) % mod;
        ans[i] = now * pre[i] % mod;
        now = now * x % mod;
    }
    return ans;
}

/*
ll x = pow_mod(-2, 3, 7), iv = inv_mod(3, 7);
auto inv = linear_inverse(4, 7), vals = batch_inverse({2, -3}, 7);
*/
