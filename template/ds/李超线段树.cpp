/*
动态开点李超线段树，在整数值域 [L, R] 维护一次函数 y = kx + b 的最大值（求最小取反即可）。
插直线、单点查询 O(log X)，插线段 O(log² X)，支持大值域（如 [-10^9, 10^9]）。
无覆盖或查询点在值域外时返回 LLONG_MIN。R - L、kx 与 kx + b 均须放入 ll。
*/

struct LiChao {
    struct Line {
        ll k = 0, b = LLONG_MIN;
        ll eval(ll x) { return k * x + b; }
    };
    struct Node {
        int ls = 0, rs = 0;
        Line s;
    };

    ll L = 1, R = 0;
    int root = 0;
    deque < Node > tr;

    LiChao(ll r = 0) { init(1, r); }
    LiChao(ll l, ll r) { init(l, r); }

    void init(ll r) { init(1, r); }
    void init(ll l, ll r) {
        L = l; R = r; root = 0;
        tr.assign(1, {});
    }

    int node(Line s) {
        tr.push_back({0, 0, s});
        return int(tr.size()) - 1;
    }

    void insert(int &p, ll l, ll r, Line s) {
        if (!p) { p = node(s); return; }
        ll mid = l + (r - l) / 2;
        if (s.eval(mid) > tr[p].s.eval(mid)) swap(tr[p].s, s);
        if (l == r) return;
        if (s.eval(l) > tr[p].s.eval(l)) insert(tr[p].ls, l, mid, s);
        else if (s.eval(r) > tr[p].s.eval(r)) insert(tr[p].rs, mid + 1, r, s);
    }

    void modify(int &p, ll l, ll r, ll ql, ll qr, Line s) {
        if (ql <= l && r <= qr) { insert(p, l, r, s); return; }
        if (!p) p = node({0, LLONG_MIN});
        ll mid = l + (r - l) / 2;
        if (ql <= mid) modify(tr[p].ls, l, mid, ql, qr, s);
        if (qr > mid) modify(tr[p].rs, mid + 1, r, ql, qr, s);
    }

    void add_line(ll k, ll b) {
        if (L <= R) insert(root, L, R, {k, b});
    }

    void add_seg(ll l, ll r, ll k, ll b) {
        l = max(l, L); r = min(r, R);
        if (l <= r) modify(root, L, R, l, r, {k, b});
    }

    ll query(ll x) {
        if (x < L || x > R) return LLONG_MIN;
        int p = root;
        ll l = L, r = R, ans = LLONG_MIN;
        while (p) {
            ans = max(ans, tr[p].s.eval(x));
            if (l == r) break;
            ll mid = l + (r - l) / 2;
            if (x <= mid) p = tr[p].ls, r = mid;
            else p = tr[p].rs, l = mid + 1;
        }
        return ans;
    }
};

/*
LiChao tr(-1000000000, 1000000000);
tr.add_line(3, -2);
tr.add_seg(1, 5, -1, 10);
ll y = tr.query(2);
*/
