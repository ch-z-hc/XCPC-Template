/*
先复制「点与向量」。严格逆时针凸包的最小面积包围矩形，O(n)；顶点无重复。
空集返回空角点，点和线段返回退化矩形。点积、叉积须在 db 的精度范围内。
*/

#include <bits/stdc++.h>

#define V vector
using namespace std;

#define db long double

struct MinRect {
    db area = 0;
    V < P > corners;
};

MinRect min_rectangle(V < P > ps) {
    int n = int(ps.size());
    if (!n) return {};
    if (n == 1) return {0, V < P >(4, ps[0])};
    if (n == 2) return {0, {ps[0], ps[1], ps[1], ps[0]}};
    int hi = 0, lo = 0, top = 0;
    P e = ps[1] - ps[0];
    for (int j = 1; j < n; j ++) {
        if ((ps[j] - ps[0]).dot(e) > (ps[hi] - ps[0]).dot(e)) hi = j;
        if ((ps[j] - ps[0]).dot(e) < (ps[lo] - ps[0]).dot(e)) lo = j;
        if (e.det(ps[j] - ps[0]) > e.det(ps[top] - ps[0])) top = j;
    }
    MinRect ans{numeric_limits < db >::infinity(), {}};
    for (int i = 0; i < n; i ++) {
        e = ps[(i + 1) % n] - ps[i];
        auto dot = [&](int j) {
            return (ps[j] - ps[i]).dot(e);
        };
        auto det = [&](int j) {
            return e.det(ps[j] - ps[i]);
        };
        while (dot((hi + 1) % n) > dot(hi)) hi = (hi + 1) % n;
        while (dot((lo + 1) % n) < dot(lo)) lo = (lo + 1) % n;
        while (det((top + 1) % n) > det(top)) top = (top + 1) % n;
        db l = dot(lo), r = dot(hi), h = max(0.L, det(top)), len = e.abs();
        l /= len; r /= len; h /= len;
        db area = (r - l) * h;
        if (area < ans.area) {
            P u = e / len;
            P a = ps[i] + u * l, b = ps[i] + u * r;
            P v = u.rot90() * h;
            ans = {area, {a, b, b + v, a + v}};
        }
    }
    return ans;
}

// auto rect = min_rectangle(hull); db ans = rect.area;
