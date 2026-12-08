/*
依赖「二维凸包最大点积查询」。分块维护动态整点集，主要面向最大点积查询（不适合高频在线 contains）。
设 Q 为累计插入次数、块长 B（按 sqrt(Q) 调优）：增删均摊 O(B log B)，点积 O((Q/B) log B)，
contains / snapshot 为 O(Q log Q)。erase 按 add 返回编号删除。
*/

struct DynamicHull {
    typedef HullQuery::P P;
    int B;
    V < P > p;
    V < int > op;
    V < HullQuery > tr;

    DynamicHull(int b = 700) { init(b); }

    void init(int b = 700) {
        B = b;
        p.clear(); op.clear();
        tr.clear();
    }

    void rebuild(int k) {
        V < P > a;
        int l = k * B, r = min(int(p.size()), l + B);
        for (int i = l; i < r; i ++)
            if (op[i]) a.push_back(p[i]);
        tr[k].build(a);
    }

    int add(P q) {
        int id = int(p.size()), k = id / B;
        p.push_back(q);
        op.push_back(1);
        if (k == int(tr.size())) tr.push_back({});
        rebuild(k);
        return id;
    }

    bool erase(int id) {
        if (id < 0 || id >= int(p.size()) || !op[id]) return 0;
        op[id] = 0;
        rebuild(id / B);
        return 1;
    }

    bool query(ll a, ll b, ll &ans) {
        bool ok = 0;
        for (auto &t : tr) {
            ll v;
            if (!t.query(a, b, v)) continue;
            if (!ok || v > ans) ans = v;
            ok = 1;
        }
        return ok;
    }

    HullQuery snapshot() {
        V < P > a;
        for (auto &t : tr) a.insert(a.end(), t.h.begin(), t.h.end());
        HullQuery hull;
        hull.build(a);
        return hull;
    }

    int contains(P q) {
        HullQuery hull = snapshot();
        return hull.contains(q);
    }
};

/*
DynamicHull hull; hull.init(32);
int id = hull.add({2, 3}); hull.add({-1, 4});
ll ans; if (hull.query(1, 1, ans)) cout << ans;
int state = hull.contains({2, 3});
auto now = hull.snapshot();
bool ok = hull.erase(id);
*/
