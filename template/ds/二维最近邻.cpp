/*
静态点集的最近邻和闭矩形计数，节点 1-based、空节点 0。点按输入顺序从 0 编号，坐标绝对值 <= 10^9。
建树期望 O(n log n)，查询最坏 O(n)。nearest 返回 {距离平方, 点编号}，无候选返回 {LLONG_MAX, -1}。
*/

struct KDTree {
    struct Node {
        ll x = 0, y = 0, lx = 0, ly = 0, rx = 0, ry = 0;
        int id = 0, ls = 0, rs = 0, siz = 0;
    };
    V < Node > tr;
    int root = 0;

    int build(int l, int r, int dep) {
        if (l > r) return 0;
        int mid = (l + r) / 2;
        nth_element(tr.begin() + l, tr.begin() + mid, tr.begin() + r + 1,
            [&](const Node &a, const Node &b) {
                if (dep & 1) {
                    if (a.y != b.y) return a.y < b.y;
                    if (a.x != b.x) return a.x < b.x;
                } else {
                    if (a.x != b.x) return a.x < b.x;
                    if (a.y != b.y) return a.y < b.y;
                }
                return a.id < b.id;
            });
        tr[mid].ls = build(l, mid - 1, dep + 1);
        tr[mid].rs = build(mid + 1, r, dep + 1);
        Node &u = tr[mid];
        u.lx = u.rx = u.x; u.ly = u.ry = u.y;
        u.siz = 1;
        for (int v : {u.ls, u.rs})
            if (v) {
                u.lx = min(u.lx, tr[v].lx); u.rx = max(u.rx, tr[v].rx);
                u.ly = min(u.ly, tr[v].ly); u.ry = max(u.ry, tr[v].ry);
                u.siz += tr[v].siz;
            }
        return mid;
    }

    void build(const V < pair < ll, ll > > &ps) {
        int n = int(ps.size());
        tr.assign(n + 1, {});
        for (int i = 1; i <= n; i ++) {
            tr[i].x = ps[i - 1].fi; tr[i].y = ps[i - 1].se;
            tr[i].id = i - 1;
        }
        root = build(1, n, 0);
    }

    ll dist(int u, ll x, ll y) {
        ll dx = x - clamp(x, tr[u].lx, tr[u].rx);
        ll dy = y - clamp(y, tr[u].ly, tr[u].ry);
        return dx * dx + dy * dy;
    }

    void search(int u, ll x, ll y, int exclude, pair < ll, int > &ans) {
        if (!u) return;
        auto &p = tr[u];
        ll dx = x - p.x, dy = y - p.y;
        if (p.id != exclude) ans = min(ans, pair{dx * dx + dy * dy, p.id});
        int a = p.ls, b = p.rs;
        ll d1 = a ? dist(a, x, y) : LLONG_MAX;
        ll d2 = b ? dist(b, x, y) : LLONG_MAX;
        if (d1 > d2) swap(a, b), swap(d1, d2);
        if (a && d1 <= ans.fi) search(a, x, y, exclude, ans);
        if (b && d2 <= ans.fi) search(b, x, y, exclude, ans);
    }

    pair < ll, int > nearest(ll x, ll y, int exclude = -1) {
        pair < ll, int > ans = {LLONG_MAX, INT_MAX};
        search(root, x, y, exclude, ans);
        if (ans.se == INT_MAX) ans.se = -1;
        return ans;
    }

    int query(int u, ll lx, ll ly, ll rx, ll ry) {
        if (!u) return 0;
        auto &p = tr[u];
        if (p.rx < lx || rx < p.lx || p.ry < ly || ry < p.ly) return 0;
        if (lx <= p.lx && p.rx <= rx && ly <= p.ly && p.ry <= ry) return p.siz;
        int ans = lx <= p.x && p.x <= rx && ly <= p.y && p.y <= ry;
        return ans + query(p.ls, lx, ly, rx, ry) + query(p.rs, lx, ly, rx, ry);
    }

    int query(ll lx, ll ly, ll rx, ll ry) {
        if (lx > rx || ly > ry) return 0;
        return query(root, lx, ly, rx, ry);
    }
};

/*
KDTree kd; kd.build({{0, 0}, {2, 1}});
auto [d2, id] = kd.nearest(0, 0, 0);
int cnt = kd.query(0, 0, 1, 1);
*/
