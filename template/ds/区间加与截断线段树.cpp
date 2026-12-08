/*
区间加、取上限 chmin、取下限 chmax，查询区间最小值和最大值。a[1 ~ n]，1-based 闭区间。
modify(l, r, d, lo, hi) 将各项改为 clamp(x + d, lo, hi)，lo <= hi。
建树 O(n)，修改与查询 O(log n)。空区间查询返回 {LLONG_MAX, LLONG_MIN}。
*/

struct ClampSeg {
    struct Node {
        ll mn = 0, mx = 0, add = 0;
    };
    int n = 0;
    V < Node > tr;

    ClampSeg() {}
    ClampSeg(int n_) { init(n_); }
    ClampSeg(const V < ll > &a) { init(a); }

    void pull(int p) {
        tr[p].mn = min(tr[p * 2].mn, tr[p * 2 + 1].mn);
        tr[p].mx = max(tr[p * 2].mx, tr[p * 2 + 1].mx);
    }

    ll shift(ll x, ll d, ll lo, ll hi) {
        if (d > 0 && x > LLONG_MAX - d) return hi;
        if (d < 0 && x < LLONG_MIN - d) return lo;
        return clamp(x + d, lo, hi);
    }

    void apply(int p, ll d, ll lo, ll hi) {
        auto &u = tr[p];
        if (lo == hi) u.mn = u.mx = lo;
        else {
            u.mn = shift(u.mn, d, lo, hi);
            u.mx = shift(u.mx, d, lo, hi);
        }
        u.add = u.mn == u.mx ? 0 : u.add + d;
    }

    void push(int p) {
        auto &u = tr[p];
        apply(p * 2, u.add, u.mn, u.mx);
        apply(p * 2 + 1, u.add, u.mn, u.mx);
        u.add = 0;
    }

    void build(int p, int l, int r, const V < ll > &a) {
        if (l == r) {
            tr[p].mn = tr[p].mx = a[l];
            return;
        }
        int mid = (l + r) / 2;
        build(p * 2, l, mid, a);
        build(p * 2 + 1, mid + 1, r, a);
        pull(p);
    }

    void init(int n_) {
        n = max(0, n_);
        tr.assign(n * 4 + 5, {});
    }

    void init(const V < ll > &a) {
        init(int(a.size()) - 1);
        if (n) build(1, 1, n, a);
    }

    void modify(int p, int l, int r, int x, int y, ll d, ll lo, ll hi) {
        if (x <= l && r <= y) {
            apply(p, d, lo, hi);
            return;
        }
        push(p);
        int mid = (l + r) / 2;
        if (x <= mid) modify(p * 2, l, mid, x, y, d, lo, hi);
        if (y > mid) modify(p * 2 + 1, mid + 1, r, x, y, d, lo, hi);
        pull(p);
    }

    pair < ll, ll > query(int p, int l, int r, int x, int y) {
        if (x <= l && r <= y) return {tr[p].mn, tr[p].mx};
        push(p);
        int mid = (l + r) / 2;
        if (y <= mid) return query(p * 2, l, mid, x, y);
        if (x > mid) return query(p * 2 + 1, mid + 1, r, x, y);
        auto a = query(p * 2, l, mid, x, y);
        auto b = query(p * 2 + 1, mid + 1, r, x, y);
        return {min(a.fi, b.fi), max(a.se, b.se)};
    }

    void modify(int l, int r, ll d, ll lo, ll hi) {
        if (n && l <= r) modify(1, 1, n, l, r, d, lo, hi);
    }
    void add(int l, int r, ll d) { modify(l, r, d, LLONG_MIN, LLONG_MAX); }
    void chmin(int l, int r, ll hi) { modify(l, r, 0, LLONG_MIN, hi); }
    void chmax(int l, int r, ll lo) { modify(l, r, 0, lo, LLONG_MAX); }

    pair < ll, ll > query(int l, int r) {
        if (!n || l > r) return {LLONG_MAX, LLONG_MIN};
        return query(1, 1, n, l, r);
    }
};

/*
ClampSeg st({0, 3, 1, 4});
st.add(1, 3, 2); st.chmin(1, 2, 4); st.chmax(2, 3, 5);
auto [low, high] = st.query(1, 3);
*/
