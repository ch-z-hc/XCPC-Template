/*
查询两个版本的多重集之差中与 x 的最大异或值。左版本必须是右版本的子集（含重数）。
插入和查询 O(64)，每次插入新建 65 个节点。merge 求多重集之和并保留两个版本，
时间和新建节点数与两棵树的重合节点数成正比。每个版本的总重数须能用 ull 表示。
根 0 为空版本，init 清空所有版本。版本差为空时 max_xor 返回 false。
*/

#include <bits/stdc++.h>

#define V vector
typedef unsigned long long ull;
using namespace std;

struct PXorTrie {
    struct Node {
        array < int, 2 > ch{};
        ull cnt = 0;
    };
    V < Node > tr;

    PXorTrie() { init(); }
    void init() { tr.assign(1, {}); }

    int insert(int p, ull x) {
        int root = int(tr.size());
        tr.push_back(tr[p]);
        tr[root].cnt ++;
        int u = root;
        for (int i = 63; i >= 0; i --) {
            int b = int(x >> i & 1), v = int(tr.size());
            p = tr[p].ch[b];
            tr.push_back(tr[p]);
            tr[v].cnt ++;
            tr[u].ch[b] = v;
            u = v;
        }
        return root;
    }

    int merge(int a, int b) {
        if (!a || !b) return a | b;
        int u = int(tr.size());
        tr.emplace_back();
        tr[u].cnt = tr[a].cnt + tr[b].cnt;
        for (int i = 0; i < 2; i ++) tr[u].ch[i] = merge(tr[a].ch[i], tr[b].ch[i]);
        return u;
    }

    bool max_xor(int left, int right, ull x, ull &ans) {
        if (tr[left].cnt == tr[right].cnt) return false;
        ans = 0;
        for (int i = 63; i >= 0; i --) {
            int b = int(x >> i & 1), c = b ^ 1;
            if (tr[tr[right].ch[c]].cnt > tr[tr[left].ch[c]].cnt)
                ans |= 1ull << i;
            else
                c = b;
            left = tr[left].ch[c]; right = tr[right].ch[c];
        }
        return true;
    }
};

/*
PXorTrie trie; int a = trie.insert(0, 5), b = trie.insert(a, 9);
int both = trie.merge(a, b);
ull ans; if (trie.max_xor(a, b, 2, ans)) cout << ans;
trie.init();
*/
