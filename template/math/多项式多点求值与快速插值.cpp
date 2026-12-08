/*
依赖「NTT 与多项式乘法」「多项式基本运算」。模 NTT::mod，低次在前，点和系数先取模。
多点求值可用重复点，插值横坐标须互异。时间 O((n + m) log²(n + m))。
*/

struct Multipoint {
    int n = 0;
    V < int > x;
    V < V < int > > prod;

    void build(int p, int l, int r) {
        if (l == r) {
            prod[p] = {x[l] ? NTT::mod - x[l] : 0, 1};
            return;
        }
        int mid = (l + r) / 2;
        build(p * 2, l, mid);
        build(p * 2 + 1, mid + 1, r);
        prod[p] = NTT::mul(prod[p * 2], prod[p * 2 + 1]);
    }

    void build(const V < int > &points) {
        x = points; n = int(x.size());
        prod.assign(4 * max(1, n), {});
        if (n) build(1, 0, n - 1);
    }

    V < int > rem(const V < int > &a, const V < int > &b) {
        return a.size() < b.size() ? a : FPS::divmod(a, b).se;
    }

    void eval(int p, int l, int r, const V < int > &a, V < int > &ans) {
        if (l == r) {
            int v = 0;
            for (int i = int(a.size()) - 1; i >= 0; i --)
                v = (1ll * v * x[l] + a[i]) % NTT::mod;
            ans[l] = v;
            return;
        }
        int mid = (l + r) / 2;
        eval(p * 2, l, mid, rem(a, prod[p * 2]), ans);
        eval(p * 2 + 1, mid + 1, r, rem(a, prod[p * 2 + 1]), ans);
    }

    V < int > eval(const V < int > &a) {
        V < int > ans(n);
        if (n) eval(1, 0, n - 1, rem(a, prod[1]), ans);
        return ans;
    }

    V < int > interp(int p, int l, int r, const V < int > &w) {
        if (l == r) return {w[l]};
        int mid = (l + r) / 2;
        auto a = NTT::mul(interp(p * 2, l, mid, w), prod[p * 2 + 1]);
        auto b = NTT::mul(interp(p * 2 + 1, mid + 1, r, w), prod[p * 2]);
        a.resize(max(a.size(), b.size()));
        for (int i = 0; i < int(b.size()); i ++) {
            a[i] += b[i];
            if (a[i] >= NTT::mod) a[i] -= NTT::mod;
        }
        return a;
    }

    V < int > interp(const V < int > &y) {
        if (!n) return {};
        V < int > d(n), w(n);
        for (int i = 1; i <= n; i ++) d[i - 1] = 1ll * i * prod[1][i] % NTT::mod;
        auto vals = eval(d);
        for (int i = 0; i < n; i ++)
            w[i] = 1ll * y[i] * NTT::power(vals[i], NTT::mod - 2) % NTT::mod;
        auto ans = interp(1, 0, n - 1, w);
        ans.resize(n);
        return ans;
    }
};

/*
Multipoint poly; poly.build(x);
auto y = poly.eval(a); auto f = poly.interp(y);
*/
