/*
离线求带单点修改的区间第 k 小。a[1 ~ n]，k 从 1 数，操作按发生顺序记录。
整体二分 O((n + q) log(V + 1) log(n + 1))。query 返回 0-based 编号，对应 solve 结果下标。
*/

struct KthOffline {
    struct Event {
        int type, l, r, k, id;
        ll val;
    };

    int n = 0, qcnt = 0;
    V < ll > a, val, res;
    V < Event > log;
    V < int > bit;

    void init(const V < ll > &input) {
        a = input;
        n = max(0, int(a.size()) - 1);
        qcnt = 0;
        log.clear(); val.clear(); res.clear();
        for (int i = 1; i <= n; i ++) {
            log.push_back({0, i, 1, 0, 0, a[i]});
            val.push_back(a[i]);
        }
    }

    void modify(int p, ll x) {
        log.push_back({0, p, -1, 0, 0, a[p]});
        log.push_back({0, p, 1, 0, 0, x});
        a[p] = x;
        val.push_back(x);
    }

    int query(int l, int r, int k) {
        log.push_back({1, l, r, k, qcnt, 0});
        return qcnt ++;
    }

    void add(int p, int x) {
        for (; p <= n; p += p & -p) bit[p] += x;
    }

    int sum(int p) {
        int s = 0;
        for (; p; p -= p & -p) s += bit[p];
        return s;
    }

    void work(V < Event > &ev, int l, int r, int lo, int hi) {
        if (l > r) return;
        if (lo == hi) {
            for (int i = l; i <= r; i ++)
                if (ev[i].type) res[ev[i].id] = val[lo];
            return;
        }
        int mid = (lo + hi) / 2;
        V < Event > ql, qr;
        for (int i = l; i <= r; i ++) {
            auto e = ev[i];
            if (!e.type) {
                if (e.k <= mid) add(e.l, e.r), ql.push_back(e);
                else qr.push_back(e);
            } else {
                int c = sum(e.r) - sum(e.l - 1);
                if (e.k <= c) ql.push_back(e);
                else e.k -= c, qr.push_back(e);
            }
        }
        for (auto &e : ql)
            if (!e.type) add(e.l, -e.r);
        int m = l + int(ql.size());
        copy(ql.begin(), ql.end(), ev.begin() + l);
        copy(qr.begin(), qr.end(), ev.begin() + m);
        work(ev, l, m - 1, lo, mid);
        work(ev, m, r, mid + 1, hi);
    }

    V < ll > solve() {
        res.assign(qcnt, 0);
        if (!qcnt) return res;
        sort(val.begin(), val.end());
        val.erase(unique(val.begin(), val.end()), val.end());
        V < Event > ev = log;
        for (auto &e : ev)
            if (!e.type)
                e.k = int(lower_bound(val.begin(), val.end(), e.val) - val.begin());
        bit.assign(n + 1, 0);
        work(ev, 0, int(ev.size()) - 1, 0, int(val.size()) - 1);
        return res;
    }
};

/*
KthOffline solver; solver.init(a); solver.modify(p, x);
int id = solver.query(l, r, k); auto ans = solver.solve();
*/
