/*
依赖「点与向量」及「圆」的 struct Circle（只需 Circle{P o; db r;}）。
求多圆并的面积与周长（含洞边界），O(n² log n)。重合圆只计一次。
*/

pair < db, db > circle_union(const V < Circle > &cs) {
    const db pi = acosl(-1), tau = 2 * pi;
    int n = int(cs.size());
    db area = 0, perimeter = 0;
    V < int > root(n, -1);
    for (int i = 0; i < n; i ++) {
        Circle a = cs[i];
        if (a.r <= EPS) continue;
        V < pair < db, db > > covered;
        bool hidden = 0;
        for (int j = 0; j < n; j ++) {
            if (i == j || cs[j].r <= EPS) continue;
            Circle b = cs[j];
            P v = b.o - a.o;
            db d = v.abs();
            if (d <= EPS && abs(a.r - b.r) <= EPS) {
                if (j < i) { hidden = 1; break; }
                continue;
            }
            if (d + a.r <= b.r + EPS) { hidden = 1; break; }
            if (d >= a.r + b.r - EPS || d + b.r <= a.r + EPS) continue;
            db mid = atan2l(v.y, v.x);
            db ang = acosl(clamp((d * d + a.r * a.r - b.r * b.r) / (2 * d * a.r), -1.L, 1.L));
            db l = mid - ang, r = mid + ang;
            while (l < 0) l += tau, r += tau;
            while (l >= tau) l -= tau, r -= tau;
            if (r <= tau) covered.push_back({l, r});
            else covered.push_back({l, tau}), covered.push_back({0, r - tau});
        }
        if (hidden) continue;
        if (covered.empty()) {
            area += pi * a.r * a.r; perimeter += tau * a.r;
            continue;
        }
        if (root[i] < 0) {
            V < int > q{i}; root[i] = i;
            for (int k = 0; k < int(q.size()); k ++) {
                Circle c = cs[q[k]];
                for (int j = 0; j < n; j ++)
                    if (root[j] < 0 && cs[j].r > EPS && c.o.distTo(cs[j].o) < c.r + cs[j].r)
                        root[j] = i, q.push_back(j);
            }
        }
        sort(covered.begin(), covered.end());
        P o = a.o - cs[root[i]].o;
        auto add_arc = [&](db l, db r) {
            if (l >= r) return;
            perimeter += a.r * (r - l);
            area += (a.r * a.r * (r - l)
                  + a.r * o.x * (sinl(r) - sinl(l))
                  + a.r * o.y * (cosl(l) - cosl(r))) / 2;
        };
        db last = 0;
        for (auto [l, r] : covered) add_arc(last, l), last = max(last, r);
        add_arc(last, tau);
    }
    return {max(0.L, area), perimeter};
}

/*
V < Circle > cs = {{{0, 0}, 2}, {{2, 0}, 2}};
auto [area, perimeter] = circle_union(cs);
*/
