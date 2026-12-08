/*
子集卷积与半在线子集卷积，数组长度 2^n（n <= 20），支持任意正 int 模数。
subset_conv 求 c[S] = Σ a[T] * b[S ^ T]；
subset_recurrence 令 f[0] = 1，递推 f[S] = update(S, Σ_{T != 0} g[T] * f[S ^ T])。
update 返回 [0, mod) 内的系数。时间 O(n² 2^n)，空间 O(n 2^n)。
*/

void subset_fwt_or(V < int > &a, int mod, bool inv) {
    int n = int(a.size());
    for (int k = 1; k < n; k <<= 1)
        for (int l = 0; l < n; l += k * 2)
            for (int i = 0; i < k; i ++) {
                ll x = (ll)a[l + k + i] + (inv ? -a[l + i] : a[l + i]);
                if (x < 0) x += mod;
                if (x >= mod) x -= mod;
                a[l + k + i] = x;
            }
}

V < int > subset_conv(const V < int > &a, const V < int > &b, int mod) {
    int sz = int(a.size()), n = __builtin_ctz(unsigned(sz));
    V < int > cnt(sz), ans(sz), c(sz);
    V < V < int > > f(n + 1, V < int >(sz)), g = f;
    for (int s = 0; s < sz; s ++) {
        cnt[s] = __builtin_popcount(unsigned(s));
        f[cnt[s]][s] = (a[s] % mod + (ll)mod) % mod;
        g[cnt[s]][s] = (b[s] % mod + (ll)mod) % mod;
    }
    for (int k = 0; k <= n; k ++) subset_fwt_or(f[k], mod, 0), subset_fwt_or(g[k], mod, 0);
    for (int k = 0; k <= n; k ++) {
        fill(c.begin(), c.end(), 0);
        for (int j = 0; j <= k; j ++)
            for (int s = 0; s < sz; s ++)
                c[s] = (c[s] + 1ll * f[j][s] * g[k - j][s]) % mod;
        subset_fwt_or(c, mod, 1);
        for (int s = 0; s < sz; s ++) if (cnt[s] == k) ans[s] = c[s];
    }
    return ans;
}

template < class F >
V < int > subset_recurrence(const V < int > &g, int mod, F update) {
    int sz = int(g.size()), n = __builtin_ctz(unsigned(sz));
    V < int > cnt(sz), f(sz);
    V < V < int > > a(n + 1, V < int >(sz)), b = a;
    f[0] = 1 % mod;
    fill(a[0].begin(), a[0].end(), f[0]);
    for (int s = 1; s < sz; s ++) {
        cnt[s] = cnt[s >> 1] + (s & 1);
        b[cnt[s]][s] = (g[s] % mod + (ll)mod) % mod;
    }
    for (int k = 1; k <= n; k ++) {
        subset_fwt_or(b[k], mod, 0);
        for (int j = 1; j <= k; j ++)
            for (int s = 0; s < sz; s ++)
                a[k][s] = (a[k][s] + 1ll * b[j][s] * a[k - j][s]) % mod;
        subset_fwt_or(a[k], mod, 1);
        for (int s = 0; s < sz; s ++)
            a[k][s] = cnt[s] == k ? (f[s] = int(update(s, a[k][s]))) : 0;
        subset_fwt_or(a[k], mod, 0);
    }
    return f;
}

/*
auto c = subset_conv(a, b, 998244353);
auto f = subset_recurrence({0, 1, 1, 0}, 998244353, [](int, int x) { return x; });
*/
