/*
字节矩阵的双模哈希，各行须等长，坐标 0-based 闭矩形。建表 O(nm)，查询 O(1)。
空矩形返回 {0, 0}。比较前先看尺寸。
*/

struct Hash2D {
    ll bx = 911382323, by = 972663749;
    ll mod[2] = {1000000007, 1000000009};
    V < V < ll > > h[2];
    V < ll > px[2], py[2];

    Hash2D() {}
    Hash2D(const V < string > &s) { build(s); }

    void build(const V < string > &a) {
        int n = int(a.size()), m = n ? int(a[0].size()) : 0;
        for (int k = 0; k < 2; k ++) {
            ll p = mod[k];
            h[k].assign(n + 1, V < ll >(m + 1));
            px[k].assign(n + 1, 1); py[k].assign(m + 1, 1);
            for (int i = 1; i <= n; i ++) px[k][i] = px[k][i - 1] * bx % p;
            for (int j = 1; j <= m; j ++) py[k][j] = py[k][j - 1] * by % p;
            for (int i = 0; i < n; i ++)
                for (int j = 0; j < m; j ++) {
                    ll v = (unsigned char)a[i][j] + 1;
                    v += h[k][i][j + 1] * bx % p + h[k][i + 1][j] * by % p;
                    v -= h[k][i][j] * bx % p * by % p;
                    h[k][i + 1][j + 1] = (v % p + p) % p;
                }
        }
    }

    pair < ll, ll > query(int x1, int y1, int x2, int y2) {
        if (x1 > x2 || y1 > y2) return {0, 0};
        int n = x2 - x1 + 1, m = y2 - y1 + 1;
        ll res[2];
        for (int k = 0; k < 2; k ++) {
            ll p = mod[k];
            ll v = h[k][x2 + 1][y2 + 1] - h[k][x1][y2 + 1] * px[k][n] % p;
            v -= h[k][x2 + 1][y1] * py[k][m] % p;
            v += h[k][x1][y1] * px[k][n] % p * py[k][m] % p;
            res[k] = (v % p + p) % p;
        }
        return {res[0], res[1]};
    }
};

/*
Hash2D h({"abc", "def"});
auto val = h.query(0, 1, 1, 2);
*/
