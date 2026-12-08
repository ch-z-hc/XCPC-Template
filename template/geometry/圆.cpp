/*
依赖「点与向量」（以及仅 common_tangents 需要「直线与线段」的 Line）。
圆的构造、交点、切线与两圆交面积 O(1)。
isCC 对重合正半径圆返回空；circumcircle 三点共线返回 0；circle_inter_area 返回两圆相交面积。
*/

struct Circle {
    P o;
    db r = 0;
    bool contains(P p) { return p.distTo(o) <= r + EPS; }
};

Circle diameter_circle(P a, P b) {
    return {(a + b) / 2, a.distTo(b) / 2};
}

bool circumcircle(P a, P b, P c, Circle &ans) {
    P u = b - a, v = c - a;
    db d = 2 * u.det(v);
    if (abs(d) <= EPS) return 0;
    P o = a + (u.rot90() * v.abs2() - v.rot90() * u.abs2()) / d;
    ans = {o, o.distTo(a)};
    return 1;
}

V < P > isCL(Circle c, P a, P b) {
    P v = (b - a).unit(), p = a + v * (c.o - a).dot(v);
    db d = p.distTo(c.o);
    if (d > c.r + EPS) return {};
    db h = sqrtl(max(0.L, (c.r - d) * (c.r + d)));
    if (h <= EPS) return {p};
    return {p - v * h, p + v * h};
}

V < P > isCC(Circle a, Circle b) {
    P v = b.o - a.o;
    db d = v.abs();
    if (d <= EPS) {
        if (a.r <= EPS && b.r <= EPS) return {a.o};
        return {};
    }
    if (d > a.r + b.r + EPS || d < abs(a.r - b.r) - EPS) return {};
    db x = (d + (a.r - b.r) / d * (a.r + b.r)) / 2;
    db h = sqrtl(max(0.L, (a.r - x) * (a.r + x)));
    P p = a.o + v * (x / d), w = v.rot90() * (h / d);
    if (h <= EPS) return {p};
    return {p - w, p + w};
}

V < P > tangent_points(Circle c, P p) {
    P v = p - c.o;
    db d = v.abs(), r = c.r;
    if (d < r - EPS) return {};
    if (abs(d - r) <= EPS) return {p};
    if (r <= EPS) return {c.o};
    P q = c.o + v * (r * r / (d * d));
    P w = v.rot90() * (r * sqrtl(max(0.L, d * d - r * r)) / (d * d));
    return {q - w, q + w};
}

V < Line > common_tangents(Circle a, Circle b) {
    P v = b.o - a.o;
    db d = v.abs();
    V < Line > ans;
    if (d <= EPS) return ans;
    v = v / d;
    for (int s : {-1, 1}) {
        db delta = a.r - s * b.r;
        if (abs(delta) > d + EPS) continue;
        db c = clamp(delta / d, -1.L, 1.L);
        db h = sqrtl(max(0.L, 1 - c * c));
        for (int side : {-1, 1}) {
            P normal = v * c + v.rot90() * (side * h);
            P p = a.o + normal * a.r;
            ans.push_back(Line(p, p + normal.rot90()));
            if (h <= EPS) break;
        }
    }
    return ans;
}

db circle_inter_area(Circle a, Circle b) {
    const db pi = acosl(-1);
    db d = a.o.distTo(b.o);
    if (d >= a.r + b.r) return 0;
    if (d <= abs(a.r - b.r)) return pi * min(a.r, b.r) * min(a.r, b.r);
    db x = acosl(clamp((d * d + a.r * a.r - b.r * b.r) / (2 * d * a.r), -1.L, 1.L));
    db y = acosl(clamp((d * d + b.r * b.r - a.r * a.r) / (2 * d * b.r), -1.L, 1.L));
    return a.r * a.r * (x - sinl(2 * x) / 2) + b.r * b.r * (y - sinl(2 * y) / 2);
}

/*
P a{0, 0}, b{2, 0}, p{0, 2};
Circle c = diameter_circle(a, b), d{{2, 0}, 1}, outer;
bool ok = circumcircle(a, b, p, outer);
auto pts = isCC(c, d); auto lines = common_tangents(c, d);
db overlap = circle_inter_area(c, d);
*/
