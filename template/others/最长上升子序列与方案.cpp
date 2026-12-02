// 求 a[1 ~ n] 的最长严格递增或非递减子序列，O(n log n)。返回一组原数组下标。

#include <bits/stdc++.h>

#define V vector
using namespace std;

template < class T > V < int > lis(const V < T > &a, bool strict = true) {
    V < int > pos, pre(a.size());
    auto cmp = [&](int x, int y) { return a[x] < a[y]; };
    for (int i = 1; i < int(a.size()); i ++) {
        auto it = strict ? lower_bound(pos.begin(), pos.end(), i, cmp)
                         : upper_bound(pos.begin(), pos.end(), i, cmp);
        if (it != pos.begin()) pre[i] = it[-1];
        if (it == pos.end()) pos.push_back(i);
        else *it = i;
    }
    for (int k = int(pos.size()) - 1; k > 0; k --) pos[k - 1] = pre[pos[k]];
    return pos;
}

// auto ids = lis(a); auto nondecreasing = lis(a, false);
