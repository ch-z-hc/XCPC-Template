/*
小写字母后缀自动机，根为 1，空转移为 0。建树、统计出现次数、不同子串数、求 LCS 均 O(n)。
extend 返回当前末状态 last，count 返回各状态出现次数。
*/

struct SAM {
    struct Node {
        int ch[26]{}, fa = 0, len = 0;
        ll cnt = 0;
    };

    V < Node > tr;
    int last = 1;

    SAM() { clear(); }
    SAM(const string &s) { build(s); }

    void clear() { tr.assign(2, {}); last = 1; }

    int extend(char c) {
        int x = c - 'a', cur = int(tr.size());
        tr.push_back({});
        tr[cur].len = tr[last].len + 1;
        tr[cur].cnt = 1;
        int p = last;
        while (p && !tr[p].ch[x]) {
            tr[p].ch[x] = cur;
            p = tr[p].fa;
        }
        if (!p) {
            tr[cur].fa = 1;
        } else {
            int q = tr[p].ch[x];
            if (tr[p].len + 1 == tr[q].len) {
                tr[cur].fa = q;
            } else {
                int clone = int(tr.size());
                tr.push_back(Node(tr[q]));
                tr[clone].len = tr[p].len + 1;
                tr[clone].cnt = 0;
                while (p && tr[p].ch[x] == q) {
                    tr[p].ch[x] = clone;
                    p = tr[p].fa;
                }
                tr[q].fa = tr[cur].fa = clone;
            }
        }
        return last = cur;
    }

    void build(const string &s) {
        clear();
        for (char c : s) extend(c);
    }

    V < ll > count() {
        int n = 0;
        for (auto &p : tr) n = max(n, p.len);
        V < int > cnt(n + 1), ord(tr.size() - 1);
        for (int i = 1; i < int(tr.size()); i ++) cnt[tr[i].len] ++;
        for (int i = 1; i <= n; i ++) cnt[i] += cnt[i - 1];
        for (int i = int(tr.size()) - 1; i >= 1; i --) ord[-- cnt[tr[i].len]] = i;
        V < ll > ans(tr.size());
        for (int i = 1; i < int(tr.size()); i ++) ans[i] = tr[i].cnt;
        for (int i = int(ord.size()) - 1; i > 0; i --)
            ans[tr[ord[i]].fa] += ans[ord[i]];
        return ans;
    }

    ll distinct() {
        ll ans = 0;
        for (int i = 2; i < int(tr.size()); i ++)
            ans += tr[i].len - tr[tr[i].fa].len;
        return ans;
    }

    int lcs(const string &t) {
        int u = 1, len = 0, best = 0;
        for (char c : t) {
            int x = c - 'a';
            while (u != 1 && !tr[u].ch[x]) u = tr[u].fa, len = tr[u].len;
            if ((u = tr[u].ch[x])) len ++;
            else u = 1, len = 0;
            best = max(best, len);
        }
        return best;
    }
};

/*
SAM sam("abab");
auto cnt = sam.count();
ll kinds = sam.distinct();
int len = sam.lcs("babb");
*/
