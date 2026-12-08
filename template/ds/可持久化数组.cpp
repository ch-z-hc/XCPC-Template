/*
支持在任意旧版本上单点赋值与查询，数组 1-based。
建树 O(n)，修改与查询 O(log n)，每次修改新增 O(log n) 个节点。
*/

struct PArray {
    struct Node {
        int ls = 0, rs = 0;
        ll val = 0;
    };
    int n = 0, root = 0;
    V < Node > tr;

    PArray() {}
    PArray(int n_) { init(n_); }
    PArray(const V < ll > &a) { init(a); }

    int build(int l, int r, const V < ll > &a) {
        int p = int(tr.size());
        tr.push_back({});
        if (l == r) {
            tr[p].val = a[l];
            return p;
        }
        int mid = (l + r) / 2;
        tr[p].ls = build(l, mid, a);
        tr[p].rs = build(mid + 1, r, a);
        return p;
    }

    void init(int n_) {
        V < ll > a(max(0, n_) + 1, 0);
        init(a);
    }

    void init(const V < ll > &a) {
        n = max(0, int(a.size()) - 1);
        tr.assign(1, {});
        root = n ? build(1, n, a) : 0;
    }

    int modify(int p, int l, int r, int pos, ll val) {
        int q = int(tr.size());
        tr.push_back(Node(tr[p]));
        if (l == r) {
            tr[q].val = val;
            return q;
        }
        int mid = (l + r) / 2;
        if (pos <= mid) tr[q].ls = modify(tr[p].ls, l, mid, pos, val);
        else tr[q].rs = modify(tr[p].rs, mid + 1, r, pos, val);
        return q;
    }

    ll query(int p, int l, int r, int pos) {
        if (l == r) return tr[p].val;
        int mid = (l + r) / 2;
        if (pos <= mid) return query(tr[p].ls, l, mid, pos);
        return query(tr[p].rs, mid + 1, r, pos);
    }

    int modify(int p, int pos, ll val) { return modify(p, 1, n, pos, val); }
    ll query(int p, int pos) { return query(p, 1, n, pos); }
};

/*
PArray st({0, 3, 1, 4});
int p = st.modify(st.root, 2, 9);
ll old = st.query(st.root, 2), now = st.query(p, 2);
*/
