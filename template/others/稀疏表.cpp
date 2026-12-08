/*
静态区间幂等结合运算，数组与闭区间均 1-based。默认查最大值，改 op 即可切换 min / gcd / 下标 RMQ。
建表 O(n log n)，查询 O(1)。
*/

struct ST {
    V < V < ll > > st;

    ST() {}
    ST(const V < ll > &a) { build(a); }

    ll op(ll x, ll y) { return max(x, y); }

    void build(const V < ll > &a) {
        int n = int(a.size()) - 1;
        int lg = n > 0 ? __lg(n) + 1 : 1;
        st.assign(lg, V < ll >(n + 1));
        st[0] = a;
        for (int k = 1; k < lg; k ++) {
            int half = 1 << (k - 1);
            for (int i = 1; i + 2 * half - 1 <= n; i ++)
                st[k][i] = op(st[k - 1][i], st[k - 1][i + half]);
        }
    }

    ll query(int l, int r) {
        if (l > r) swap(l, r);
        int k = __lg(r - l + 1);
        return op(st[k][l], st[k][r - (1 << k) + 1]);
    }
};

/*
ST st(a);
ll ans = st.query(l, r);
*/
