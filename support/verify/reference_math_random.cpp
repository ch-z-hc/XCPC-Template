#include "contest_preamble.hpp"
#include "../../template/math/快速数论变换与多项式乘法.cpp"
#include "../../template/math/多项式基本运算.cpp"
#include "../../template/math/组合数.cpp"
#include "../../template/math/多项式多点求值与快速插值.cpp"
#include "../../template/math/快速傅里叶变换与任意模数卷积.cpp"
#include "../../template/math/快速沃尔什变换.cpp"
#include "../../template/math/杨辉三角.cpp"
#include "../../template/math/多项式微积分与转置卷积.cpp"
#include "../../template/math/多项式平移与等比求值.cpp"
#include "../../template/math/子集卷积.cpp"

int main() {
    const int mod = NTT::mod;
    mt19937 rng(2711);
    auto value = [&](const V < int > &a, int x) {
        ll ans = 0;
        for (auto it = a.rbegin(); it != a.rend(); it ++) ans = (ans * x + *it) % mod;
        return int(ans);
    };
    for (int test = 0; test < 300; test ++) {
        int n = 1 + rng() % 28, m = rng() % 25;
        V < int > a(n), b(n);
        for (int &x : a) x = rng() % mod;
        for (int i = 1; i < n; i ++) b[i] = rng() % mod;
        int c = test % 5 == 0 ? 0 : test % 5 == 1 ? mod - 2 : rng() % mod;
        auto shift = taylor_shift(a, c), z = chirp_z(a, c, m);
        int p = 1;
        for (int i = 0; i < m; i ++) {
            assert(z[i] == value(a, p));
            p = 1ll * p * c % mod;
        }
        V < int > samples;
        for (int i = 0; i < n; i ++) samples.push_back(value(a, i));
        auto y = shift_samples(samples, c);
        for (int i = 0; i < n; i ++) {
            assert(y[i] == value(a, (c + i) % mod));
            assert(y[i] == value(shift, i));
        }
        assert(poly_deriv(poly_integ(a)) == a);
        auto corr = poly_corr(a, b);
        for (int i = 0; i < n; i ++) {
            ll ans = 0;
            for (int j = 0; j + i < n; j ++) ans = (ans + 1ll * a[i + j] * b[j]) % mod;
            assert(corr[i] == ans);
        }
        auto fold = cyclic_fold(a, 3);
        for (int i = 0; i < 3; i ++) {
            ll ans = 0;
            for (int j = i; j < n; j += 3) ans += a[j];
            assert(fold[i] == ans % mod);
        }
        ull k = (ull(rng()) << 32) | rng();
        a[0] = 1 + rng() % (mod - 1);
        assert(sparse_power(a, k, n) == FPS::pow(a, k, n));
        int pmod = test % 6 == 0 ? 1 : INT_MAX - int(rng() % 5000);
        V < ll > al(n), bl(n);
        for (ll &x : al) x = int(rng());
        for (ll &x : bl) x = int(rng());
        auto prod = conv_mod(al, bl, pmod);
        V < int > check(2 * n - 1);
        for (int i = 0; i < n; i ++) for (int j = 0; j < n; j ++)
            check[i + j] = (check[i + j] + 1ll * al[i] * bl[j]) % pmod;
        for (int &x : check) if (x < 0) x += pmod;
        assert(prod == check);
    }
    V < ll > dense(4096, INT_MAX - 1);
    auto triangle = conv_mod(dense, dense, INT_MAX);
    for (int i = 0; i < int(triangle.size()); i ++)
        assert(triangle[i] == min(i + 1, int(triangle.size()) - i));
    assert(chirp_z({}, 0, 12) == V < int >(12) && shift_samples({}, 0).empty());
    auto c = pascal(50, 1000);
    assert(c[0][0] == 1 && c[50][25] == 752 && c[28][1] == 28);
    for (int n = 0; n <= 8; n ++) {
        int m = 1 << n;
        V < int > g(m), f(m);
        for (int &x : g) x = int(rng() % 99);
        auto update = [](int s, int x) { return (x + s) % 101; };
        f[0] = 1;
        for (int s = 1; s < m; s ++) {
            ll sum = 0;
            for (int t = s; t; t = (t - 1) & s) sum += 1ll * g[t] * f[s ^ t];
            f[s] = update(s, int(sum % 101));
        }
        assert(f == subset_recurrence(g, 101, update));
    }
    for (int t = 0; t < 200; t ++) {
        int n = 1 << (rng() % 7);
        ll fmod = V < ll >{3, 17, 101, 998244353, 1000000007}[t % 5];
        V < ll > a(n), b(n), cor(n), cand(n), cxor(n);
        for (ll &x : a) x = rng() % fmod;
        for (ll &x : b) x = rng() % fmod;
        for (int i = 0; i < n; i ++) for (int j = 0; j < n; j ++) {
            cor[i | j] = (cor[i | j] + a[i] * b[j]) % fmod;
            cand[i & j] = (cand[i & j] + a[i] * b[j]) % fmod;
            cxor[i ^ j] = (cxor[i ^ j] + a[i] * b[j]) % fmod;
        }
        auto run_fwt = [&](auto fn) {
            auto u = a, v = b;
            fn(u, fmod, false); fn(v, fmod, false);
            for (int i = 0; i < n; i ++) u[i] = u[i] * v[i] % fmod;
            fn(u, fmod, true);
            return u;
        };
        assert(run_fwt(fwt_or) == cor);
        assert(run_fwt(fwt_and) == cand);
        assert(run_fwt(fwt_xor) == cxor);
    }
    cout << "PASS: reference math random tests\n";
}
