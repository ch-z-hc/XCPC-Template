/*
按斜率不增加线，按 x 不减查询最小值，均摊 O(1)。允许相同斜率与查询位置。
差值乘积须放入 __int128，所查询的函数值须放入 ll。
*/

struct CHT {
    __extension__ typedef __int128 i128;
    struct Line {
        ll k, b;
        ll eval(ll x) { return i128(k) * x + b; }
    };
    V < Line > q;
    int head = 0;

    void clear() { q.clear(); head = 0; }

    bool bad(Line a, Line b, Line c) {
        return (i128(b.b) - a.b) * (i128(b.k) - c.k)
            >= (i128(c.b) - b.b) * (i128(a.k) - b.k);
    }

    void add(ll k, ll b) {
        Line c{k, b};
        if (int(q.size()) > head && q.back().k == k) {
            if (q.back().b <= b) return;
            q.pop_back();
        }
        while (int(q.size()) - head >= 2 && bad(q[q.size() - 2], q.back(), c))
            q.pop_back();
        q.push_back(c);
    }

    ll query(ll x) {
        while (head + 1 < int(q.size()) && q[head + 1].eval(x) <= q[head].eval(x))
            head ++;
        return q[head].eval(x);
    }
};

/*
CHT hull;
hull.add(3, 1); hull.add(1, 2);
ll val = hull.query(4);
*/
