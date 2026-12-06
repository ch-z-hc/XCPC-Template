/*
小写字母串的前缀和整串计数，均含重复项，允许空串。插入和查询 O(串长)。
根为 1，空儿子为 0。find 返回前缀节点，空串返回根，前缀不存在返回 0。
*/

struct Trie {
    struct Node {
        array < int, 26 > ch{};
        int cnt = 0, end = 0;
    };

    V < Node > tr;

    Trie() { clear(); }
    void clear() { tr.assign(2, Node{}); }

    void insert(const string &s) {
        int u = 1;
        tr[u].cnt ++;
        for (char c : s) {
            int x = c - 'a';
            if (!tr[u].ch[x]) {
                tr[u].ch[x] = int(tr.size());
                tr.emplace_back();
            }
            u = tr[u].ch[x];
            tr[u].cnt ++;
        }
        tr[u].end ++;
    }

    int find(const string &s) {
        int u = 1;
        for (char c : s) {
            int x = c - 'a';
            if (!tr[u].ch[x]) return 0;
            u = tr[u].ch[x];
        }
        return u;
    }

    int prefix(const string &s) {
        int u = find(s);
        return tr[u].cnt;
    }

    int count(const string &s) {
        int u = find(s);
        return tr[u].end;
    }
};

/*
Trie trie; trie.clear();
trie.insert("aba"); int node = trie.find("ab");
int pre = trie.prefix("ab"), exact = trie.count("ab");
*/
