#include "../contest_types.hpp"
#include "../../../template/ds/李超线段树.cpp"

// 动态开点纯整数李超树验证入口：首行 L R q；
// 0 x 查询；1 k b 插直线；2 l r k b 插线段。
int main() {
    ios::sync_with_stdio(0); cin.tie(0);
    ll L, R; int q;
    if (!(cin >> L >> R >> q)) return 0;
    LiChao tree(L, R);
    while (q --) {
        int op; cin >> op;
        if (op == 0) {
            ll x; cin >> x;
            cout << tree.query(x) << '\n';
        } else if (op == 1) {
            ll k, b; cin >> k >> b;
            tree.add_line(k, b);
        } else {
            ll l, r, k, b; cin >> l >> r >> k >> b;
            tree.add_seg(l, r, k, b);
        }
    }
    return 0;
}
