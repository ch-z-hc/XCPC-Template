#include <bits/stdc++.h>

#define V vector
#define fi first
#define se second
#define pii pair < int, int >

typedef long long ll;

const int mod = 1000000007;

using namespace std;

template < class T > bool chkmin(T &a, const T &b) { return b < a ? a = b, 1 : 0; }
template < class T > bool chkmax(T &a, const T &b) { return a < b ? a = b, 1 : 0; }
template < class T > void add(T &x, T y) { if (x >= mod - y) x -= mod - y; else x += y; }
template < class T > void sub(T &x, T y) { x = x < y ? mod - (y - x) : x - y; }

void solve() {

}

int main() {
    ios::sync_with_stdio(0);
    cin.tie(0);
    int t = 1;
    while (t --) solve();
    return 0;
}
