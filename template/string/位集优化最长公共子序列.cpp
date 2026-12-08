// 位并行求任意字节串的最长公共子序列长度，时间 O(|s| |t| / 64)，空间 O(|t|)。

int bitset_lcs(const string &s, const string &t) {
    int m = (int(t.size()) + 63) / 64;
    if (!m || s.empty()) return 0;
    V < V < ull > > mask(256, V < ull >(m));
    for (int i = 0; i < int(t.size()); i ++)
        mask[(unsigned char)t[i]][i >> 6] |= 1ull << (i & 63);
    V < ull > d(m);
    for (unsigned char c : s) {
        ull carry = 1, borrow = 0;
        for (int i = 0; i < m; i ++) {
            ull old = d[i], x = old | mask[c][i], y = (old << 1) | carry;
            carry = old >> 63;
            ull z = x - y - borrow;
            ull nb = x < y || (borrow && x == y);
            d[i] = x & ~z;
            borrow = nb;
        }
    }
    int ans = 0;
    for (ull x : d) ans += __builtin_popcountll(x);
    return ans;
}

// int ans = bitset_lcs(s, t);
