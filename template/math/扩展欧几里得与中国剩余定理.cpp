/*
扩展欧几里得、一般模逆元与扩展中国剩余定理（模数可不互质）。
合并 k 个方程 O(k log M)。inv 无逆元返回 -1；crt 无解或合并模数超 ll 返回 0。
*/

ll exgcd(ll a, ll b, ll &x, ll &y) {
    if (!b) { x = 1; y = 0; return a; }
    ll u, v, g = exgcd(b, a % b, u, v);
    x = v; y = u - (a / b) * v;
    return g;
}

ll inv(ll a, ll mod) {
    a %= mod;
    if (a < 0) a += mod;
    ll x, y;
    if (exgcd(a, mod, x, y) != 1) return -1;
    x %= mod;
    return x < 0 ? x + mod : x;
}

bool crt(const V < ll > &r, const V < ll > &m, ll &ans, ll &mod) {
    __extension__ typedef __int128 i128;
    ans = 0; mod = 1;
    for (int i = 0; i < int(r.size()); i ++) {
        ll x, y, g = exgcd(mod, m[i], x, y), q = m[i] / g;
        ll rem = r[i] % m[i];
        if (rem < 0) rem += m[i];
        ll d = rem - ans;
        if (d % g) return 0;
        if (mod > LLONG_MAX / q) return 0;
        ll k = i128(d / g) * x % q;
        if (k < 0) k += q;
        ans += mod * k;
        mod *= q;
    }
    return 1;
}

/*
ll x, y, g = exgcd(6, 15, x, y), iv = inv(3, 5);
ll ans, mod; bool ok = crt({2, 3}, {3, 5}, ans, mod);
*/
