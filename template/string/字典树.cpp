/*
小写字母字典树，维护前缀和整串计数（含重复），允许空串。操作 O(|s|)。
根为 1，空儿子为 0。insert 返回终点节点；find 不存在返回 0。
*/

struct Trie {
    struct Node {
        int ch[26]{}, cnt = 0, end = 0;
    };

    V < Node > tr;

    Trie() { clear(); }
    void clear() { tr.assign(2, {}); }

    int insert(const string &s) {
        int u = 1;
        tr[u].cnt ++;
        for (char c : s) {
            int x = c - 'a';
            if (!tr[u].ch[x]) {
                tr[u].ch[x] = int(tr.size());
                tr.push_back({});
            }
            u = tr[u].ch[x];
            tr[u].cnt ++;
        }
        tr[u].end ++;
        return u;
    }

    int find(const string &s) {
        int u = 1;
        for (char c : s) {
            u = tr[u].ch[c - 'a'];
            if (!u) return 0;
        }
        return u;
    }

    int prefix(const string &s) { return tr[find(s)].cnt; }
    int count(const string &s) { return tr[find(s)].end; }
};

/*
Trie trie; int node = trie.insert("aba");
int pre = trie.prefix("ab"), exact = trie.count("ab");
*/
