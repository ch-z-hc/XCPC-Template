/*
离线处理 1-based 闭区间查询，适用于只加不删（支持回滚）的统计量，增删回调传下标。
snapshot() 返回当前状态快照，rollback(t) 撤销到快照 t 并保留答案。
块长约 n / sqrt(q)，排序 O(q log q)，加入与撤销 O(n sqrt(q) + q) 次。
*/

struct MoRollback {
    struct Query {
        int l, r, id;
    };

    template < class A, class S, class R, class Q >
    void solve(int n, V < Query > qs, A add, S snapshot, R rollback, Q answer) {
        if (qs.empty()) return;
        int B = max(1, int(n / sqrt(double(qs.size()))));
        sort(qs.begin(), qs.end(), [&](Query a, Query b) {
            int ba = (a.l - 1) / B, bb = (b.l - 1) / B;
            if (ba != bb) return ba < bb;
            return a.r < b.r;
        });
        int block = -1, end = 0, r = 0, base = snapshot();
        for (auto q : qs) {
            int b = (q.l - 1) / B;
            if (block != b) {
                rollback(base);
                block = b;
                end = min(n, (b + 1) * B);
                r = end;
            }
            while (r < q.r) add(++ r);
            int t = snapshot();
            for (int l = min(end, q.r); l >= q.l; l --) add(l);
            answer(q.id);
            rollback(t);
        }
        rollback(base);
    }
};

/*
struct Change { int x, first, last, best; };
V < int > first(m + 1), last(m + 1), ans(qs.size());
V < Change > hist; int best = 0;
MoRollback mo;
mo.solve(n, qs,
    [&](int p) {
        int x = a[p];
        hist.push_back({x, first[x], last[x], best});
        if (!first[x] || p < first[x]) first[x] = p;
        last[x] = max(last[x], p);
        best = max(best, last[x] - first[x]);
    },
    [&]() { return int(hist.size()); },
    [&](int t) {
        while (int(hist.size()) > t) {
            auto c = hist.back(); hist.pop_back();
            first[c.x] = c.first; last[c.x] = c.last; best = c.best;
        }
    },
    [&](int id) { ans[id] = best; });
*/
