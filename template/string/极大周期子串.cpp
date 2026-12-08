/*
依赖「后缀数组」。枚举极大周期子串 runs，时间 O(n log n)，支持任意字节。
返回 {最小周期, l, r}（0-based 半开区间 [l, r)，长度 >= 2p 且左右无法延长），有序去重。
*/

V < array < int, 3 > > runs(const string &s) {
    int n = int(s.size());
    if (n < 2) return {};
    SA sa(s), rsa(string(s.rbegin(), s.rend()));
    string inv = s;
    for (char &c : inv) c = char(255 - (unsigned char)c);
    SA isa(inv);
    V < array < int, 3 > > ans;
    for (auto *cur : {&sa.rk, &isa.rk}) {
        V < int > st{n};
        for (int i = n - 1; i >= 0; i --) {
            while (st.back() != n && (*cur)[st.back()] > (*cur)[i]) st.pop_back();
            int j = st.back();
            if (j != n) {
                int p = j - i, right = sa.lcp(i, j);
                int left = i ? rsa.lcp(n - i, n - j) : 0;
                if (left + right >= p) ans.push_back({p, i - left, j + right});
            }
            st.push_back(i);
        }
    }
    sort(ans.begin(), ans.end());
    ans.erase(unique(ans.begin(), ans.end()), ans.end());
    return ans;
}

// auto res = runs("ababab");
