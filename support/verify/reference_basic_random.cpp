#include "contest_preamble.hpp"
#include "../../template/others/稀疏表.cpp"
#include "../../template/math/高精度整数.cpp"
#include "../../template/math/固定底数快速幂.cpp"
#include "../../template/math/素性测试与整数分解.cpp"
#include "../../template/math/原根.cpp"
#include "../../template/math/整除分块.cpp"
#include "../../template/others/公历日期换算.cpp"
#include "../../template/others/整数取整与前缀异或.cpp"
#include "../../template/others/缓冲整数读写.cpp"
#include "../../template/geometry/整点凸壳与闵可夫斯基和.cpp"

int main() {
    for (int n = 1; n <= 150; n ++) {
        V < int > roots;
        int phi_ref = 0;
        for (int a = 0; a < n; a ++) if (gcd(a, n) == 1) {
            phi_ref ++;
            set < int > powers;
            for (int x = 1 % n; powers.insert(x).se; x = x * a % n) {}
            bool ok = true;
            for (int k = 0; k < n; k ++) if (gcd(k, n) == 1 && !powers.count(k)) ok = false;
            if (ok) roots.push_back(a);
        }
        assert(all_roots(n) == roots);
        ll phi = 0;
        ll g = min_root(n, phi);
        if (roots.empty()) assert(g == -1);
        else assert(g == roots[0] && phi == phi_ref);
    }
    FixedPower f;
    for (int mod : {1, 2, 17, INT_MAX}) {
        f.init(-9, 1234, mod);
        ll x = 1 % mod;
        for (int i = 0; i <= 1234; i ++) {
            assert(f.pow(i) == x);
            x = (mod - 9ll % mod) * x % mod;
        }
    }
    for (int a = -50; a <= 50; a ++) for (int b = -30; b <= 30; b ++) if (b) {
        assert(floor_div(a, b) == floor(double(a) / b));
        assert(ceil_div(a, b) == ceil(double(a) / b));
    }
    ull xr = 0;
    for (ull n = 0; n <= 10000; n ++) {
        xr ^= n;
        assert(prefix_xor(n) == xr);
        ull q = int_sqrt(n);
        assert(q * q <= n && (q + 1) * (q + 1) > n);
        assert(int_sqrt(n, true) == q + (q * q != n));
        for (ull a = 2; n && a < 15; a ++) {
            ull v = 1; int k = 0;
            while (v * a <= n) v *= a, k ++;
            assert(int_log(a, n) == k && int_log(a, n, true) == k + (v != n));
        }
    }
    assert(int_sqrt(ULLONG_MAX, true) == (1ull << 32));
    assert(day_number(1, 1, 1) == 0);
    int day = 0;
    for (int y = 1; y <= 800; y ++) for (int m = 1; m <= 12; m ++) {
        int days[] = {0, 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
        days[2] += y % 4 == 0 && (y % 100 != 0 || y % 400 == 0);
        for (int d = 1; d <= days[m]; d ++, day ++) {
            array < int, 3 > expected{y, m, d};
            assert(day_number(y, m, d) == day && civil_date(day) == expected);
        }
    }
    mt19937_64 rng(20261127);
    auto rand_int = [&](ll l, ll r) {
        return l + ll(rng() % ull(r - l + 1));
    };
    BigInt a("123456789012345678901234567890"), b("-98765432109876543210");
    assert(a.str() == "123456789012345678901234567890");
    assert(b.str() == "-98765432109876543210");
    assert(BigInt(0).str() == "0" && (-BigInt(0)).str() == "0");
    assert(BigInt(LLONG_MIN).str() == to_string(LLONG_MIN));
    for (int v : {79, -79, INT_MIN, 1000000007}) {
        auto [q, r] = a.divmod(v);
        assert(q * BigInt(v) + BigInt(r) == a);
        auto [qb, rb] = b.divmod(v);
        assert(qb * BigInt(v) + BigInt(rb) == b);
    }
    __extension__ typedef __int128 i128;
    auto i128_str = [](i128 x) {
        if (!x) return string("0");
        bool neg = x < 0;
        if (neg) x = -x;
        string s;
        while (x) s += char('0' + int(x % 10)), x /= 10;
        if (neg) s += '-';
        reverse(s.begin(), s.end());
        return s;
    };
    for (int t = 0; t < 1000; t ++) {
        ll x = rand_int(-1000000000000000LL, 1000000000000000LL);
        ll y = rand_int(-1000000000000000LL, 1000000000000000LL);
        BigInt bx(x), by(y);
        assert((bx + by).str() == i128_str(i128(x) + y));
        assert((bx - by).str() == i128_str(i128(x) - y));
        assert((bx * by).str() == i128_str(i128(x) * y));
        assert((bx < by) == (x < y) && (bx == by) == (x == y));
        int d = int(rand_int(1, 1000000));
        if (t & 1) d = -d;
        auto [q, r] = bx.divmod(d);
        assert(q.str() == i128_str(x / d) && r == int(x % d));
    }
    FILE *tmp = tmpfile(); assert(tmp);
    __extension__ __int128_t lo = numeric_limits < __int128_t >::min();
    __extension__ __uint128_t hi = numeric_limits < __uint128_t >::max();
    {
        FastOutput out(tmp); out.write(lo); out.put(' '); out.write(hi);
        char token[] = " abc "; out.write(token); out.write(LLONG_MIN); out.put(' '); out.write(string(135000, 'q'));
    }
    rewind(tmp);
    FastInput in(tmp); __extension__ __int128_t v; __extension__ __uint128_t u; string word; ll l;
    assert(in.read(v) && v == lo && in.read(u) && u == hi && in.read(word) && word == "abc");
    assert(in.read(l) && l == LLONG_MIN && in.read(word) && word == string(135000, 'q'));
    assert(!in.read(l)); fclose(tmp);
    ST st;
    st.build({0, 12, 18, 21}); assert(st.query(3, 1) == 21 && st.query(1, 2) == 18);
    for (int t = 0; t < 100; t ++) {
        int n = int(rand_int(1, 40));
        V < ll > arr(n + 1);
        for (int i = 1; i <= n; i ++) arr[i] = rand_int(-1000, 1000);
        ST s(arr);
        for (int l = 1; l <= n; l ++) {
            ll mx = arr[l];
            for (int r = l; r <= n; r ++) {
                mx = max(mx, arr[r]);
                assert(s.query(l, r) == mx && s.query(r, l) == mx);
            }
        }
    }
    for (int t = 0; t < 100; t ++) {
        V < ll > v{rand_int(0, 80), rand_int(0, 80)};
        for (bool up : {false, true}) {
            int next = 1;
            auto key = [&](ll i) { return make_pair((v[0] + up * (i - 1)) / i,
                                                    (v[1] + up * (i - 1)) / i); };
            div_blocks(v, 99, up, [&](ll l, ll r) {
                assert(l == next && key(l) == key(r) && (r == 99 || key(r) != key(r + 1)));
                next = r + 1;
            });
            assert(next == 100);
        }
    }
    using H = IntHull;
    using P = H::P;
    for (int t = 0; t < 2000; t ++) {
        V < P > a, b, pairs;
        for (auto *v : {&a, &b}) {
            int n = int(rand_int(0, 9));
            for (int i = 0; i < n; i ++) v->push_back({rand_int(-3, 3), rand_int(-3, 3)});
        }
        for (P p : a) for (P q : b) pairs.push_back(p + q);
        assert(H::sum(H::hull(a), H::hull(b)) == H::hull(pairs));
        for (bool upper : {false, true}) {
            auto h = H::chain(a, upper);
            for (size_t i = 1; i < h.size(); i ++) {
                assert(h[i - 1].x < h[i].x);
                for (P p : a) {
                    auto d = (h[i] - h[i - 1]).det(p - h[i - 1]);
                    assert(upper ? d <= 0 : d >= 0);
                }
            }
        }
    }
    ll k = 1000000000000000000ll;
    assert((P{k, k}).det(P{-k, k}) == H::Int(2) * k * k);
    cout << "PASS: reference basic random tests\n";
}
