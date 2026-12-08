/*
可持久化 01 Trie：查询版本差 (right - left) 中与 x 的最大、最小异或值。
O(B)，B 按值域位数调整（默认 64，常规 10^9 可改 30 省内存）。
根 0 为空版本。左版本须为右版本的子多重集，空差集返回 0。合并后的元素总数须放入 ull。
*/

struct PXorTrie {
    static const int B = 64;
    struct Node {
        int ch[2]{};
        ull cnt = 0;
    };
    V < Node > tr;

    PXorTrie() { init(); }
    void init() { tr.assign(1, {}); }

    int insert(int p, ull x) {
        int root = int(tr.size());
        tr.push_back(Node(tr[p]));
        tr[root].cnt ++;
        int u = root;
        for (int i = B - 1; i >= 0; i --) {
            int b = int(x >> i & 1), v = int(tr.size());
            p = tr[p].ch[b];
            tr.push_back(Node(tr[p]));
            tr[v].cnt ++;
            tr[u].ch[b] = v;
            u = v;
        }
        return root;
    }

    int merge(int a, int b) {
        if (!a || !b) return a | b;
        int u = int(tr.size());
        tr.push_back({});
        tr[u].cnt = tr[a].cnt + tr[b].cnt;
        for (int i = 0; i < 2; i ++) tr[u].ch[i] = merge(tr[a].ch[i], tr[b].ch[i]);
        return u;
    }

    bool query(int left, int right, ull x, ull &ans, bool is_min) {
        if (tr[left].cnt == tr[right].cnt) return 0;
        ans = 0;
        for (int i = B - 1; i >= 0; i --) {
            int b = int(x >> i & 1), c = is_min ? b : b ^ 1;
            if (tr[tr[right].ch[c]].cnt == tr[tr[left].ch[c]].cnt) c ^= 1;
            if (b != c) ans |= 1ull << i;
            left = tr[left].ch[c]; right = tr[right].ch[c];
        }
        return 1;
    }

    bool max_xor(int l, int r, ull x, ull &ans) { return query(l, r, x, ans, 0); }
    bool min_xor(int l, int r, ull x, ull &ans) { return query(l, r, x, ans, 1); }
};

/*
PXorTrie trie;
int a = trie.insert(0, 5), b = trie.insert(a, 9);
int both = trie.merge(a, b);
ull ans;
if (trie.max_xor(a, b, 2, ans)) cout << ans;
if (trie.min_xor(0, both, 2, ans)) cout << ans;
*/
