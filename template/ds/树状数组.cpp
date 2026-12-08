// 下标从 1 开始，add 位置须在 [1, n] 内。kth 要求各项非负且 k > 0，无解返回 -1。

struct Fenwick {
    int n = 0;
    V < ll > tr;

    Fenwick(int n_ = 0) { init(n_); }
    Fenwick(const V < ll > &a) { init(a); }

    void init(int n_) {
        n = max(0, n_);
        tr.assign(n + 1, 0);
    }

    void init(const V < ll > &a) {
        tr = a;
        n = max(0, int(tr.size()) - 1);
        for (ll i = 1; i <= n; i ++) {
            ll p = i + (i & -i);
            if (p <= n) tr[p] += tr[i];
        }
    }

    void add(int x, ll v) {
        for (ll i = x; i <= n; i += i & -i) tr[i] += v;
    }

    ll query(int x) {
        ll ans = 0;
        for (int i = min(x, n); i > 0; i -= i & -i) ans += tr[i];
        return ans;
    }

    ll query(int l, int r) { return l <= r ? query(r) - query(l - 1) : 0; }

    int kth(ll k) {
        if (k <= 0) return -1;
        int pos = 0;
        for (int bit = 1 << __lg(max(1, n)); bit; bit >>= 1)
            if (pos + bit <= n && tr[pos + bit] < k)
                pos += bit, k -= tr[pos];
        return pos < n ? pos + 1 : -1;
    }
};

/*
Fenwick bit({0, 3, 1, 4});
bit.add(2, 5);
ll pre = bit.query(2), sum = bit.query(2, 3);
int pos = bit.kth(4);
*/
