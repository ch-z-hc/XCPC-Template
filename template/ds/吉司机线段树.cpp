/*
区间加、取上限或下限，查询区间和与最值。a[1 ~ n]，元素与截断值在 (-2^60, 2^60) 内。
建树 O(n)，q 次操作总时间 O((n + q) log² n)。
*/

struct Beats {
    ll INF = 1ll << 60;
    struct Node {
        ll sum = 0, max1 = -(1ll << 60), max2 = -(1ll << 60);
        ll min1 = 1ll << 60, min2 = 1ll << 60, add = 0;
        int cntmax = 0, cntmin = 0;
    };
    int n = 0;
    V < Node > tr;

    Beats() {}
    Beats(int n_) { init(n_); }
    Beats(const V < ll > &a) { init(a); }

    void pull(int p) {
        auto &u = tr[p], &a = tr[p * 2], &b = tr[p * 2 + 1];
        u.sum = a.sum + b.sum;
        u.max1 = max(a.max1, b.max1);
        u.cntmax = (a.max1 == u.max1 ? a.cntmax : 0) + (b.max1 == u.max1 ? b.cntmax : 0);
        u.max2 = max(a.max1 == u.max1 ? a.max2 : a.max1,
                     b.max1 == u.max1 ? b.max2 : b.max1);
        u.min1 = min(a.min1, b.min1);
        u.cntmin = (a.min1 == u.min1 ? a.cntmin : 0) + (b.min1 == u.min1 ? b.cntmin : 0);
        u.min2 = min(a.min1 == u.min1 ? a.min2 : a.min1,
                     b.min1 == u.min1 ? b.min2 : b.min1);
    }

    void apply_add(int p, int len, ll x) {
        auto &u = tr[p];
        u.sum += x * len;
        u.max1 += x; u.min1 += x; u.add += x;
        if (u.max2 != -INF) u.max2 += x;
        if (u.min2 != INF) u.min2 += x;
    }

    void apply_min(int p, ll x) {
        auto &u = tr[p];
        u.sum += (x - u.max1) * u.cntmax;
        if (u.min1 == u.max1) u.min1 = x;
        else if (u.min2 == u.max1) u.min2 = x;
        u.max1 = x;
    }

    void apply_max(int p, ll x) {
        auto &u = tr[p];
        u.sum += (x - u.min1) * u.cntmin;
        if (u.max1 == u.min1) u.max1 = x;
        else if (u.max2 == u.min1) u.max2 = x;
        u.min1 = x;
    }

    void push(int p, int l, int r) {
        if (l == r) return;
        int mid = (l + r) / 2;
        if (tr[p].add) {
            apply_add(p * 2, mid - l + 1, tr[p].add);
            apply_add(p * 2 + 1, r - mid, tr[p].add);
            tr[p].add = 0;
        }
        for (int v : {p * 2, p * 2 + 1}) {
            if (tr[v].max1 > tr[p].max1) apply_min(v, tr[p].max1);
            if (tr[v].min1 < tr[p].min1) apply_max(v, tr[p].min1);
        }
    }

    void build(int p, int l, int r, const V < ll > &a) {
        if (l == r) {
            tr[p].sum = tr[p].min1 = tr[p].max1 = a[l];
            tr[p].cntmin = tr[p].cntmax = 1;
            return;
        }
        int mid = (l + r) / 2;
        build(p * 2, l, mid, a);
        build(p * 2 + 1, mid + 1, r, a);
        pull(p);
    }

    void init(int n_) {
        V < ll > a(max(0, n_) + 1, 0);
        init(a);
    }

    void init(const V < ll > &a) {
        n = max(0, int(a.size()) - 1);
        tr.assign(n * 4 + 5, {});
        if (n) build(1, 1, n, a);
    }

    void add(int p, int l, int r, int x, int y, ll v) {
        if (x <= l && r <= y) { apply_add(p, r - l + 1, v); return; }
        push(p, l, r);
        int mid = (l + r) / 2;
        if (x <= mid) add(p * 2, l, mid, x, y, v);
        if (y > mid) add(p * 2 + 1, mid + 1, r, x, y, v);
        pull(p);
    }

    void chmin(int p, int l, int r, int x, int y, ll v) {
        if (tr[p].max1 <= v) return;
        if (x <= l && r <= y && tr[p].max2 < v) { apply_min(p, v); return; }
        push(p, l, r);
        int mid = (l + r) / 2;
        if (x <= mid) chmin(p * 2, l, mid, x, y, v);
        if (y > mid) chmin(p * 2 + 1, mid + 1, r, x, y, v);
        pull(p);
    }

    void chmax(int p, int l, int r, int x, int y, ll v) {
        if (tr[p].min1 >= v) return;
        if (x <= l && r <= y && tr[p].min2 > v) { apply_max(p, v); return; }
        push(p, l, r);
        int mid = (l + r) / 2;
        if (x <= mid) chmax(p * 2, l, mid, x, y, v);
        if (y > mid) chmax(p * 2 + 1, mid + 1, r, x, y, v);
        pull(p);
    }

    ll query(int p, int l, int r, int x, int y) {
        if (x <= l && r <= y) return tr[p].sum;
        push(p, l, r);
        int mid = (l + r) / 2;
        ll ans = 0;
        if (x <= mid) ans += query(p * 2, l, mid, x, y);
        if (y > mid) ans += query(p * 2 + 1, mid + 1, r, x, y);
        return ans;
    }

    ll query_min(int p, int l, int r, int x, int y) {
        if (x <= l && r <= y) return tr[p].min1;
        push(p, l, r);
        int mid = (l + r) / 2;
        ll ans = INF;
        if (x <= mid) ans = min(ans, query_min(p * 2, l, mid, x, y));
        if (y > mid) ans = min(ans, query_min(p * 2 + 1, mid + 1, r, x, y));
        return ans;
    }

    ll query_max(int p, int l, int r, int x, int y) {
        if (x <= l && r <= y) return tr[p].max1;
        push(p, l, r);
        int mid = (l + r) / 2;
        ll ans = -INF;
        if (x <= mid) ans = max(ans, query_max(p * 2, l, mid, x, y));
        if (y > mid) ans = max(ans, query_max(p * 2 + 1, mid + 1, r, x, y));
        return ans;
    }

    void add(int l, int r, ll v) { if (n && l <= r) add(1, 1, n, l, r, v); }
    void chmin(int l, int r, ll v) { if (n && l <= r) chmin(1, 1, n, l, r, v); }
    void chmax(int l, int r, ll v) { if (n && l <= r) chmax(1, 1, n, l, r, v); }
    ll query(int l, int r) { return n && l <= r ? query(1, 1, n, l, r) : 0; }
    ll query_min(int l, int r) { return n && l <= r ? query_min(1, 1, n, l, r) : INF; }
    ll query_max(int l, int r) { return n && l <= r ? query_max(1, 1, n, l, r) : -INF; }
};

/*
Beats st({0, 3, 1, 4});
st.add(1, 3, 2); st.chmin(1, 2, 4); st.chmax(2, 3, 5);
ll sum = st.query(1, 3), mn = st.query_min(1, 3), mx = st.query_max(1, 3);
*/
