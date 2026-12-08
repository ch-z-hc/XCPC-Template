/*
FHQ Treap：Treap 维护可重集，SeqTreap 维护可翻转序列。排名、位置从 1 数，序列区间闭区间。
操作期望 O(log n)，删除不回收节点。Treap::erase 每次删一份，pre / suf 查严格前驱与后继。
*/

struct Treap {
    struct Node {
        int ls = 0, rs = 0, siz = 0;
        ull pri = 0;
        ll val = 0;
    };
    V < Node > tr;
    int root = 0;
    mt19937 rng{712367821};

    Treap() { init(); }
    void init() { tr.assign(1, {}); root = 0; }
    int size() { return tr[root].siz; }
    void pull(int u) { tr[u].siz = tr[tr[u].ls].siz + tr[tr[u].rs].siz + 1; }

    void split(int u, ll x, int &a, int &b) {
        if (!u) { a = b = 0; return; }
        if (tr[u].val <= x) {
            a = u; split(tr[u].rs, x, tr[u].rs, b);
        } else {
            b = u; split(tr[u].ls, x, a, tr[u].ls);
        }
        pull(u);
    }

    int merge(int a, int b) {
        if (!a || !b) return a | b;
        if (tr[a].pri > tr[b].pri) {
            tr[a].rs = merge(tr[a].rs, b); pull(a); return a;
        }
        tr[b].ls = merge(a, tr[b].ls); pull(b); return b;
    }

    void insert(ll x) {
        int u = int(tr.size()), a, b;
        tr.push_back({0, 0, 1, rng(), x});
        split(root, x, a, b);
        root = merge(merge(a, u), b);
    }

    int erase(int u, ll x, bool &ok) {
        if (!u) return 0;
        if (tr[u].val == x) { ok = 1; return merge(tr[u].ls, tr[u].rs); }
        if (x < tr[u].val) tr[u].ls = erase(tr[u].ls, x, ok);
        else tr[u].rs = erase(tr[u].rs, x, ok);
        pull(u);
        return u;
    }

    bool erase(ll x) {
        bool ok = 0;
        root = erase(root, x, ok);
        return ok;
    }

    int rank(ll x) {
        int ans = 1, u = root;
        while (u) {
            if (tr[u].val < x) ans += tr[tr[u].ls].siz + 1, u = tr[u].rs;
            else u = tr[u].ls;
        }
        return ans;
    }

    bool kth(int k, ll &ans) {
        if (k < 1 || k > size()) return 0;
        int u = root;
        while (u) {
            int s = tr[tr[u].ls].siz;
            if (k == s + 1) { ans = tr[u].val; return 1; }
            if (k <= s) u = tr[u].ls;
            else k -= s + 1, u = tr[u].rs;
        }
        return 0;
    }

    bool pre(ll x, ll &ans) {
        bool ok = 0;
        for (int u = root; u;) {
            if (tr[u].val < x) ans = tr[u].val, ok = 1, u = tr[u].rs;
            else u = tr[u].ls;
        }
        return ok;
    }

    bool suf(ll x, ll &ans) {
        bool ok = 0;
        for (int u = root; u;) {
            if (tr[u].val > x) ans = tr[u].val, ok = 1, u = tr[u].ls;
            else u = tr[u].rs;
        }
        return ok;
    }
};

struct SeqTreap {
    struct Node {
        int ls = 0, rs = 0, siz = 0;
        ull pri = 0;
        ll val = 0, sum = 0;
        bool rev = 0;
    };
    V < Node > tr;
    int root = 0;
    mt19937 rng{712367821};

    SeqTreap() { init(); }
    SeqTreap(const V < ll > &a) { init(a); }
    void init() { tr.assign(1, {}); root = 0; }
    void init(const V < ll > &a) {
        init();
        for (int i = 1; i < int(a.size()); i ++) {
            int u = int(tr.size());
            tr.push_back({0, 0, 1, rng(), a[i], a[i], 0});
            root = merge(root, u);
        }
    }
    int size() { return tr[root].siz; }
    void pull(int u) {
        tr[u].siz = tr[tr[u].ls].siz + tr[tr[u].rs].siz + 1;
        tr[u].sum = tr[tr[u].ls].sum + tr[u].val + tr[tr[u].rs].sum;
    }
    void apply(int u) {
        if (!u) return;
        swap(tr[u].ls, tr[u].rs);
        tr[u].rev ^= 1;
    }
    void push(int u) {
        if (!tr[u].rev) return;
        apply(tr[u].ls); apply(tr[u].rs);
        tr[u].rev = 0;
    }

    void split(int u, int k, int &a, int &b) {
        if (!u) { a = b = 0; return; }
        push(u);
        if (tr[tr[u].ls].siz < k) {
            a = u; split(tr[u].rs, k - tr[tr[u].ls].siz - 1, tr[u].rs, b);
        } else {
            b = u; split(tr[u].ls, k, a, tr[u].ls);
        }
        pull(u);
    }

    int merge(int a, int b) {
        if (!a || !b) return a | b;
        if (tr[a].pri > tr[b].pri) {
            push(a); tr[a].rs = merge(tr[a].rs, b); pull(a); return a;
        }
        push(b); tr[b].ls = merge(a, tr[b].ls); pull(b); return b;
    }

    void insert(int pos, ll x) {
        int u = int(tr.size()), a, b;
        tr.push_back({0, 0, 1, rng(), x, x, 0});
        split(root, pos - 1, a, b);
        root = merge(merge(a, u), b);
    }

    void erase(int pos) {
        int a, b, c;
        split(root, pos - 1, a, b);
        split(b, 1, b, c);
        root = merge(a, c);
    }

    void reverse(int l, int r) {
        int a, b, c;
        split(root, l - 1, a, b);
        split(b, r - l + 1, b, c);
        apply(b);
        root = merge(merge(a, b), c);
    }

    ll query(int l, int r) {
        int a, b, c;
        split(root, l - 1, a, b);
        split(b, r - l + 1, b, c);
        ll ans = tr[b].sum;
        root = merge(merge(a, b), c);
        return ans;
    }

    ll at(int pos) { return query(pos, pos); }

    void dump(int u, V < ll > &res) {
        if (!u) return;
        push(u);
        dump(tr[u].ls, res);
        res.push_back(tr[u].val);
        dump(tr[u].rs, res);
    }
};

/*
Treap t; t.insert(3); t.insert(5); bool erased = t.erase(3);
ll x; if (t.kth(1, x)) cout << x;
SeqTreap s({0, 2, 5, 7});
s.reverse(1, 2); ll sum = s.query(1, 3), val = s.at(1);
*/
