/*
小写字母 AC 自动机，原地建 Trie 图。根为 1，空转移为 0。
插完非空模式串后调用 build，再调用 count；更换模式集前先 clear。
S 个节点建表 O(26S)，单次文本计数 O(|s| + S)。insert 返回终点节点编号，count 返回各节点匹配次数。
*/

struct AC {
    struct Node {
        int ch[26]{}, fail = 0;
    };

    V < Node > tr;
    V < int > ord;

    AC() { clear(); }
    void clear() { tr.assign(2, {}); ord.clear(); }

    int insert(const string &s) {
        int u = 1;
        for (char c : s) {
            int x = c - 'a';
            if (!tr[u].ch[x]) {
                tr[u].ch[x] = int(tr.size());
                tr.push_back({});
            }
            u = tr[u].ch[x];
        }
        return u;
    }

    void build() {
        if (tr[1].fail) return;
        tr[1].fail = 1;
        for (int c = 0; c < 26; c ++) {
            int &v = tr[1].ch[c];
            if (v) tr[v].fail = 1, ord.push_back(v);
            else v = 1;
        }
        for (int i = 0; i < int(ord.size()); i ++) {
            int u = ord[i], f = tr[u].fail;
            for (int c = 0; c < 26; c ++) {
                int &v = tr[u].ch[c];
                if (v) tr[v].fail = tr[f].ch[c], ord.push_back(v);
                else v = tr[f].ch[c];
            }
        }
    }

    V < ll > count(const string &s) {
        V < ll > cnt(tr.size());
        int u = 1;
        for (char c : s) cnt[u = tr[u].ch[c - 'a']] ++;
        for (int i = int(ord.size()) - 1; i >= 0; i --) {
            int v = ord[i];
            cnt[tr[v].fail] += cnt[v];
        }
        return cnt;
    }
};

/*
AC ac; int u = ac.insert("aba"); ac.build();
ll hits = ac.count("ababa")[u];
*/
