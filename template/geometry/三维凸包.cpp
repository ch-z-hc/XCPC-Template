/*
三维凸包（随机微扰增量法），时间与空间均为 O(n²)，独立不依赖二维几何。
faces 存所有外向三角面（顶点 0-based 编号），共面点自动三角剖分；点集共面或不足 4 点时 faces 为空。
微扰幅度为坐标跨度的 1e-11，近退化点集受精度影响。area()、volume() 按原坐标计算。
*/

#define db long double

struct P3 {
    db x = 0, y = 0, z = 0;
    P3 operator+(P3 p) const { return {x + p.x, y + p.y, z + p.z}; }
    P3 operator-(P3 p) const { return {x - p.x, y - p.y, z - p.z}; }
    P3 operator*(db k) const { return {x * k, y * k, z * k}; }
    db dot(P3 p) const { return x * p.x + y * p.y + z * p.z; }
    P3 det(P3 p) const { return {y * p.z - z * p.y, z * p.x - x * p.z, x * p.y - y * p.x}; }
    db abs() const { return sqrtl(dot(*this)); }
};

struct Hull3D {
    struct Face {
        int a, b, c;
    };
    V < P3 > p;
    V < Face > faces;

    P3 normal(Face f) { return (p[f.b] - p[f.a]).det(p[f.c] - p[f.a]); }

    void build(const V < P3 > &pts) {
        p = pts;
        faces.clear();
        int n = int(p.size());
        if (n < 4) return;
        V < P3 > q = p;
        db scale = 0;
        for (auto &a : q) {
            a = a - p[0];
            scale = max({scale, fabsl(a.x), fabsl(a.y), fabsl(a.z)});
        }
        db eps = 1e-11L * scale;
        int i1 = -1, i2 = -1, i3 = -1;
        for (int i = 1; i < n; i ++)
            if ((p[i] - p[0]).abs() > eps) { i1 = i; break; }
        if (i1 == -1) return;
        for (int i = 1; i < n; i ++)
            if ((p[i1] - p[0]).det(p[i] - p[0]).abs() > eps * scale) { i2 = i; break; }
        if (i2 == -1) return;
        P3 n0 = (p[i1] - p[0]).det(p[i2] - p[0]);
        for (int i = 1; i < n; i ++)
            if (fabsl(n0.dot(p[i] - p[0])) > eps * n0.abs()) { i3 = i; break; }
        if (i3 == -1) return;

        mt19937_64 rng(712367821);
        auto jitter = [&]() { return ((db)(rng() % 2000001) / 1e6L - 1.L) * eps; };
        for (auto &a : q) a.x += jitter(), a.y += jitter(), a.z += jitter();

        V < Face > cur = {{0, 1, 2}, {2, 1, 0}};
        V < V < char > > vis(n, V < char >(n));
        for (int i = 3; i < n; i ++) {
            V < Face > nxt;
            for (auto f : cur) {
                bool see = (q[f.b] - q[f.a]).det(q[f.c] - q[f.a]).dot(q[i] - q[f.a]) > 0;
                if (!see) nxt.push_back(f);
                vis[f.a][f.b] = vis[f.b][f.c] = vis[f.c][f.a] = see;
            }
            for (auto f : cur) {
                int e[3][2] = {{f.a, f.b}, {f.b, f.c}, {f.c, f.a}};
                for (auto &ed : e)
                    if (vis[ed[0]][ed[1]] && !vis[ed[1]][ed[0]])
                        nxt.push_back({ed[0], ed[1], i});
            }
            cur.swap(nxt);
        }
        faces.swap(cur);
    }

    db area() {
        db s = 0;
        for (auto f : faces) s += normal(f).abs() / 2;
        return s;
    }

    db volume() {
        db v = 0;
        for (auto f : faces) v += normal(f).dot(p[f.a] - p[0]) / 6;
        return fabsl(v);
    }
};

/*
Hull3D hull;
hull.build({{0, 0, 0}, {1, 0, 0}, {0, 1, 0}, {0, 0, 1}});
db a = hull.area(), v = hull.volume();
*/
