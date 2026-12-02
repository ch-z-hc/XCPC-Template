// 传入正模数，两项均在 [0, mod) 内。

template < class T > void add(T &x, T y, T mod) {
    if (x >= mod - y) x -= mod - y;
    else x += y;
}
template < class T > void sub(T &x, T y, T mod) {
    x = x < y ? mod - (y - x) : x - y;
}

/*
int x = 6; add(x, 3, 7); sub(x, 4, 7);
*/
