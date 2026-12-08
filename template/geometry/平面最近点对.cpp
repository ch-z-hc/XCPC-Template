/*
依赖「点与向量」（只需 P 与 db）。平面最近点对 O(n log n)，允许重复点。
build 返回原数组下标，d2 为距离平方；少于两点时下标为 {-1, -1}，d2 为正无穷。
*/

struct ClosestPair {
    struct Node {
        P p;
        int id;
    };
    V < Node > a, tmp;
    pii ids = {-1, -1};
    db d2 = 0;

    void update(Node u, Node v) {
        db d = (u.p - v.p).abs2();
        if (d < d2 || ids.fi < 0) d2 = d, ids = {u.id, v.id};
    }

    void dfs(int l, int r) {
        if (r - l <= 3) {
            for (int i = l; i < r; i ++)
                for (int j = i + 1; j < r; j ++) update(a[i], a[j]);
            sort(a.begin() + l, a.begin() + r, [](Node u, Node v) { return u.p.y < v.p.y; });
            return;
        }
        int mid = (l + r) / 2;
        db x = a[mid].p.x;
        dfs(l, mid); dfs(mid, r);
        merge(a.begin() + l, a.begin() + mid, a.begin() + mid, a.begin() + r,
              tmp.begin() + l, [](Node u, Node v) { return u.p.y < v.p.y; });
        copy(tmp.begin() + l, tmp.begin() + r, a.begin() + l);
        int cnt = 0;
        for (int i = l; i < r; i ++)
            if ((a[i].p.x - x) * (a[i].p.x - x) < d2) {
                for (int j = cnt - 1; j >= 0; j --) {
                    db y = a[i].p.y - tmp[l + j].p.y;
                    if (y * y >= d2) break;
                    update(a[i], tmp[l + j]);
                }
                tmp[l + cnt ++] = a[i];
            }
    }

    pii build(const V < P > &points) {
        int n = int(points.size());
        a.clear(); tmp.resize(n);
        for (int i = 0; i < n; i ++) a.push_back({points[i], i});
        sort(a.begin(), a.end(), [](Node u, Node v) { return u.p.x < v.p.x; });
        d2 = numeric_limits < db >::infinity(); ids = {-1, -1};
        if (n >= 2) dfs(0, n);
        return ids;
    }
};

/*
ClosestPair cp; auto [i, j] = cp.build(points); db dist2 = cp.d2;
*/
