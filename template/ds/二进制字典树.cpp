/*
维护可重复的非负整数集合，查询与 x 的最大/最小异或值。每次操作 O(B)，B 按值域位数调整（默认 64）。
根为 1，空儿子为 0。erase 每次删一份，空集查询返回 0。
*/

struct XorTrie {
    static const int B = 64;
    struct Node {
        int ch[2]{}, cnt = 0;
    };
    V < Node > tr;

    XorTrie() { init(); }
    void init() { tr.assign(2, {}); }

    void insert(ull x) {
        int u = 1;
        tr[u].cnt ++;
        for (int i = B - 1; i >= 0; i --) {
            int b = int(x >> i & 1);
            if (!tr[u].ch[b]) {
                tr[u].ch[b] = int(tr.size());
                tr.push_back({});
            }
            u = tr[u].ch[b];
            tr[u].cnt ++;
        }
    }

    bool erase(ull x) {
        int u = 1;
        V < int > path = {1};
        if (!tr[1].cnt) return 0;
        for (int i = B - 1; i >= 0; i --) {
            u = tr[u].ch[int(x >> i & 1)];
            if (!u || !tr[u].cnt) return 0;
            path.push_back(u);
        }
        for (int p : path) tr[p].cnt --;
        return 1;
    }

    bool query(ull x, ull &ans, bool is_min = 0) {
        if (!tr[1].cnt) return 0;
        int u = 1;
        ans = 0;
        for (int i = B - 1; i >= 0; i --) {
            int b = int(x >> i & 1), want = is_min ? b : (b ^ 1);
            int v = tr[u].ch[want];
            if (v && tr[v].cnt) {
                if (want != b) ans |= 1ull << i;
                u = v;
            } else {
                if (want == b) ans |= 1ull << i;
                u = tr[u].ch[want ^ 1];
            }
        }
        return 1;
    }

    bool max_xor(ull x, ull &ans) { return query(x, ans, 0); }
    bool min_xor(ull x, ull &ans) { return query(x, ans, 1); }
};

/*
XorTrie trie; trie.insert(5);
ull mx, mn;
if (trie.max_xor(2, mx)) cout << mx;
if (trie.min_xor(2, mn)) cout << mn;
bool erased = trie.erase(5);
*/
