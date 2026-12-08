#include "../contest_types.hpp"
#include "../../../template/ds/李超线段树.cpp"

// 动态开点整数李超线段树回归：大值域直线与线段最大值查询。
int main() {
    LiChao tree(-1000000000, 1000000000);
    tree.add_line(1, 10);
    tree.add_seg(1, 24, 2, -5);
    ll v1 = tree.query(24), v2 = tree.query(-100);
    return !(v1 == 43 && v2 == -90);
}
