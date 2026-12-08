/*
广义后缀自动机（小写字母），维护多串的不同子串并集。根为 1，空转移为 0。
build 离线按 Trie 层序建树 O(n)；insert / extend 可在线追加。
*/

struct GSAM {
    struct Node {
        int ch[26]{}, len = 0, fa = 0;
    };
    V < Node > tr;

    GSAM() { clear(); }
    void clear() { tr.assign(2, {}); }

    int split(int p, int x) {
        int q = tr[p].ch[x];
        if (tr[q].len == tr[p].len + 1) return q;
        int v = int(tr.size());
        tr.push_back(Node(tr[q]));
        tr[v].len = tr[p].len + 1;
        tr[q].fa = v;
        while (p && tr[p].ch[x] == q) {
            tr[p].ch[x] = v;
            p = tr[p].fa;
        }
        return v;
    }

    int extend(int p, char c) {
        int x = c - 'a';
        if (tr[p].ch[x]) return split(p, x);
        int v = int(tr.size());
        tr.push_back({});
        tr[v].len = tr[p].len + 1;
        while (p && !tr[p].ch[x]) {
            tr[p].ch[x] = v;
            p = tr[p].fa;
        }
        tr[v].fa = p ? split(p, x) : 1;
        return v;
    }

    void insert(const string &s) {
        int p = 1;
        for (char c : s) p = extend(p, c);
    }

    void build(const V < string > &words) {
        clear();
        V < array < int, 26 > > ch(2);
        for (auto &s : words) {
            int u = 1;
            for (char c : s) {
                int x = c - 'a';
                if (!ch[u][x]) {
                    ch[u][x] = int(ch.size());
                    ch.push_back({});
                }
                u = ch[u][x];
            }
        }
        V < int > ord{1}, id(ch.size());
        id[1] = 1;
        for (int i = 0; i < int(ord.size()); i ++) {
            int u = ord[i];
            for (int c = 0; c < 26; c ++)
                if (int v = ch[u][c]) {
                    id[v] = extend(id[u], char('a' + c));
                    ord.push_back(v);
                }
        }
    }

    bool contains(const string &s) {
        int u = 1;
        for (char c : s) if (!(u = tr[u].ch[c - 'a'])) return 0;
        return 1;
    }

    ll distinct() {
        ll ans = 0;
        for (int i = 2; i < int(tr.size()); i ++)
            ans += tr[i].len - tr[tr[i].fa].len;
        return ans;
    }
};

/*
GSAM sam; sam.build({"aba", "bab"}); sam.insert("abc");
bool ok = sam.contains("ba"); ll kinds = sam.distinct();
*/
