/*
单谷函数求最小值位置（求单峰最大对 -f(x) 调用即可）；两侧须严格单调，中途无平台。
实数版迭代 times 轮 O(times)；整数版在 [l, r] 上 O(log(r - l))。
*/

typedef long double ld;

template < class F > ld ternary_min(F f, ld l, ld r, int times = 100) {
    for (int i = 0; i < times; i ++) {
        ld d = r / 3 - l / 3, m1 = l + d, m2 = r - d;
        if (f(m1) <= f(m2)) r = m2;
        else l = m1;
    }
    return l + (r / 2 - l / 2);
}

template < class F > ll ternary_min_int(F f, ll l, ll r) {
    while (ull(r) - ull(l) > 2) {
        ll step = (ull(r) - ull(l)) / 3;
        ll m1 = l + step, m2 = r - step;
        if (f(m1) <= f(m2)) r = m2;
        else l = m1;
    }
    ll best = l;
    while (l < r) {
        l ++;
        if (f(l) < f(best)) best = l;
    }
    return best;
}

/*
ld x = ternary_min([](ld t) { return (t - 2) * (t - 2); }, -10, 10);
ll k = ternary_min_int([](ll t) { return (t - 3) * (t - 3); }, -10, 10);
*/
