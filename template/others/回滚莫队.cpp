/*
离线处理 1-based 闭区间查询，适用于按下标加入容易、任意删除难维护的统计量。
每个左端点块内，右端单调扩展，左端临时加入后回滚；同块查询单独统计。
调用前统计状态为空，solve 结束后恢复为空。snapshot() 保存状态，
rollback(t) 恢复到快照 t，保留已记录的答案。qs 每项为 {l, r, 答案下标}。
块长约 n / sqrt(q)，排序 O(q log q)，加入和撤销 O(n sqrt(q) + q) 次。
用文件尾第一段替换 4 个成员声明，示例求区间相同值的最大下标差，值先离散到 1 ~ m。
*/

#include <bits/stdc++.h>

#define V vector
using namespace std;

struct MoRollback {
    struct Query {
        int l, r, id;
    };

    void add(int p);
    int snapshot();
    void rollback(int t);
    void answer(int id);

    void solve(int n, V < Query > qs) {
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
                end = b * B + min(B, n - b * B);
                r = end;
            }
            while (r < q.r) add(++ r);
            int t = snapshot();
            for (int l = min(end, q.r); l >= q.l; -- l) add(l);
            answer(q.id);
            rollback(t);
        }
        rollback(base);
    }
};

/*
struct Change { int x, first, last, best; };
V < int > a, first, last, ans;
V < Change > hist;
int best = 0;
void add(int p) {
    int x = a[p];
    hist.push_back({x, first[x], last[x], best});
    if (! first[x] || p < first[x]) first[x] = p;
    last[x] = max(last[x], p);
    best = max(best, last[x] - first[x]);
}
int snapshot() { return int(hist.size()); }
void rollback(int t) {
    while (int(hist.size()) > t) {
        auto c = hist.back(); hist.pop_back();
        first[c.x] = c.first; last[c.x] = c.last; best = c.best;
    }
}
void answer(int id) { ans[id] = best; }
*/

/*
MoRollback mo; mo.a = a;
mo.first.assign(m + 1, 0); mo.last.assign(m + 1, 0);
mo.ans.resize(qs.size()); mo.solve(n, qs);
*/
