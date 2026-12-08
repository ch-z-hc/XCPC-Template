/*
依赖「NTT 与多项式乘法」（仅 stirling2_row 需要）。
无符号第一类、第二类斯特林数整表 O(n²)；第二类第 n 行 NTT 版 O(n log n)，模 NTT::mod。
*/

V < V < ll > > stirling1(int n, ll mod) {
    V < V < ll > > s(n + 1, V < ll >(n + 1));
    s[0][0] = 1 % mod;
    for (int i = 1; i <= n; i ++)
        for (int j = 1; j <= i; j ++)
            s[i][j] = (s[i - 1][j - 1] + (i - 1) * s[i - 1][j]) % mod;
    return s;
}

V < V < ll > > stirling2(int n, ll mod) {
    V < V < ll > > s(n + 1, V < ll >(n + 1));
    s[0][0] = 1 % mod;
    for (int i = 1; i <= n; i ++)
        for (int j = 1; j <= i; j ++)
            s[i][j] = (s[i - 1][j - 1] + j * s[i - 1][j]) % mod;
    return s;
}

V < int > stirling2_row(int n) {
    int mod = NTT::mod;
    V < int > fac(n + 1, 1), ifac(n + 1, 1), a(n + 1), b(n + 1);
    for (int i = 1; i <= n; i ++) fac[i] = 1ll * fac[i - 1] * i % mod;
    ifac[n] = NTT::power(fac[n], mod - 2);
    for (int i = n; i; i --) ifac[i - 1] = 1ll * ifac[i] * i % mod;
    for (int i = 0; i <= n; i ++) {
        a[i] = 1ll * NTT::power(i, n) * ifac[i] % mod;
        b[i] = (i & 1) ? (mod - ifac[i]) % mod : ifac[i];
    }
    a = NTT::mul(a, b);
    a.resize(n + 1);
    return a;
}

/*
auto s = stirling1(n, mod); auto t = stirling2(n, mod);
auto row = stirling2_row(n);
*/
