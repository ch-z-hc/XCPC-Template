/*
低位优先 01 Trie，维护可重非负整数集：增删与全体加一 O(B)，异或和 O(1)。
B 默认 32（按 32 位无符号自然回绕），根为 1，空儿子为 0。删除前须保证该值存在。
*/

struct XorSet {
    static const int B = 32;
    struct Node {
        int ch[2]{}, cnt = 0;
        unsigned val = 0;
    };
    V < Node > tr;

    XorSet() { init(); }
    void init() { tr.assign(2, {}); }

    void pull(int u) {
        auto &a = tr[tr[u].ch[0]], &b = tr[tr[u].ch[1]];
        tr[u].cnt = a.cnt + b.cnt;
        tr[u].val = ((a.val ^ b.val) << 1) | (b.cnt & 1);
    }

    void add(unsigned x, int delta = 1) {
        int path[B], u = 1;
        for (int i = 0; i < B; i ++, x >>= 1) {
            int bit = x & 1;
            path[i] = u;
            if (!tr[u].ch[bit]) {
                tr[u].ch[bit] = int(tr.size());
                tr.push_back({});
            }
            u = tr[u].ch[bit];
        }
        tr[u].cnt += delta;
        for (int i = B - 1; i >= 0; i --) pull(path[i]);
    }

    void add_one(int u = 1) {
        if (!tr[u].ch[0] && !tr[u].ch[1]) return;
        swap(tr[u].ch[0], tr[u].ch[1]);
        if (tr[u].ch[0]) add_one(tr[u].ch[0]);
        pull(u);
    }

    unsigned query() { return tr[1].val; }
};

/*
XorSet s; s.add(3, 2); s.add(3, -1);
s.add_one(); unsigned x = s.query();
*/
