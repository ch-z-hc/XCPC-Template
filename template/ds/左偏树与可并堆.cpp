/*
可合并小根堆，根 0 为空，同值按节点编号出堆。只合并不相交的堆，只对非空堆取顶或弹出。
建单点堆 O(1)，取顶 O(1)，合并与弹出 O(log n)。merge / pop 均返回新根。
*/

struct LeftistHeap {
    struct Node {
        ll val = 0;
        int ls = 0, rs = 0, dis = 0;
    };
    V < Node > tr;

    LeftistHeap() { init(); }
    void init() {
        tr.assign(1, {});
        tr[0].dis = -1;
    }

    int make(ll val) {
        tr.push_back({val, 0, 0, 0});
        return int(tr.size()) - 1;
    }

    int push(int root, ll val) { return merge(root, make(val)); }
    ll top(int root) { return tr[root].val; }

    int merge(int u, int v) {
        if (!u || !v) return u | v;
        if (tr[u].val > tr[v].val || (tr[u].val == tr[v].val && u > v)) swap(u, v);
        tr[u].rs = merge(tr[u].rs, v);
        if (tr[tr[u].ls].dis < tr[tr[u].rs].dis) swap(tr[u].ls, tr[u].rs);
        tr[u].dis = tr[tr[u].rs].dis + 1;
        return u;
    }

    int pop(int root) {
        int ans = merge(tr[root].ls, tr[root].rs);
        tr[root].ls = tr[root].rs = tr[root].dis = 0;
        return ans;
    }
};

/*
LeftistHeap heap;
int a = heap.make(7), b = heap.make(3);
a = heap.merge(a, b); a = heap.push(a, 5);
ll x = heap.top(a); a = heap.pop(a);
*/
