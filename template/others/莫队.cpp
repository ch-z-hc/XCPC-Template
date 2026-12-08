/*
离线处理 1-based 闭区间查询，增删回调传数组下标。块长约 n / sqrt(q)。
排序 O(q log q)，指针移动 O(n sqrt(q) + q) 次。qs 每项为 {l, r, 答案下标}。
*/

struct Mo {
    struct Query {
        int l, r, id;
    };

    template < class A, class D, class Q >
    void solve(int n, V < Query > qs, A add, D del, Q answer) {
        if (qs.empty()) return;
        int B = max(1, int(n / sqrt(double(qs.size()))));
        sort(qs.begin(), qs.end(), [&](Query a, Query b) {
            int ba = (a.l - 1) / B, bb = (b.l - 1) / B;
            if (ba != bb) return ba < bb;
            return (ba & 1) ? a.r > b.r : a.r < b.r;
        });
        int l = 1, r = 0;
        for (auto q : qs) {
            while (l > q.l) add(-- l);
            while (r < q.r) add(++ r);
            while (l < q.l) del(l ++);
            while (r > q.r) del(r --);
            answer(q.id);
        }
    }
};

/*
V < int > cnt(m + 1), ans(qs.size()); int kinds = 0;
Mo mo;
mo.solve(n, qs,
    [&](int p) { if (cnt[a[p]] ++ == 0) kinds ++; },
    [&](int p) { if (-- cnt[a[p]] == 0) kinds --; },
    [&](int id) { ans[id] = kinds; });
*/
