/*
生成排列：iota(a.begin(), a.end(), 1); shuffle(a.begin(), a.end(), rng);
生成串：string s(n, 'x');
生成树：对 i = 2 ~ n 连边 (i, rnd(1, i - 1))。
*/

#include <bits/stdc++.h>

typedef long long ll;

using namespace std;

mt19937_64 rng(chrono::steady_clock::now().time_since_epoch().count());

ll rnd(ll l, ll r) {
    return uniform_int_distribution < ll >(l, r)(rng);
}

int main() {
    int n = rnd(1, 10);
    cout << n << '\n';
    for (int i = 1; i <= n; i ++) {
        cout << rnd(1, 100) << " \n"[i == n];
    }
}
