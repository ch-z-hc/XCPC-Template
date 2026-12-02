// 将 a 数组离散化，key 是去重后的原值表，编号 k 的原值为 key[k - 1]，排名是 1-based。

#include <bits/stdc++.h>

#define V vector
using namespace std;

template < class T > V < int > discretize(const V < T > &a, V < T > &key) {
    V < T > values = a;
    sort(values.begin(), values.end());
    values.erase(unique(values.begin(), values.end()), values.end());

    V < int > id;
    id.reserve(a.size());
    for (const T &x : a)
        id.push_back(int(lower_bound(values.begin(), values.end(), x) - values.begin()) + 1);
    key.swap(values);
    return id;
}

/*
V < int > a{30, 10, 30}, key;
auto id = discretize(a, key);
*/
