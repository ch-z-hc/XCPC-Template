/*
依赖「回文自动机」。half[u] 为长度 <= len[u] / 2 的最长回文后缀（空后缀为 0）。
cut[i] 为前 i 个字符的最少回文分割段数。支持在线追加，最少分割的系列链接 DP 共 O(n log n)，空间 O(n)。
*/

struct PalPartition {
    PAM pam;
    V < int > half, series, diff, best, cut;

    PalPartition() { clear(); }
    PalPartition(const string &s) { build(s); }

    void clear() {
        pam.clear();
        half = {0, 0};
        series = {0, 0}; diff = {0, 0}; best = {0, 0};
        cut = {0};
    }

    int extend(char c) {
        int u = pam.extend(c), x = c - 'a';
        auto &tr = pam.tr;
        if (u == int(half.size())) {
            int v = tr[u].fail, len = tr[u].len;
            if (len <= 2) {
                half.push_back(v);
            } else {
                int p = half[tr[u].fa], pos = int(pam.s.size()) - 1;
                while (pam.s[pos - tr[p].len - 1] != c || tr[p].len + 2 > len / 2)
                    p = tr[p].fail;
                half.push_back(tr[p].ch[x]);
            }
            diff.push_back(len - tr[v].len);
            series.push_back(diff[u] == diff[v] ? series[v] : v);
            best.push_back(0);
        }
        int i = int(cut.size());
        cut.push_back(i);
        for (int p = u; p >= 2; p = series[p]) {
            int v = tr[p].fail;
            best[p] = cut[i - tr[series[p]].len - diff[p]];
            if (diff[p] == diff[v]) best[p] = min(best[p], best[v]);
            cut[i] = min(cut[i], best[p] + 1);
        }
        return u;
    }

    void build(const string &s) {
        clear();
        for (char c : s) extend(c);
    }
};

/*
PalPartition p("abacd"); int u = p.extend('c');
int pieces = p.cut.back(), h = p.half[u];
*/
