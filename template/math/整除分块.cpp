/*
整除分块：在 [1, h] 枚举所有商同时不变的极大闭区间 [l, r]，支持多维与向上/向下取整。
单维向下取整常用手写：for (ll l = 1, r; l <= n; l = r + 1) r = n / (n / l);
k 个分子、B 个块耗时 O(kB)，额外空间 O(1)。
*/

template < class F >
void div_blocks(const V < ll > &nums, ll h, bool up, F visit) {
    for (ll l = 1; l <= h;) {
        ll r = h;
        for (ll n : nums) {
            ll x = n - (up && n > 0);
            if (x >= l) r = min(r, x / (x / l));
        }
        visit(l, r);
        if (r == h) break;
        l = r + 1;
    }
}

/*
ll sum = 0;
div_blocks({n}, n, 0, [&](ll l, ll r) { sum += (r - l + 1) * (n / l); });
div_blocks({30, 50}, 100, 1, [&](ll l, ll r) { cout << l << ' ' << r << '\n'; });
*/
