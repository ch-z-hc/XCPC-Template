/*
离线处理单点修改与 1-based 闭区间查询，增删回调传元素值（离散化须包含修改值）。
块长 B 约为 n^(2/3)，排序 O(q log q)，移动 O(qB + n²/B + un²/B²) 次。
*/

struct MoModify {
    struct Change {
        int p, before, after;
    };
    struct Query {
        int l, r, t, id;
    };
    int n = 0;
    V < int > initial, current;
    V < Change > changes;
    V < Query > qs;

    void init(const V < int > &a) {
        initial = current = a;
        n = max(0, int(a.size()) - 1);
        changes.clear(); qs.clear();
    }
    void modify(int p, int x) {
        changes.push_back({p, current[p], x});
        current[p] = x;
    }
    int query(int l, int r) {
        int id = int(qs.size());
        qs.push_back({l, r, int(changes.size()), id});
        return id;
    }
    template < class A, class D, class Q >
    void solve(A add, D del, Q answer) {
        if (qs.empty()) return;
        int B = max(1, int(pow(max(1, n), 2.0 / 3)));
        auto queries = qs;
        sort(queries.begin(), queries.end(), [&](Query a, Query b) {
            int la = (a.l - 1) / B, lb = (b.l - 1) / B;
            if (la != lb) return la < lb;
            int ra = (a.r - 1) / B, rb = (b.r - 1) / B;
            if (ra != rb) return (la & 1) ? ra > rb : ra < rb;
            return (ra & 1) ? a.t > b.t : a.t < b.t;
        });
        V < int > a = initial;
        int l = 1, r = 0, t = 0;
        auto apply = [&](int id, bool forward) {
            auto c = changes[id];
            if (l <= c.p && c.p <= r) del(a[c.p]);
            a[c.p] = forward ? c.after : c.before;
            if (l <= c.p && c.p <= r) add(a[c.p]);
        };
        for (auto q : queries) {
            while (t < q.t) apply(t ++, true);
            while (t > q.t) apply(-- t, false);
            while (l > q.l) add(a[-- l]);
            while (r < q.r) add(a[++ r]);
            while (l < q.l) del(a[l ++]);
            while (r > q.r) del(a[r --]);
            answer(q.id);
        }
    }
};

/*
MoModify mo; mo.init(a); mo.modify(p, x); int id = mo.query(l, r);
V < int > cnt(m + 1), ans(mo.qs.size()); int kinds = 0;
mo.solve(
    [&](int x) { if (cnt[x] ++ == 0) kinds ++; },
    [&](int x) { if (-- cnt[x] == 0) kinds --; },
    [&](int id) { ans[id] = kinds; });
*/
