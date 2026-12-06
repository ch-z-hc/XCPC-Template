/*
小写字母回文自动机，支持末尾追加、回文串去重和出现次数统计。建树、统计 O(n)，查询种数 O(1)。
空转移为 0。节点 1、2 是长度为 0、-1 的虚根，实际回文从节点 3 开始。
insert 返回加入字符后最长回文后缀的节点，count 按节点返回出现次数。
*/

struct PAM {
    struct Node {
        array < int, 26 > ch{};
        int len = 0, fail = 0;
        ll cnt = 0;
    };

    V < Node > tr;
    string s;
    int last = 1;

    PAM() { init(); }
    PAM(const string &s) { build(s); }

    void init() {
        tr.assign(3, {});
        tr[1].fail = tr[2].fail = 2;
        tr[2].len = -1;
        s = "#";
        last = 1;
    }

    int find(int u) {
        int p = int(s.size()) - 1;
        while (s[p - tr[u].len - 1] != s[p]) u = tr[u].fail;
        return u;
    }

    int insert(char c) {
        s += c;
        int x = c - 'a', u = find(last);
        if (!tr[u].ch[x]) {
            int v = int(tr.size());
            tr.push_back({});
            tr[v].len = tr[u].len + 2;
            tr[v].fail = tr[v].len == 1 ? 1 : tr[find(tr[u].fail)].ch[x];
            tr[u].ch[x] = v;
        }
        last = tr[u].ch[x];
        tr[last].cnt ++;
        return last;
    }

    void build(const string &str) {
        init();
        for (char c : str) insert(c);
    }

    int distinct() { return int(tr.size()) - 3; }

    V < ll > count() {
        V < ll > ans(tr.size());
        for (int i = 3; i < int(tr.size()); i ++) ans[i] = tr[i].cnt;
        for (int i = int(tr.size()) - 1; i >= 3; i --) ans[tr[i].fail] += ans[i];
        ans[1] = ans[2] = 0;
        return ans;
    }
};

/*
PAM pam; pam.init();
int u = pam.insert('a');
pam.build("aba");
auto cnt = pam.count(); int kinds = pam.distinct();
*/
