/*
大字符集 AC 自动机，字符范围为 [0, sigma)，持久化线段树共享失配转移。根为 1，空节点为 0。
模式总长 n、文本长 m，建表 O(n log sigma)，匹配计数 O(m log sigma + n)。
insert 返回终点节点编号，count 返回各节点匹配次数。
*/

struct SparseAC {
    struct Node {
        map < int, int > ch;
        int fail = 0, root = 0;
    };
    struct Seg { int ls = 0, rs = 0, v = 0; };

    int sigma = 0;
    V < Node > tr;
    V < Seg > seg;
    V < int > ord;

    SparseAC(int sigma_ = 0) { init(sigma_); }

    void init(int sigma_) {
        sigma = sigma_;
        clear();
    }

    void clear() {
        tr.assign(2, {});
        seg.clear(); ord.clear();
    }

    int insert(const V < int > &a) {
        int u = 1;
        for (int c : a) {
            int v = tr[u].ch[c];
            if (!v) {
                tr[u].ch[c] = v = int(tr.size());
                tr.push_back({});
            }
            u = v;
        }
        return u;
    }

    int set_edge(int p, int l, int r, int c, int v) {
        int q = int(seg.size());
        seg.push_back(Seg(seg[p]));
        if (l == r) seg[q].v = v;
        else {
            int mid = l + (r - l) / 2;
            if (c <= mid) seg[q].ls = set_edge(seg[p].ls, l, mid, c, v);
            else seg[q].rs = set_edge(seg[p].rs, mid + 1, r, c, v);
        }
        return q;
    }

    int step(int u, int c) {
        int p = tr[u].root, l = 0, r = sigma - 1;
        while (p && l < r) {
            int mid = l + (r - l) / 2;
            if (c <= mid) p = seg[p].ls, r = mid;
            else p = seg[p].rs, l = mid + 1;
        }
        return p ? seg[p].v : 1;
    }

    void build() {
        ord = {1};
        seg.assign(1, {});
        for (int i = 0; i < int(ord.size()); i ++) {
            int u = ord[i], f = tr[u].fail;
            tr[u].root = u == 1 ? 0 : tr[f].root;
            for (auto [c, v] : tr[u].ch) {
                tr[v].fail = u == 1 ? 1 : step(f, c);
                tr[u].root = set_edge(tr[u].root, 0, sigma - 1, c, v);
                ord.push_back(v);
            }
        }
    }

    V < ll > count(const V < int > &s) {
        V < ll > cnt(tr.size());
        int u = 1;
        for (int c : s) cnt[u = step(u, c)] ++;
        for (int i = int(ord.size()) - 1; i > 0; i --)
            cnt[tr[ord[i]].fail] += cnt[ord[i]];
        return cnt;
    }
};

/*
SparseAC ac(1000000000); int u = ac.insert({17, 910});
ac.build(); int v = ac.step(1, 17);
ll hits = ac.count({17, 910, 17, 910})[u];
*/
