/*
区间仿射变换和区间和，a[1 ~ n]，1 <= mod <= INT_MAX，参数可负。
建树 O(n)，修改与查询 O(log n)。modify(l, r, k, b) 将各项改为 kx + b。
*/

struct AffineSeg {
    int n = 0;
    ll mod = 1;
    V < ll > sum, mul, add;

    ll norm(ll x) {
        x %= mod;
        return x < 0 ? x + mod : x;
    }
    void pull(int p) { sum[p] = (sum[p * 2] + sum[p * 2 + 1]) % mod; }

    void apply(int p, int l, int r, ll a, ll b) {
        sum[p] = (sum[p] * a + (r - l + 1ll) * b) % mod;
        mul[p] = mul[p] * a % mod;
        add[p] = (add[p] * a + b) % mod;
    }

    void push(int p, int l, int r) {
        if (mul[p] == 1 % mod && !add[p]) return;
        int mid = (l + r) / 2;
        apply(p * 2, l, mid, mul[p], add[p]);
        apply(p * 2 + 1, mid + 1, r, mul[p], add[p]);
        mul[p] = 1 % mod; add[p] = 0;
    }

    void build(int p, int l, int r, const V < ll > &a) {
        if (l == r) {
            sum[p] = norm(a[l]);
            return;
        }
        int mid = (l + r) / 2;
        build(p * 2, l, mid, a);
        build(p * 2 + 1, mid + 1, r, a);
        pull(p);
    }

    void init(int n_, ll mod_) {
        mod = mod_;
        n = max(0, n_);
        sum.assign(n * 4 + 5, 0);
        add.assign(n * 4 + 5, 0);
        mul.assign(n * 4 + 5, 1 % mod);
    }

    void init(const V < ll > &a, ll mod_) {
        if (&a == &sum || &a == &mul || &a == &add) return init(V < ll >(a), mod_);
        init(int(a.size()) - 1, mod_);
        if (n) build(1, 1, n, a);
    }

    void modify(int p, int l, int r, int x, int y, ll a, ll b) {
        if (x <= l && r <= y) {
            apply(p, l, r, a, b);
            return;
        }
        push(p, l, r);
        int mid = (l + r) / 2;
        if (x <= mid) modify(p * 2, l, mid, x, y, a, b);
        if (y > mid) modify(p * 2 + 1, mid + 1, r, x, y, a, b);
        pull(p);
    }

    void modify(int l, int r, ll a, ll b) {
        if (n && l <= r) modify(1, 1, n, l, r, norm(a), norm(b));
    }
    void range_add(int l, int r, ll v) { modify(l, r, 1, v); }
    void range_mul(int l, int r, ll v) { modify(l, r, v, 0); }
    void assign(int l, int r, ll v) { modify(l, r, 0, v); }

    ll query(int p, int l, int r, int x, int y) {
        if (x <= l && r <= y) return sum[p];
        push(p, l, r);
        int mid = (l + r) / 2;
        ll ans = 0;
        if (x <= mid) ans += query(p * 2, l, mid, x, y);
        if (y > mid) ans += query(p * 2 + 1, mid + 1, r, x, y);
        return ans % mod;
    }

    ll query(int l, int r) { return n && l <= r ? query(1, 1, n, l, r) : 0; }
};

/*
AffineSeg st; st.init({0, 2, 3}, 17);
st.modify(1, 2, 2, 1); st.range_add(1, 2, 3); st.range_mul(1, 2, 4); st.assign(1, 1, 5);
ll sum = st.query(1, 2);
*/
