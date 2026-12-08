/*
整点严格凸包、上下凸壳和闵可夫斯基和，使用 __int128 精确判向（输入坐标绝对值 <= 10^18）。
hull 返回逆时针顶点（从字典序最小点起）；chain 每横坐标留一个端点。
建壳 O(n log n)，sum 接收 hull 结果，支持空集、点、线段，O(n + m)。
*/

struct IntHull {
    __extension__ typedef __int128 Int;
    struct P {
        ll x, y;
        P operator+(P p) const { return {x + p.x, y + p.y}; }
        P operator-(P p) const { return {x - p.x, y - p.y}; }
        Int det(P p) const { return Int(x) * p.y - Int(y) * p.x; }
        bool operator<(P p) const { return x != p.x ? x < p.x : y < p.y; }
        bool operator==(P p) const { return x == p.x && y == p.y; }
    };

    static V < P > walk(const V < P > &a, bool upper, bool one_x) {
        V < P > h;
        for (P p : a) {
            if (one_x && !h.empty() && h.back().x == p.x) continue;
            while (h.size() >= 2) {
                Int t = (h.back() - h[h.size() - 2]).det(p - h.back());
                if (upper ? t < 0 : t > 0) break;
                h.pop_back();
            }
            h.push_back(p);
        }
        return h;
    }

    static V < P > chain(V < P > a, bool upper) {
        sort(a.begin(), a.end(), [upper](P u, P v) {
            return u.x != v.x ? u.x < v.x : (upper ? u.y > v.y : u.y < v.y);
        });
        return walk(a, upper, 1);
    }

    static V < P > hull(V < P > a) {
        sort(a.begin(), a.end());
        a.erase(unique(a.begin(), a.end()), a.end());
        if (a.size() < 3) return a;
        auto h = walk(a, 0, 0), hi = walk(a, 1, 0);
        for (int i = int(hi.size()) - 2; i > 0; i --) h.push_back(hi[i]);
        return h;
    }

    static V < P > sum(const V < P > &a, const V < P > &b) {
        if (a.empty() || b.empty()) return {};
        auto edges = [](const V < P > &h) {
            V < P > e;
            if (h.size() > 1)
                for (int i = 0; i < int(h.size()); i ++)
                    e.push_back(h[(i + 1) % h.size()] - h[i]);
            return e;
        };
        auto e = edges(a), f = edges(b);
        auto side = [](P v) { return v.x < 0 || (v.x == 0 && v.y < 0); };
        P p = a[0] + b[0];
        V < P > h{p};
        int i = 0, j = 0;
        while (i < int(e.size()) || j < int(f.size())) {
            int cmp = 0;
            if (i == int(e.size())) cmp = 1;
            else if (j == int(f.size())) cmp = -1;
            else if (side(e[i]) != side(f[j])) cmp = side(e[i]) ? 1 : -1;
            else {
                Int d = e[i].det(f[j]);
                cmp = (d < 0) - (d > 0);
            }
            if (cmp <= 0) p = p + e[i ++];
            if (cmp >= 0) p = p + f[j ++];
            if (i < int(e.size()) || j < int(f.size())) h.push_back(p);
        }
        return h;
    }
};

/*
auto a = IntHull::hull({{0, 0}, {3, 0}, {0, 2}});
auto up = IntHull::chain(a, 1), lo = IntHull::chain(a, 0);
auto h = IntHull::sum(a, a);
*/
