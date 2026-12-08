/*
依赖「NTT 与多项式乘法」。形式幂级数运算（mod = NTT::mod），低次在前且已取模，O(n log n)。
inv 要求 a[0] != 0；ln 要求 a[0] = 1；exp 要求 a[0] = 0；sqrt 无根返回 0（首项取较小根）。
divmod 去掉商和余数的高次零，零多项式为空。
*/

struct FPS {
    static V < int > inv(const V < int > &a, int n) {
        int mod = NTT::mod;
        if (!n) return {};
        V < int > b{NTT::power(a[0], mod - 2)};
        for (int len = 2; int(b.size()) < n; len <<= 1) {
            int m = min(len, n);
            V < int > c(a.begin(), a.begin() + min(m, int(a.size())));
            c = NTT::mul(c, b);
            c.resize(m);
            for (int &x : c) x = x ? mod - x : 0;
            c[0] = (c[0] + 2) % mod;
            b = NTT::mul(b, c);
            b.resize(m);
        }
        return b;
    }

    static V < int > ln(const V < int > &a, int n) {
        int mod = NTT::mod;
        if (!n) return {};
        int m = min(n, int(a.size()));
        V < int > d(max(0, m - 1));
        for (int i = 1; i < m; i ++) d[i - 1] = 1ll * i * a[i] % mod;
        d = NTT::mul(d, inv(a, n));
        d.resize(n - 1);
        V < int > b(n), iv(n, 1);
        for (int i = 2; i < n; i ++) iv[i] = mod - 1ll * (mod / i) * iv[mod % i] % mod;
        for (int i = 1; i < n; i ++) b[i] = 1ll * d[i - 1] * iv[i] % mod;
        return b;
    }

    static V < int > exp(const V < int > &a, int n) {
        int mod = NTT::mod;
        if (!n) return {};
        V < int > b{1};
        for (int len = 2; int(b.size()) < n; len <<= 1) {
            int m = min(len, n);
            V < int > c = ln(b, m);
            for (int i = 0; i < m; i ++) {
                c[i] = (i < int(a.size()) ? a[i] : 0) - c[i];
                if (c[i] < 0) c[i] += mod;
            }
            c[0] = (c[0] + 1) % mod;
            b = NTT::mul(b, c);
            b.resize(m);
        }
        return b;
    }

    static V < int > pow(const V < int > &a, ull k, int n) {
        int mod = NTT::mod;
        if (!n) return {};
        V < int > ans(n);
        if (!k) { ans[0] = 1; return ans; }
        int p = 0, m = min(n, int(a.size()));
        while (p < m && !a[p]) p ++;
        if (p == m || (p && k > ull((n - 1) / p))) return ans;
        int shift = int(p * k), len = n - shift;
        int iv = NTT::power(a[p], mod - 2);
        V < int > b(len);
        for (int i = 0; i < len && i + p < m; i ++) b[i] = 1ll * a[i + p] * iv % mod;
        b = ln(b, len);
        for (int &x : b) x = 1ll * x * (k % mod) % mod;
        b = exp(b, len);
        int v = NTT::power(a[p], int(k % (mod - 1)));
        for (int i = 0; i < len; i ++) ans[i + shift] = 1ll * b[i] * v % mod;
        return ans;
    }

    static int sqrt_mod(int a) {
        int mod = NTT::mod;
        if (!a) return 0;
        if (NTT::power(a, (mod - 1) / 2) != 1) return -1;
        int q = mod - 1, s = 0;
        while (!(q & 1)) q >>= 1, s ++;
        int c = NTT::power(NTT::G, q), t = NTT::power(a, q), r = NTT::power(a, (q + 1) / 2);
        while (t != 1) {
            int i = 0, v = t;
            while (v != 1) v = 1ll * v * v % mod, i ++;
            int b = NTT::power(c, 1 << (s - i - 1));
            r = 1ll * r * b % mod;
            c = 1ll * b * b % mod; t = 1ll * t * c % mod;
            s = i;
        }
        return min(r, mod - r);
    }

    static bool sqrt(const V < int > &a, int n, V < int > &ans) {
        int mod = NTT::mod;
        if (!n) { ans.clear(); return 1; }
        int p = 0, m = min(n, int(a.size()));
        while (p < m && !a[p]) p ++;
        if (p == m) { ans.assign(n, 0); return 1; }
        if (p & 1) return 0;
        int r = sqrt_mod(a[p]);
        if (r == -1) return 0;
        int len = n - p;
        V < int > c(len), b{r};
        for (int i = 0; i < len && i + p < m; i ++) c[i] = a[i + p];
        for (int sz = 2; int(b.size()) < len; sz <<= 1) {
            int k = min(sz, len);
            V < int > d(c.begin(), c.begin() + k);
            d = NTT::mul(d, inv(b, k));
            d.resize(k); b.resize(k);
            for (int i = 0; i < k; i ++)
                b[i] = 1ll * (b[i] + d[i]) * ((mod + 1) / 2) % mod;
        }
        ans.assign(n, 0);
        for (int i = 0; i < len; i ++) ans[i + p / 2] = b[i];
        return 1;
    }

    static pair < V < int >, V < int > > divmod(V < int > a, V < int > b) {
        int mod = NTT::mod;
        while (!a.empty() && !a.back()) a.pop_back();
        while (!b.empty() && !b.back()) b.pop_back();
        if (a.size() < b.size()) return {{}, a};
        int n = int(a.size()), m = int(b.size()), k = n - m + 1;
        V < int > ar = a, br = b;
        reverse(ar.begin(), ar.end()); reverse(br.begin(), br.end());
        ar.resize(k);
        V < int > q = NTT::mul(ar, inv(br, k));
        q.resize(k);
        reverse(q.begin(), q.end());
        V < int > r = NTT::mul(q, b);
        r.resize(m - 1);
        for (int i = 0; i < m - 1; i ++) {
            r[i] = a[i] - r[i];
            if (r[i] < 0) r[i] += mod;
        }
        while (!q.empty() && !q.back()) q.pop_back();
        while (!r.empty() && !r.back()) r.pop_back();
        return {q, r};
    }
};

/*
V < int > a{1, 2, 1}, b{1, 1}, root;
auto iv = FPS::inv(a, 8), lg = FPS::ln(a, 8), ex = FPS::exp(lg, 8), pw = FPS::pow(a, 3, 8);
bool ok = FPS::sqrt(a, 8, root);
auto [q, r] = FPS::divmod(a, b);
*/
