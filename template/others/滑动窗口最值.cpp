/*
a[1 ~ n] 长度为 k 的滑动窗口最值，O(n)。
is_max = false 求最小值，true 求最大值。
返回 1-based 结果 ans[1 ~ n - k + 1]，ans[i] 对应 [i, i + k - 1]。
*/

template < class T > V < T > sliding_window(const V < T > &a, int k, bool is_max = false) {
    int n = int(a.size()) - 1;
    deque < int > q;
    V < T > ans(1);
    for (int i = 1; i <= n; i ++) {
        while (!q.empty() && q.front() <= i - k) q.pop_front();
        while (!q.empty() && (is_max ? a[q.back()] <= a[i] : a[q.back()] >= a[i]))
            q.pop_back();
        q.push_back(i);
        if (i >= k) ans.push_back(a[q.front()]);
    }
    return ans;
}

/*
auto low = sliding_window(a, k);
auto high = sliding_window(a, k, true);
*/
