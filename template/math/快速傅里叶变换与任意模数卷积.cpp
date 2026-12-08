/*
复数 FFT 与任意正 int 模数拆系数卷积（MTT），低次在前，O(n log n)。
fft_mul 适合一般整数卷积；conv_mod 使用 15 位拆分支持负系数与任意正 int 模数（建议长度 <= 2^18）。
*/

typedef long double ld;
using Complex = complex < ld >;

void fft(V < Complex > &a, bool inv = 0) {
    int n = int(a.size());
    if (inv && n > 1) reverse(a.begin() + 1, a.end());
    for (int i = 1, j = 0; i < n; i ++) {
        int bit = n >> 1;
        for (; j & bit; bit >>= 1) j ^= bit;
        j ^= bit;
        if (i < j) swap(a[i], a[j]);
    }
    static V < Complex > roots{0, 1};
    for (int k = int(roots.size()); k < n; k *= 2) {
        Complex w = polar(1.L, acosl(-1) / k);
        roots.resize(2 * k);
        for (int j = k / 2; j < k; j ++) {
            roots[2 * j] = roots[j];
            roots[2 * j + 1] = roots[j] * w;
        }
    }
    for (int k = 1; k < n; k *= 2)
        for (int l = 0; l < n; l += 2 * k)
            for (int j = 0; j < k; j ++) {
                Complex x = a[l + j], y = a[l + k + j] * roots[k + j];
                a[l + j] = x + y;
                a[l + k + j] = x - y;
            }
    if (inv) for (auto &x : a) x /= n;
}

V < ll > fft_mul(const V < ll > &a, const V < ll > &b) {
    if (a.empty() || b.empty()) return {};
    int m = int(a.size() + b.size() - 1), n = 1;
    while (n < m) n <<= 1;
    V < Complex > x(n), y(n);
    for (int i = 0; i < int(a.size()); i ++) x[i] = a[i];
    for (int i = 0; i < int(b.size()); i ++) y[i] = b[i];
    fft(x); fft(y);
    for (int i = 0; i < n; i ++) x[i] *= y[i];
    fft(x, 1);
    V < ll > ans(m);
    for (int i = 0; i < m; i ++) ans[i] = llround(x[i].real());
    return ans;
}

V < int > conv_mod(const V < ll > &a, const V < ll > &b, int mod) {
    if (a.empty() || b.empty()) return {};
    int len = int(a.size() + b.size() - 1), n = 1, base = 1 << 15;
    while (n < len) n <<= 1;
    auto pack = [&](const V < ll > &v) {
        V < Complex > f(n);
        for (int i = 0; i < int(v.size()); i ++) {
            int x = int(v[i] % mod);
            if (x < 0) x += mod;
            f[i] = Complex(x % base, x / base);
        }
        fft(f);
        return f;
    };
    auto x = pack(a), y = pack(b);
    V < Complex > ends(n), mid(n);
    for (int i = 0; i < n; i ++) {
        int j = (n - i) % n;
        Complex lo = (x[i] + conj(x[j])) * 0.5L;
        Complex hi = (x[i] - conj(x[j])) * Complex(0, -0.5L);
        Complex u = (y[i] + conj(y[j])) * 0.5L;
        Complex v = (y[i] - conj(y[j])) * Complex(0, -0.5L);
        ends[i] = lo * u + Complex(0, 1) * hi * v;
        mid[i] = hi * u + lo * v;
    }
    fft(ends, 1); fft(mid, 1);
    V < int > ans(len);
    for (int i = 0; i < len; i ++) {
        ll hi = llround(ends[i].imag()) % mod;
        ll md = llround(mid[i].real()) % mod;
        ll lo = llround(ends[i].real()) % mod;
        ans[i] = int(((hi * base + md) % mod * base + lo) % mod);
    }
    return ans;
}

/*
auto prod = fft_mul({1, 2}, {3, 4});
auto c = conv_mod({1, -2}, {3, 4}, 1000000007);
*/
