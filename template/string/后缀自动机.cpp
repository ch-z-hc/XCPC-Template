/*
小写字母后缀自动机，支持末尾追加、子串出现次数统计。建树、统计、求最大「长度 × 次数」均为 O(n)。
根为 1，空转移为 0。count 按状态返回出现次数。query 只考虑至少出现两次的子串。
*/

struct SAM {
    struct Node {
        array < int, 26 > ch{};
        int fa = 0, len = 0;
        ll cnt = 0;
    };

    V < Node > tr;
    int last = 1;

    SAM() { clear(); }

    void clear() {
        tr.assign(2, Node{});
        last = 1;
    }

    void extend(char c) {
        int x = c - 'a', cur = int(tr.size());
        tr.emplace_back();
        tr[cur].len = tr[last].len + 1;
        tr[cur].cnt = 1;
        int p = last;
        while (p && !tr[p].ch[x]) {
            tr[p].ch[x] = cur;
            p = tr[p].fa;
        }
        if (!p)
            tr[cur].fa = 1;
        else {
            int q = tr[p].ch[x];
            if (tr[p].len + 1 == tr[q].len)
                tr[cur].fa = q;
            else {
                int clone = int(tr.size());
                tr.push_back(tr[q]);
                tr[clone].len = tr[p].len + 1;
                tr[clone].cnt = 0;
                while (p && tr[p].ch[x] == q) {
                    tr[p].ch[x] = clone;
                    p = tr[p].fa;
                }
                tr[q].fa = tr[cur].fa = clone;
            }
        }
        last = cur;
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
        for (int i = 0; i < int(tr.size()); i ++) ans[i] = tr[i].cnt;
        for (int i = int(ord.size()) - 1; i > 0; i --)
            ans[tr[ord[i]].fa] += ans[ord[i]];
        return ans;
    }

    ll query() {
        auto cnt = count();
        ll ans = 0;
        for (int i = 0; i < int(tr.size()); i ++)
            if (cnt[i] > 1) ans = max(ans, cnt[i] * tr[i].len);
        return ans;
    }
};

/*
SAM sam; sam.clear();
sam.extend('a'); sam.extend('b');
sam.build("abab");
auto cnt = sam.count();
ll best = sam.query();
*/
