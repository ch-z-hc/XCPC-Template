/*
64 位无符号整数确定性 Miller-Rabin 判素与 Pollard-Rho 质因数分解。
使用 __int128 模乘，单次判素 O(log n)，分解期望约 O(n^(1/4))。
factor 对 n < 2 返回空表，其余按升序返回质因子（含重数）。
*/

__extension__ typedef unsigned __int128 u128;

ull mul_mod(ull a, ull b, ull mod) { return ull(u128(a) * b % mod); }

ull pow_u64(ull a, ull b, ull mod) {
    ull ans = 1 % mod;
    for (a %= mod; b; b >>= 1, a = mul_mod(a, a, mod))
        if (b & 1) ans = mul_mod(ans, a, mod);
    return ans;
}

bool is_prime(ull n) {
    if (n < 2) return 0;
    for (ull p : {2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37})
        if (n % p == 0) return n == p;
    ull d = n - 1;
    int s = 0;
    while (!(d & 1)) d >>= 1, s ++;
    for (ull a : {2ull, 325ull, 9375ull, 28178ull,
                  450775ull, 9780504ull, 1795265022ull}) {
        if (a % n == 0) continue;
        ull x = pow_u64(a, d, n);
        if (x == 1 || x == n - 1) continue;
        bool ok = 0;
        for (int i = 1; i < s; i ++) {
            x = mul_mod(x, x, n);
            if (x == n - 1) { ok = 1; break; }
        }
        if (!ok) return 0;
    }
    return 1;
}

ull rho(ull n) {
    if (n % 2 == 0) return 2;
    static mt19937_64 rng(712367821);
    while (1) {
        ull c = rng() % (n - 1) + 1, x = rng() % n, y = x, d = 1;
        auto f = [&](ull v) { return ull((u128(v) * v + c) % n); };
        while (d == 1) {
            ull a = x, b = y, prod = 1;
            for (int i = 0; i < 128; i ++) {
                x = f(x); y = f(f(y));
                ull dif = x > y ? x - y : y - x;
                prod = mul_mod(prod, dif, n);
            }
            d = gcd(prod, n);
            if (d == n) {
                x = a; y = b;
                do {
                    x = f(x); y = f(f(y));
                    d = gcd(x > y ? x - y : y - x, n);
                } while (d == 1);
            }
        }
        if (d != n) return d;
    }
}

V < ull > factor(ull n) {
    V < ull > ans;
    auto dfs = [&](auto &&self, ull x) -> void {
        if (x < 2) return;
        if (is_prime(x)) { ans.push_back(x); return; }
        ull d = rho(x);
        self(self, d); self(self, x / d);
    };
    dfs(dfs, n);
    sort(ans.begin(), ans.end());
    return ans;
}

/*
bool prime = is_prime(97); auto factors = factor(84);
*/
