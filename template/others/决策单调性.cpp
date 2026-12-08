/*
决策单调性求最小值，1-based 闭区间 cost(l, r) 为 O(1) 时均 O(n log n)。
dc_dp：分层 DP，要求最左最优决策单调不减，不可达填 inf。
binary_stack_dp：顺序递推 f[i] = min_{0 <= j < i}(f[j] + cost(j + 1, i))。
要求满足四边形不等式（较晚决策一旦严格占优此后始终占优）。
*/

template < class Cost >
V < ll > dc_dp(const V < ll > &prev, Cost cost, ll inf = (1ll << 62)) {
    int n = int(prev.size()) - 1;
    V < ll > cur(n + 1, inf);
    auto solve = [&](auto &&self, int l, int r, int lo, int hi) -> void {
        if (l > r) return;
        int mid = (l + r) / 2, best = lo;
        for (int j = lo; j <= min(hi, mid - 1); j ++)
            if (prev[j] < inf) {
                ll val = prev[j] + cost(j + 1, mid);
                if (val < cur[mid]) cur[mid] = val, best = j;
            }
        self(self, l, mid - 1, lo, best);
        self(self, mid + 1, r, best, hi);
    };
    solve(solve, 1, n, 0, n - 1);
    return cur;
}

template < class Cost >
V < ll > binary_stack_dp(int n, Cost cost, ll base = 0) {
    V < ll > f(n + 1);
    f[0] = base;
    deque < pii > q;
    q.push_back({0, 1});
    auto val = [&](int j, int i) { return f[j] + cost(j + 1, i); };
    for (int i = 1; i <= n; i ++) {
        while (q.size() > 1 && q[1].se <= i) q.pop_front();
        f[i] = val(q.front().fi, i);
        if (i == n) break;
        while (!q.empty()) {
            int l = max(i + 1, q.back().se);
            if (val(i, l) >= val(q.back().fi, l)) break;
            q.pop_back();
        }
        if (q.empty()) {
            q.push_back({i, i + 1});
        } else {
            int j = q.back().fi;
            if (val(i, n) >= val(j, n)) continue;
            int l = max(i + 1, q.back().se), r = n;
            while (l < r) {
                int mid = (l + r) / 2;
                if (val(i, mid) < val(j, mid)) r = mid;
                else l = mid + 1;
            }
            q.push_back({i, l});
        }
    }
    return f;
}

/*
auto cost = [&](int l, int r) { ll s = sum[r] - sum[l - 1]; return s * s; };
V < ll > prev(n + 1, 1ll << 62); prev[0] = 0;
for (int t = 1; t <= k; t ++) prev = dc_dp(prev, cost);
auto f = binary_stack_dp(n, cost);
*/
