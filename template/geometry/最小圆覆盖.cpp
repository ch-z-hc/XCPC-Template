/*
依赖「点与向量」及「圆」的 Circle / diameter_circle / circumcircle。
随机增量最小覆盖圆，期望 O(n)。允许重复点和共线点，空集返回圆心原点半径 0。
*/

Circle min_circle(V < P > a) {
    static mt19937 rng(712367821);
    shuffle(a.begin(), a.end(), rng);
    Circle ans{{0, 0}, 0};
    for (int i = 0; i < int(a.size()); i ++)
        if (!ans.contains(a[i])) {
            ans = {a[i], 0};
            for (int j = 0; j < i; j ++)
                if (!ans.contains(a[j])) {
                    ans = diameter_circle(a[i], a[j]);
                    for (int k = 0; k < j; k ++)
                        if (!ans.contains(a[k])) {
                            if (!circumcircle(a[i], a[j], a[k], ans)) {
                                ans = diameter_circle(a[i], a[j]);
                                for (auto [u, v] : {pair < P, P >{a[i], a[k]}, {a[j], a[k]}}) {
                                    Circle d = diameter_circle(u, v);
                                    if (d.r > ans.r) ans = d;
                                }
                            }
                        }
                }
        }
    return ans;
}

// Circle c = min_circle({{0, 0}, {2, 0}, {1, 1}});
