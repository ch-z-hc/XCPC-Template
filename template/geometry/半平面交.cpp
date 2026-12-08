/*
依赖「点与向量」及「直线与线段」的 Line。求有向直线左侧交集，O(n log n)。
只返回正面积有界逆时针凸多边形；无界、空集、点、线段返回空。
*/

V < P > half_plane(V < Line > lines) {
    sort(lines.begin(), lines.end(),
         [](const Line &a, const Line &b) { return a.ang < b.ang; });
    const db aeps = 1e-12L;
    V < Line > a;
    for (auto line : lines) {
        if (!a.empty() && abs(a.back().v.det(line.v)) <= aeps && a.back().v.dot(line.v) > 0) {
            if (a.back().side(line.p) > 0) a.back() = line;
        } else a.push_back(line);
    }
    if (a.size() >= 2 && abs(a.front().v.det(a.back().v)) <= aeps && a.front().v.dot(a.back().v) > 0) {
        if (a.front().side(a.back().p) > 0) a.front() = a.back();
        a.pop_back();
    }
    auto cross_pt = [](Line u, Line v) {
        return u.p + u.v * ((v.p - u.p).det(v.v) / u.v.det(v.v));
    };
    deque < Line > q;
    for (auto line : a) {
        while (q.size() >= 2 && line.side(cross_pt(q[q.size() - 2], q.back())) < -EPS) q.pop_back();
        while (q.size() >= 2 && line.side(cross_pt(q[0], q[1])) < -EPS) q.pop_front();
        if (!q.empty() && abs(q.back().v.det(line.v)) <= aeps) return {};
        q.push_back(line);
    }
    while (q.size() >= 3 && q[0].side(cross_pt(q[q.size() - 2], q.back())) < -EPS) q.pop_back();
    while (q.size() >= 3 && q.back().side(cross_pt(q[0], q[1])) < -EPS) q.pop_front();
    V < P > ans;
    if (q.size() < 3) return ans;
    for (int i = 0; i < int(q.size()); i ++) {
        Line u = q[i], v = q[(i + 1) % q.size()];
        if (u.v.det(v.v) <= aeps) return {};
        ans.push_back(cross_pt(u, v));
    }
    db s = 0;
    for (int i = 1; i + 1 < int(ans.size()); i ++)
        s += (ans[i] - ans[0]).det(ans[i + 1] - ans[0]);
    return s > EPS ? ans : V < P >{};
}

/*
P a{0, 0}, b{2, 0}, c{0, 2};
auto poly = half_plane({Line(a, b), Line(b, c), Line(c, a)});
*/
