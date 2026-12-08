/*
注意：使用半开区间 [l, r)！维护整数区间并，查询覆盖与从 x 起的 mex（LLONG_MAX 始终未覆盖）。
现有 m 段、一次修改涉及 k 段时，修改 O((k + 1) log m)，查询 O(log m)。闭区间 [l, r] 请传 (l, r + 1)。
*/

struct IntervalSet {
    set < pair < ll, ll > > s;

    void clear() { s.clear(); }

    void insert(ll l, ll r) {
        if (l >= r) return;
        auto it = s.lower_bound({l, LLONG_MIN});
        if (it != s.begin() && prev(it)->se >= l) it --;
        while (it != s.end() && it->fi <= r) {
            l = min(l, it->fi); r = max(r, it->se);
            it = s.erase(it);
        }
        s.insert({l, r});
    }

    void erase(ll l, ll r) {
        if (l >= r) return;
        auto it = s.lower_bound({l, LLONG_MIN});
        if (it != s.begin() && prev(it)->se > l) it --;
        while (it != s.end() && it->fi < r) {
            auto [a, b] = *it;
            it = s.erase(it);
            if (a < l) s.insert({a, l});
            if (b > r) { s.insert({r, b}); break; }
        }
    }

    bool contains(ll x) {
        auto it = s.upper_bound({x, LLONG_MAX});
        return it != s.begin() && x < prev(it)->se;
    }

    ll mex(ll x = 0) {
        auto it = s.upper_bound({x, LLONG_MAX});
        if (it != s.begin() && x < prev(it)->se) return prev(it)->se;
        return x;
    }
};

/*
IntervalSet seg;
seg.insert(1, 4); seg.erase(2, 3);
bool covered = seg.contains(1); ll x = seg.mex(1);
*/
