/*
离线离散化二维树状数组：单点加、闭矩形求和。build 传入所有可能修改的点，查询边界任意。
建树 O(n log² n)，修改与查询 O(log² n)。
*/

struct Fenwick2D {
    V < ll > xs;
    V < V < ll > > ys, tr;

    void build(const V < pair < ll, ll > > &points) {
        xs.clear();
        for (auto &p : points) xs.push_back(p.fi);
        sort(xs.begin(), xs.end());
        xs.erase(unique(xs.begin(), xs.end()), xs.end());
        int n = int(xs.size());
        ys.assign(n + 1, {}); tr.assign(n + 1, {});
        for (auto [x, y] : points) {
            int p = int(lower_bound(xs.begin(), xs.end(), x) - xs.begin()) + 1;
            for (int i = p; i <= n; i += i & -i) ys[i].push_back(y);
        }
        for (int i = 1; i <= n; i ++) {
            sort(ys[i].begin(), ys[i].end());
            ys[i].erase(unique(ys[i].begin(), ys[i].end()), ys[i].end());
            tr[i].assign(ys[i].size() + 1, 0);
        }
    }

    void add(ll x, ll y, ll v) {
        int p = int(lower_bound(xs.begin(), xs.end(), x) - xs.begin()) + 1;
        for (int i = p; i <= int(xs.size()); i += i & -i) {
            int q = int(lower_bound(ys[i].begin(), ys[i].end(), y) - ys[i].begin()) + 1;
            for (int j = q; j < int(tr[i].size()); j += j & -j) tr[i][j] += v;
        }
    }

    ll prefix(ll x, ll y) {
        int p = int(upper_bound(xs.begin(), xs.end(), x) - xs.begin());
        ll ans = 0;
        for (int i = p; i; i -= i & -i) {
            int q = int(upper_bound(ys[i].begin(), ys[i].end(), y) - ys[i].begin());
            for (int j = q; j; j -= j & -j) ans += tr[i][j];
        }
        return ans;
    }

    ll query(ll x1, ll y1, ll x2, ll y2) {
        if (x1 > x2 || y1 > y2) return 0;
        ll ans = prefix(x2, y2);
        if (x1 > LLONG_MIN) ans -= prefix(x1 - 1, y2);
        if (y1 > LLONG_MIN) ans -= prefix(x2, y1 - 1);
        if (x1 > LLONG_MIN && y1 > LLONG_MIN) ans += prefix(x1 - 1, y1 - 1);
        return ans;
    }
};

/*
Fenwick2D bit; bit.build({{1, 2}, {3, 4}}); bit.add(1, 2, 5);
ll pre = bit.prefix(3, 4), sum = bit.query(1, 2, 3, 4);
*/
