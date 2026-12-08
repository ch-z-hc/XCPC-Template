/*
小写字母回文自动机，支持末尾追加、不同回文子串种数与出现次数统计。建树与统计 O(n)。
经典双根：0 为偶根（len = 0, fail = 1），1 为奇根（len = -1, fail = 1），实节点从 2 开始；空转移为 0。
extend 返回新最长回文后缀节点，count 按节点返回出现次数。
*/

struct PAM {
    struct Node {
        int ch[26]{}, len = 0, fail = 0, fa = 0;
        ll cnt = 0;
    };

    V < Node > tr;
    string s;
    int last = 0;

    PAM() { clear(); }
    PAM(const string &str) { build(str); }

    void clear() {
        tr.assign(2, {});
        tr[0].fail = tr[1].fail = 1;
        tr[1].len = -1;
        s = "#";
        last = 0;
    }

    int find(int u) {
        int p = int(s.size()) - 1;
        while (s[p - tr[u].len - 1] != s[p]) u = tr[u].fail;
        return u;
    }

    int extend(char c) {
        s += c;
        int x = c - 'a', u = find(last);
        if (!tr[u].ch[x]) {
            int v = int(tr.size());
            tr.push_back({});
            tr[v].len = tr[u].len + 2;
            tr[v].fa = u;
            tr[v].fail = tr[find(tr[u].fail)].ch[x];
            tr[u].ch[x] = v;
        }
        last = tr[u].ch[x];
        tr[last].cnt ++;
        return last;
    }

    void build(const string &str) {
        clear();
        for (char c : str) extend(c);
    }

    int distinct() { return int(tr.size()) - 2; }

    V < ll > count() {
        V < ll > ans(tr.size());
        for (int i = 2; i < int(tr.size()); i ++) ans[i] = tr[i].cnt;
        for (int i = int(tr.size()) - 1; i >= 2; i --) ans[tr[i].fail] += ans[i];
        ans[0] = ans[1] = 0;
        return ans;
    }
};

/*
PAM pam("aba");
int u = pam.extend('a');
auto cnt = pam.count(); int kinds = pam.distinct();
*/
