/*
无依赖手写有符号高精度整数（压 9 位，十进制基 10^9），支持加减乘、除模小整数、比较与字符串互转。
加减 O(n)，乘法 O(n²)，除模小整数（非零 int）O(n)。
*/

struct BigInt {
    static const int BASE = 1000000000;
    int sign = 1;
    V < int > a;

    BigInt(ll x = 0) { *this = x; }
    BigInt(const string &s) { read(s); }

    void trim() {
        while (!a.empty() && !a.back()) a.pop_back();
        if (a.empty()) sign = 1;
    }

    BigInt &operator=(ll x) {
        a.clear(); sign = 1;
        if (x < 0) sign = -1;
        for (; x; x /= BASE) a.push_back(abs(int(x % BASE)));
        return *this;
    }

    void read(const string &s) {
        a.clear(); sign = 1;
        int p = 0;
        while (p < int(s.size()) && (s[p] == '-' || s[p] == '+'))
            if (s[p ++] == '-') sign = -sign;
        for (int i = int(s.size()) - 1; i >= p; i -= 9) {
            int x = 0;
            for (int j = max(p, i - 8); j <= i; j ++) x = x * 10 + (s[j] - '0');
            a.push_back(x);
        }
        trim();
    }

    string str() const {
        if (a.empty()) return "0";
        string s = sign < 0 ? "-" : "";
        s += to_string(a.back());
        for (int i = int(a.size()) - 2; i >= 0; i --) {
            string t = to_string(a[i]);
            s += string(9 - t.size(), '0') + t;
        }
        return s;
    }

    static int cmp_abs(const BigInt &x, const BigInt &y) {
        if (x.a.size() != y.a.size()) return x.a.size() < y.a.size() ? -1 : 1;
        for (int i = int(x.a.size()) - 1; i >= 0; i --)
            if (x.a[i] != y.a[i]) return x.a[i] < y.a[i] ? -1 : 1;
        return 0;
    }

    bool operator<(const BigInt &o) const {
        if (sign != o.sign) return sign < o.sign;
        return sign * cmp_abs(*this, o) < 0;
    }
    bool operator==(const BigInt &o) const { return sign == o.sign && a == o.a; }
    BigInt operator-() const { BigInt r = *this; if (!r.a.empty()) r.sign = -r.sign; return r; }

    BigInt operator+(const BigInt &o) const {
        if (sign == o.sign) {
            BigInt r = *this;
            int n = max(int(r.a.size()), int(o.a.size())), c = 0;
            r.a.resize(n);
            for (int i = 0; i < n || c; i ++) {
                if (i == int(r.a.size())) r.a.push_back(0);
                r.a[i] += c + (i < int(o.a.size()) ? o.a[i] : 0);
                c = r.a[i] >= BASE;
                if (c) r.a[i] -= BASE;
            }
            return r;
        }
        if (cmp_abs(*this, o) >= 0) {
            BigInt r = *this;
            for (int i = 0, c = 0; i < int(o.a.size()) || c; i ++) {
                r.a[i] -= c + (i < int(o.a.size()) ? o.a[i] : 0);
                c = r.a[i] < 0;
                if (c) r.a[i] += BASE;
            }
            r.trim();
            return r;
        }
        return -((-o) + (-(*this)));
    }

    BigInt operator-(const BigInt &o) const { return *this + (-o); }

    BigInt operator*(const BigInt &o) const {
        BigInt r;
        r.sign = sign * o.sign;
        r.a.assign(a.size() + o.a.size(), 0);
        for (int i = 0; i < int(a.size()); i ++) {
            ll c = 0;
            for (int j = 0; j < int(o.a.size()) || c; j ++) {
                ll cur = r.a[i + j] + c + (j < int(o.a.size()) ? 1ll * a[i] * o.a[j] : 0);
                r.a[i + j] = int(cur % BASE);
                c = cur / BASE;
            }
        }
        r.trim();
        return r;
    }

    pair < BigInt, int > divmod(int v) const {
        BigInt q = *this;
        ll d = abs((ll)v), rem = 0;
        if (v < 0) q.sign = -q.sign;
        for (int i = int(q.a.size()) - 1; i >= 0; i --) {
            ll cur = q.a[i] + rem * BASE;
            q.a[i] = int(cur / d);
            rem = cur % d;
        }
        q.trim();
        return {q, int(rem * sign)};
    }
};
const int BigInt::BASE;

/*
BigInt a("123456789012345678901234567890"), b("98765432109876543210");
BigInt c = a * b + a - b;
auto [q, r] = c.divmod(97);
cout << c.str() << ' ' << q.str() << ' ' << r;
*/
