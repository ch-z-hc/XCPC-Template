/*
快速沃尔什变换（OR / AND / XOR），O(n log n)。长度 n 为 2 的幂，系数已取模，1 < mod <= 2^31。
inv = 0 正变换，inv = 1 逆变换（XOR 逆变换要求奇质数模）。
*/

void fwt_or(V < ll > &a, ll mod, bool inv = 0) {
    int n = int(a.size());
    for (int k = 1; k < n; k <<= 1)
        for (int l = 0; l < n; l += k * 2)
            for (int i = 0; i < k; i ++) {
                ll &hi = a[l + k + i], lo = a[l + i];
                hi = (inv ? hi - lo + mod : hi + lo) % mod;
            }
}

void fwt_and(V < ll > &a, ll mod, bool inv = 0) {
    int n = int(a.size());
    for (int k = 1; k < n; k <<= 1)
        for (int l = 0; l < n; l += k * 2)
            for (int i = 0; i < k; i ++) {
                ll &lo = a[l + i], hi = a[l + k + i];
                lo = (inv ? lo - hi + mod : lo + hi) % mod;
            }
}

void fwt_xor(V < ll > &a, ll mod, bool inv = 0) {
    int n = int(a.size());
    for (int k = 1; k < n; k <<= 1)
        for (int l = 0; l < n; l += k * 2)
            for (int i = 0; i < k; i ++) {
                ll x = a[l + i], y = a[l + k + i];
                a[l + i] = (x + y) % mod;
                a[l + k + i] = (x - y + mod) % mod;
            }
    if (inv) {
        ll iv = 1, x = n, b = mod - 2;
        for (; b; b >>= 1, x = x * x % mod) if (b & 1) iv = iv * x % mod;
        for (ll &v : a) v = v * iv % mod;
    }
}

/*
V < ll > a{0, 1, 2, 3}; ll mod = 17;
fwt_or(a, mod); fwt_or(a, mod, 1);
fwt_and(a, mod); fwt_and(a, mod, 1);
fwt_xor(a, mod); fwt_xor(a, mod, 1);
*/
