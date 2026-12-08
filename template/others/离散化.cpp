// 离散化，支持汇总多组值；build 后 id(x) 返回 1-based 编号，val(k) 还原原值。O(m log m)。

template < class T = ll > struct Discretize {
    V < T > key;

    void clear() { key.clear(); }
    void add(T x) { key.push_back(x); }
    void build() {
        sort(key.begin(), key.end());
        key.erase(unique(key.begin(), key.end()), key.end());
    }
    int size() { return int(key.size()); }
    int id(T x) { return int(lower_bound(key.begin(), key.end(), x) - key.begin()) + 1; }
    T val(int k) { return key[k - 1]; }
};

/*
Discretize < ll > dc;
for (int i = 1; i <= n; i ++) dc.add(a[i]);
dc.build();
int rk = dc.id(a[1]); ll origin = dc.val(rk);
*/
