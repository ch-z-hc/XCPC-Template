/*
快速数论变换与多项式乘法，默认模 998244353（原根 3），低次系数在前且已取模。
变换长度须为 2 的幂（<= 2^23），mul 自动补长，O(n log n)。
*/

struct NTT {
    static const int mod = 998244353, G = 3;

    static int power(int a, int b) {
        int res = 1;
        for (; b; b >>= 1, a = 1ll * a * a % mod)
            if (b & 1) res = 1ll * res * a % mod;
        return res;
    }

    static void ntt(V < int > &a, bool inv = 0) {
        int n = int(a.size());
        if (inv && n > 1) reverse(a.begin() + 1, a.end());
        for (int i = 1, j = 0; i < n; i ++) {
            int bit = n >> 1;
            for (; j & bit; bit >>= 1) j ^= bit;
            j ^= bit;
            if (i < j) swap(a[i], a[j]);
        }
        static V < int > roots{0, 1};
        for (int k = int(roots.size()); k < n; k *= 2) {
            int w = power(G, (mod - 1) / (2 * k));
            roots.resize(2 * k);
            for (int j = k / 2; j < k; j ++) {
                roots[2 * j] = roots[j];
                roots[2 * j + 1] = 1ll * roots[j] * w % mod;
            }
        }
        for (int k = 1; k < n; k *= 2)
            for (int l = 0; l < n; l += 2 * k)
                for (int j = 0; j < k; j ++) {
                    int x = a[l + j], y = 1ll * a[l + k + j] * roots[k + j] % mod;
                    a[l + j] = x + y >= mod ? x + y - mod : x + y;
                    a[l + k + j] = x - y < 0 ? x - y + mod : x - y;
                }
        if (inv) {
            int iv = power(n, mod - 2);
            for (int &x : a) x = 1ll * x * iv % mod;
        }
    }

    static V < int > mul(V < int > a, V < int > b) {
        if (a.empty() || b.empty()) return {};
        int m = int(a.size() + b.size() - 1), n = 1;
        while (n < m) n <<= 1;
        a.resize(n); b.resize(n);
        ntt(a); ntt(b);
        for (int i = 0; i < n; i ++) a[i] = 1ll * a[i] * b[i] % mod;
        ntt(a, 1);
        a.resize(m);
        return a;
    }
};
const int NTT::mod, NTT::G;

/*
auto c = NTT::mul({1, 2}, {3, 4});
*/
