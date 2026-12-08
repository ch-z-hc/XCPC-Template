/*
CDQ 分治三维偏序，输入 0-based（a[0 ~ n - 1]），O(n log² n)。
统计每个点以外三个坐标均不大于它的点数，重合点互相计数，结果按输入顺序。
*/

V < ll > dominance(const V < array < ll, 3 > > &a) {
    struct Node {
        ll x, y, z;
        int cnt, id, zp;
        ll ans;
    };
    int n = int(a.size());
    V < int > ord(n), bel(n);
    iota(ord.begin(), ord.end(), 0);
    sort(ord.begin(), ord.end(), [&](int u, int v) { return a[u] < a[v]; });
    V < Node > b;
    V < ll > val;
    for (int i : ord) {
        if (b.empty() || b.back().x != a[i][0] || b.back().y != a[i][1] || b.back().z != a[i][2])
            b.push_back({a[i][0], a[i][1], a[i][2], 0, int(b.size()), 0, 0});
        b.back().cnt ++;
        bel[i] = b.back().id;
        val.push_back(a[i][2]);
    }
    sort(val.begin(), val.end());
    val.erase(unique(val.begin(), val.end()), val.end());
    for (auto &e : b)
        e.zp = int(lower_bound(val.begin(), val.end(), e.z) - val.begin()) + 1;
    V < int > bit(val.size() + 1);
    auto add = [&](int p, int x) {
        for (; p < int(bit.size()); p += p & -p) bit[p] += x;
    };
    auto sum = [&](int p) {
        int s = 0;
        for (; p; p -= p & -p) s += bit[p];
        return s;
    };
    V < Node > tmp(b.size());
    auto cdq = [&](auto &&self, int l, int r) -> void {
        if (l >= r) return;
        int mid = (l + r) / 2;
        self(self, l, mid);
        self(self, mid + 1, r);
        int i = l, j = mid + 1, k = l;
        while (j <= r) {
            while (i <= mid && b[i].y <= b[j].y) {
                add(b[i].zp, b[i].cnt);
                tmp[k ++] = b[i ++];
            }
            b[j].ans += sum(b[j].zp);
            tmp[k ++] = b[j ++];
        }
        for (int p = l; p < i; p ++) add(b[p].zp, -b[p].cnt);
        while (i <= mid) tmp[k ++] = b[i ++];
        for (int p = l; p <= r; p ++) b[p] = tmp[p];
    };
    cdq(cdq, 0, int(b.size()) - 1);
    V < ll > ans(n), cnt(b.size());
    for (auto &e : b) cnt[e.id] = e.ans + e.cnt - 1;
    for (int i = 0; i < n; i ++) ans[i] = cnt[bel[i]];
    return ans;
}

// auto cnt = dominance(points);
