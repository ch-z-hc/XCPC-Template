/*
Manacher 回文半径与 O(1) 区间回文判断（0-based 闭区间），建表 O(n)。
插隔板构成 t（下标 2i + 2 为原串 s[i]），d[p] - 1 为以 p 为中心的最长回文长度。
longest() 返回最长回文的 {起点, 长度}。
*/

struct Manacher {
    V < int > d;

    Manacher() {}
    Manacher(const string &s) { build(s); }

    void build(const string &s) {
        int n = int(s.size());
        V < int > t(2 * n + 3, -1);
        t[0] = -2; t[2 * n + 2] = -3;
        for (int i = 0; i < n; i ++) t[2 * i + 2] = (unsigned char)s[i];
        int m = 2 * n + 1;
        d.assign(m + 2, 0);
        for (int i = 1, mid = 0, r = 0; i <= m; i ++) {
            d[i] = i < r ? min(d[2 * mid - i], r - i) : 1;
            while (t[i - d[i]] == t[i + d[i]]) d[i] ++;
            if (i + d[i] > r) mid = i, r = i + d[i];
        }
    }

    bool query(int l, int r) {
        if (l > r) return 1;
        return d[l + r + 2] - 1 >= r - l + 1;
    }

    pii longest() {
        pii ans = {0, 0};
        for (int i = 1; i + 1 < int(d.size()); i ++) {
            int len = d[i] - 1;
            if (len > ans.se) ans = {(i - d[i]) / 2, len};
        }
        return ans;
    }
};

/*
Manacher man("abba");
bool pal = man.query(0, 3);
auto [start, len] = man.longest();
*/
