# 原题与验证题索引

索引覆盖 `template/` 下全部 177 个 C++ 片段。2026-11-27 对照 Calculatelove 参考库补入 25 篇，功能参考链接固定到核对时的提交。

这里的链接包括原题题面、公开模板题和算法参考，不表示代码抄自该题，也不把通用算法强行归到某一道“最初原题”。洛谷收录的历史比赛题保留题目来源；Library Checker 使用其官方题面与数据仓库。

“直接”仍需写输入输出、转换下标与区间；“应用”还需题目建模或统计逻辑；“部分”表示题目与模板只有部分能力相同，不能直接声称能通过整题。`常用定义.cpp` 是辅助定义，没有独立原题。

验证链接不等于通过记录。本轮实际测试和限制见 [AUDIT.md](AUDIT.md)，每个文件对应的本地测试入口及源码哈希由 `check_sources.py` 记录。

## 数据结构

| 文件 | 原题 / 验证题 | 对应关系与注意事项 |
| --- | --- | --- |
| `template/ds/区间集合与最小未出现数.cpp` | [Nyaan Segment Set](https://nyaannyaan.github.io/library/data-structure/segment-set.hpp) | 算法参考；维护整数半开区间的并、删除和 mex，不是逐段赋值 ODT。 |
| `template/ds/整体加一与集合异或和.cpp` | [01 trie 维护集合异或和](https://github.com/Calculatelove/cp-library-v4-LaTeX/blob/b71bfa3eed658bfcad33278badcf61fe3ab44ec3/contents/0x20%20%E5%AD%97%E7%AC%A6%E4%B8%B2/code/0x22%2001%20trie%20%E7%BB%B4%E6%8A%A4%E9%9B%86%E5%90%88%E5%BC%82%E6%88%96%E5%92%8C.cpp) | 本地验证见 `reference_string_random.cpp`。 |
| `template/ds/仿射线段树.cpp` | [Range Affine Range Sum](https://judge.yosupo.jp/problem/range_affine_range_sum)、[P3373 线段树 2](https://www.luogu.com.cn/problem/P3373) | 直接；闭区间与半开区间需转换，模数显式传入。 |
| `template/ds/单侧最值线段树.cpp` | [AOJ DSL_2_H RMQ and RAQ](https://judge.u-aizu.ac.jp/onlinejudge/description.jsp?id=DSL_2_H)、[ABC196 E Filters](https://atcoder.jp/contests/abc196/tasks/abc196_e) | 前者对应区间加与最小值查询，后者涉及加法和逐项取最值的复合。两种方向均由 `add_min_max_seg_random.cpp` 对拍。 |
| `template/ds/区间加与截断线段树.cpp` | [ABC196 E Filters](https://atcoder.jp/contests/abc196/tasks/abc196_e) | 应用；题目对全部查询值做同一串变换，模板扩展为区间修改和最值查询。本地见 `clamp_seg_random.cpp`。 |
| `template/ds/可持久化二进制字典树.cpp` | [P4735 最大异或和](https://www.luogu.com.cn/problem/P4735) | 应用；保存前缀异或值的历史根，将询问转为两个前缀版本之差；不是任意两棵无关树的差。 |
| `template/ds/二维最近邻.cpp` | [CGAL Spatial Searching](https://doc.cgal.org/latest/Spatial_searching/index.html) | 算法参考；静态二维最近邻与矩形计数，随机数据对照直接枚举，不声称在线通过。 |
| `template/ds/并查集.cpp` | [Unionfind](https://judge.yosupo.jp/problem/unionfind) | 直接；题目 0-based，模板 1-based。 |
| `template/ds/树状数组.cpp` | [Point Add Range Sum](https://judge.yosupo.jp/problem/point_add_range_sum)、[P3374 树状数组 1](https://www.luogu.com.cn/problem/P3374) | 直接；单点加与区间和。 |
| `template/ds/二维树状数组.cpp` | [Point Add Rectangle Sum](https://judge.yosupo.jp/problem/point_add_rectangle_sum) | 直接；须预先收集所有更新坐标，题面半开矩形转闭矩形。 |
| `template/ds/无旋平衡树.cpp` | [P3369 普通平衡树](https://www.luogu.com.cn/problem/P3369)、[Range Reverse Range Sum](https://judge.yosupo.jp/problem/range_reverse_range_sum) | 分别对应 `Treap` 与 `SeqTreap`；删除只删一份，区间下标需转换。 |
| `template/ds/动态树.cpp` | [Dynamic Tree Vertex Add Path Sum](https://judge.yosupo.jp/problem/dynamic_tree_vertex_add_path_sum) | 直接；题目点权增量需转为 `modify` 的新点权。 |
| `template/ds/李超线段树.cpp` | [P4097 李超线段树 / HEOI2013 Segment](https://www.luogu.com.cn/problem/P4097) | 整数端点直接对应；已修复数学同值编号判定，另需在线解码。浮点调用仍不能保证精确判等。 |
| `template/ds/左偏树与可并堆.cpp` | [P3377 左偏树 / 可并堆](https://www.luogu.com.cn/problem/P3377) | 应用；合并和删除返回新根；题目按任意编号查所在堆，需另配并查集与删除标记。 |
| `template/ds/动态开点线段树合并与分裂.cpp` | [P5494 线段树分裂](https://www.luogu.com.cn/problem/P5494) | 直接；合并、分裂会消耗原树，不能共享非空节点。 |
| `template/ds/主席树.cpp` | [Range Kth Smallest](https://judge.yosupo.jp/problem/range_kth_smallest)、[P3834 静态区间第 k 小](https://www.luogu.com.cn/problem/P3834) | 直接；模板区间与 k 均为 1-based。不是任意单点改值版本。 |
| `template/ds/可持久化数组.cpp` | [P3919 可持久化线段树 1 / 可持久化数组](https://www.luogu.com.cn/problem/P3919) | 直接；已读取官方题面。调用者保存各版本根，查询产生的新版本复用被查询根；与静态区间第 k 小的主席树分开。 |
| `template/ds/线段树分治.cpp` | [P2147 洞穴勘测](https://www.luogu.com.cn/problem/P2147) | 将每条边的存活时间加入线段树，用可撤销并查集回答连通性查询。 |
| `template/ds/可撤销并查集.cpp` | [Persistent Unionfind](https://judge.yosupo.jp/problem/persistent_unionfind) | 应用；需离线建立版本树，递归进入时合并、退出时回滚，并非在线持久化 DSU。 |
| `template/ds/线段树与树上二分.cpp` | [P3372 线段树 1](https://www.luogu.com.cn/problem/P3372)、[ACL Segtree](https://github.com/atcoder/ac-library/blob/master/document_en/segtree.md) | 前者对应区间加、区间和；阈值搜索与第 k 个另做扫描对拍，`kth` 要求元素非负；所有中间结果须不溢出 `ll`。 |
| `template/ds/吉司机线段树.cpp` | [Range Chmin Chmax Add Range Sum](https://judge.yosupo.jp/problem/range_chmin_chmax_add_range_sum) | 直接；题目为 0-based 半开区间，模板为 1-based 闭区间；另提供最小值与最大值查询。 |
| `template/ds/带权与异或并查集.cpp` | [AOJ DSL_1_B Weighted Union Find Trees](https://judge.u-aizu.ac.jp/onlinejudge/description.jsp?id=DSL_1_B) | 对应差值版 `WDSU`，方向为 `value[v] - value[u]`；异或版另由随机约束对拍覆盖。不是模意义下的势能 DSU。 |
| `template/ds/二进制字典树.cpp` | [P4551 最长异或路径](https://www.luogu.com.cn/problem/P4551) | 应用；先求根到各点的路径异或值，再插入、查询。模板返回最大异或值，不能直接套求最小值的 `set_xor_min`。 |

## 图论

| 文件 | 原题 / 验证题 | 对应关系与注意事项 |
| --- | --- | --- |
| `template/graph/函数图分解与跳跃.cpp` | [Nyaan Functional Graph](https://nyaannyaan.github.io/library/graph/functional-graph.hpp) | 算法参考；每点出度为 1，提供环分解、跳跃和最少到达步数；随机真值直接沿出边走。 |
| `template/graph/二分图匹配.cpp` | [Bipartite Matching](https://judge.yosupo.jp/problem/bipartitematching)、[P3386 二分图最大匹配](https://www.luogu.com.cn/problem/P3386) | 直接；Kuhn 适合中小规模，大规模优先 `HopcroftKarp`。 |
| `template/graph/第几短游走.cpp` | [K Shortest Walk](https://judge.yosupo.jp/problem/k_shortest_walk) | 直接能力；按边序列计数，允许重复顶点与零权环，源汇相同时包含空游走；非简单路径。 |
| `template/graph/上下界最小费用流.cpp` | [Minimum Cost b-flow](https://judge.yosupo.jp/problem/min_cost_b_flow) | 部分；计算最小费用和各边流量，不输出题目要求的对偶势；先复制 势能最短路费用流.cpp。 |
| `template/graph/支配树.cpp` | [Dominator Tree](https://judge.yosupo.jp/problem/dominatortree) | 直接；题目下标需转换，根和不可达点的输出约定需转换。 |
| `template/graph/一般图最大权匹配.cpp` | [General Weighted Matching](https://judge.yosupo.jp/problem/general_weighted_matching) | 直接；最大总权而非最大基数优先，自环和非正权忽略，重边保留最大权。 |
| `template/graph/最大团与最大独立集.cpp` | [Maximum Independent Set](https://judge.yosupo.jp/problem/maximum_independent_set) | 直接；另提供最大团，指数时间，实际规模取决于图结构。 |
| `template/graph/桥.cpp` | [AOJ GRL_3_B Bridges](https://judge.u-aizu.ac.jp/onlinejudge/description.jsp?id=GRL_3_B) | 直接；输出格式需要按题目排序端点。 |
| `template/graph/点分治.cpp` | [P4178 Tree](https://www.luogu.com.cn/problem/P4178) | 直接；统计距离不超过 k 的无序不同点对，要求非负边权。不是直接查询距离恰好为 k 的接口。 |
| `template/graph/点分树.cpp` | [P6329 点分树 / 震波](https://www.luogu.com.cn/problem/P6329) | 直接能力；已读取官方题面。build 后用 modify 加入初始点权；赋值转为差量，另补题目要求的在线异或解码。模板支持非负边权及负点权。 |
| `template/graph/割点.cpp` | [P3388 割点](https://www.luogu.com.cn/problem/P3388) | 直接；图不保证连通。 |
| `template/graph/差分约束.cpp` | [P5960 差分约束](https://www.luogu.com.cn/problem/P5960) | 直接；`add(u, v, w)` 表示 `x[u] - x[v] <= w`。 |
| `template/graph/堆优化最短路.cpp` | [AOJ GRL_1_A Single Source Shortest Path](https://judge.u-aizu.ac.jp/onlinejudge/description.jsp?id=GRL_1_A)、[Shortest Path](https://judge.yosupo.jp/problem/shortest_path) | 前者直接；后者还要求恢复路径，模板仅提供距离，需另存前驱。边权必须非负。 |
| `template/graph/最大流.cpp` | [P3376 网络最大流](https://www.luogu.com.cn/problem/P3376) | 直接；源汇不同，容量与总流量遵守源码数值限制。 |
| `template/graph/有向图欧拉路.cpp` | [Eulerian Trail (Directed)](https://judge.yosupo.jp/problem/eulerian_trail_directed) | 部分；模板返回顶点序列，题面还要边编号，可按相邻顶点从重边桶取边。不是字典序最小欧拉路。 |
| `template/graph/最小树形图.cpp` | [P4716 最小树形图](https://www.luogu.com.cn/problem/P4716)、[Directed MST](https://judge.yosupo.jp/problem/directedmst) | 前者直接；后者部分，模板只返回最优权值，不恢复父亲。现有官方数据验证只核对权值。 |
| `template/graph/树上启发式合并.cpp` | [CF 600E Lomsat gelral](https://codeforces.com/problemset/problem/600/E) | 应用；需补全加点、删点、记录答案函数，自行维护众数频率及颜色和。 |
| `template/graph/离线动态连通性.cpp` | [P2147 SDOI2008 洞穴勘测](https://www.luogu.com.cn/problem/P2147)、[LOJ 121 动态图连通性](https://loj.ac/p/121) | 前者可离线适配，森林是一般图的子集；已核对其题面。后者原站返回错误，没有冒充已读取题面。 |
| `template/graph/边双连通分量.cpp` | [Two-Edge-Connected Components](https://judge.yosupo.jp/problem/two_edge_connected_components) | 直接；顶点、分量下标与输出格式需转换。 |
| `template/graph/圆方树.cpp` | [P4320 道路相遇](https://www.luogu.com.cn/problem/P4320) | 应用；先用 VBCC 求点双，再构造广义圆方树；题目还需 LCA 和路径上的圆点计数，包含端点。 |
| `template/graph/边双缩点树.cpp` | [P2860 USACO06JAN Redundant Paths](https://www.luogu.com.cn/problem/P2860) | 应用；先用 EBCC 缩点，再统计桥树叶子；题目原图连通，需补叶子配对计数。 |
| `template/graph/重构树.cpp` | [P2245 星际导航](https://www.luogu.com.cn/problem/P2245) | 直接；默认递增建树求路径最大边权的最小值，query 返回 false 时输出 impossible。模板另支持递减建树。 |
| `template/graph/长链剖分与祖先查询.cpp` | [P5903 树上 k 级祖先](https://www.luogu.com.cn/problem/P5903) | 直接祖先查询；题目给父亲数组，需转为无向边，另补随机询问生成与校验和。越过根返回 0。 |
| `template/graph/最小割树.cpp` | [P3329 ZJOI2011 最小割](https://www.luogu.com.cn/problem/P3329)、[KACTL GomoryHu](https://github.com/kth-competitive-programming/kactl/blob/main/content/graph/GomoryHu.h) | 应用；复用 Dinic 构造任意两点最小割树，题目还需统计最小割不超过给定值的无序点对数。 |
| `template/graph/欧拉序最近公共祖先.cpp` | [Lowest Common Ancestor](https://judge.yosupo.jp/problem/lca) | 直接；欧拉序 + ST，注意根及下标。 |
| `template/graph/全源最短路.cpp` | [AOJ GRL_1_C All Pairs Shortest Path](https://judge.u-aizu.ac.jp/onlinejudge/description.jsp?id=GRL_1_C) | 直接；重边取最小，初始化对角与 `inf`，负环时不使用距离。 |
| `template/graph/一般图匹配.cpp` | [Matching on General Graph](https://judge.yosupo.jp/problem/general_matching) | 直接；无权一般图最大匹配，不是带权带花树。 |
| `template/graph/全局最小割.cpp` | [P5632 Stoer-Wagner](https://www.luogu.com.cn/problem/P5632) | 直接；无向非负边权，全局最小割，不是有向图最小割。 |
| `template/graph/树链剖分.cpp` | [Vertex Add Path Sum](https://judge.yosupo.jp/problem/vertex_add_path_sum)、[P3384 树链剖分](https://www.luogu.com.cn/problem/P3384) | 应用；只提供剖分、路径区间和子树区间，需配合 Fenwick / 线段树。 |
| `template/graph/分层增广二分图匹配.cpp` | [Bipartite Matching](https://judge.yosupo.jp/problem/bipartitematching) | 直接；最小点覆盖要在最大匹配之后调用 `cover`。 |
| `template/graph/重赋权全源最短路.cpp` | [P5905 全源最短路（Johnson）](https://www.luogu.com.cn/problem/P5905) | 直接能力；题目最后还需按不可达规则计算加权校验和。 |
| `template/graph/二分图最大权匹配.cpp` | [Assignment Problem](https://judge.yosupo.jp/problem/assignment) | 直接；题目求最小费用、模板求最大权，输入边权取负后使用。 |
| `template/graph/最小生成树.cpp` | [Minimum Spanning Tree](https://judge.yosupo.jp/problem/minimum_spanning_tree)、[P3366 最小生成树](https://www.luogu.com.cn/problem/P3366) | 直接；不连通时 `ok` 为 false，不能把森林权值当生成树答案。 |
| `template/graph/倍增最近公共祖先.cpp` | [Lowest Common Ancestor](https://judge.yosupo.jp/problem/lca) | 直接；倍增，树必须连通。 |
| `template/graph/上下界网络流.cpp` | [P5192 Shoot the Bullet](https://www.luogu.com.cn/problem/P5192)、[LOJ 115 无源汇上下界可行流](https://loj.ac/p/115)、[LOJ 116 有源汇上下界最大流](https://loj.ac/p/116) | 前者为建模应用，已核对题面；后两题直接对应循环流与有源汇流，原站抓取受限，不列入已跑公开数据题。 |
| `template/graph/势能最短路费用流.cpp` | [P3381 最小费用最大流](https://www.luogu.com.cn/problem/P3381) | 直接；要求无负环，流量、距离、势能、费用及全部中间量须能用 `ll` 表示。不能验证 UOJ 487 的负环能力。 |
| `template/graph/换根动态规划与距离和.cpp` | [CSES Tree Distances II](https://cses.fi/problemset/task/1133) | 直接；本模板具体求每个点到所有点的距离和，不是任意状态的通用换根框架。 |
| `template/graph/容量缩放费用流.cpp` | [UOJ 487 最小费用最大流](https://uoj.ac/problem/487) | 直接；包含不与源汇连通的负环费用。 |
| `template/graph/强连通分量.cpp` | [Strongly Connected Components](https://judge.yosupo.jp/problem/scc) | 直接；Tarjan 出栈编号是逆拓扑顺序，题目要求的拓扑顺序需反转。 |
| `template/graph/最小斯坦纳树.cpp` | [P6192 最小斯坦纳树](https://www.luogu.com.cn/problem/P6192) | 直接；已读取官方题面。无向非负图、少量关键点，返回最小边权和，不恢复边集；关键点去重，不连通返回 -1。 |
| `template/graph/拓扑排序.cpp` | [AOJ GRL_4_B Topological Sort](https://judge.u-aizu.ac.jp/onlinejudge/description.jsp?id=GRL_4_B) | 直接；返回顺序，空结果的含义按源码区分。 |
| `template/graph/树的直径.cpp` | [CSES Tree Diameter](https://cses.fi/problemset/task/1131)、[Tree Diameter](https://judge.yosupo.jp/problem/tree_diameter) | 前者直接；后者还需完整路径恢复。模板返回端点与长度，两次 DFS 要求非负边权。 |
| `template/graph/二元可满足性.cpp` | [Two SAT](https://judge.yosupo.jp/problem/two_sat)、[P4782 2-SAT](https://www.luogu.com.cn/problem/P4782) | 直接；布尔字面量的正负语义、编号需转换。 |
| `template/graph/无向图欧拉路.cpp` | [Eulerian Trail (Undirected)](https://judge.yosupo.jp/problem/eulerian_trail_undirected) | 部分；返回顶点序列，题面边编号需从无向重边桶恢复。 |
| `template/graph/点双连通分量.cpp` | [Biconnected Components](https://judge.yosupo.jp/problem/biconnected_components) | 直接；割点可同时属于多个分量，不能当作每点唯一分量编号。 |
| `template/graph/虚树.cpp` | [P2495 虚树 / SDOI2011 消耗战](https://www.luogu.com.cn/problem/P2495) | 应用；模板只构造虚树及距离。题目需原树路径最小边权与虚树 DP，距离不能代替最小边权。 |
| `template/graph/零一最短路.cpp` | [AtCoder ABC077 D Small Multiple](https://atcoder.jp/contests/abc077/tasks/arc084_b) | 应用；构造余数图，边权只能为 0 / 1，起点代价另算。 |

## 数学

| 文件 | 原题 / 验证题 | 对应关系与注意事项 |
| --- | --- | --- |
| `template/math/等距拉格朗日插值.cpp` | [Nyaan Equidistant Interpolation](https://nyaannyaan.github.io/library/fps/lagrange-interpolation-point.hpp) | 算法参考；连续整数采样，质数模数且采样数小于模数，与任意点插值分开。 |
| `template/math/高精度整数与分数.cpp` | [高精度](https://github.com/Calculatelove/cp-library-v4-LaTeX/blob/b71bfa3eed658bfcad33278badcf61fe3ab44ec3/contents/0x10%20%E5%9F%BA%E7%A1%80/code/0x11%20%E9%AB%98%E7%B2%BE%E5%BA%A6.cpp) | 本地验证见 `reference_basic_random.cpp`。 |
| `template/math/宽整数模乘.cpp` | [快速乘（i128）](https://github.com/Calculatelove/cp-library-v4-LaTeX/blob/b71bfa3eed658bfcad33278badcf61fe3ab44ec3/contents/0x10%20%E5%9F%BA%E7%A1%80/code/0x12%20%E5%BF%AB%E9%80%9F%E4%B9%98%EF%BC%88i128%EF%BC%89.cpp) | 本地验证见 `reference_basic_random.cpp`。 |
| `template/math/固定底数快速幂.cpp` | [光速幂](https://github.com/Calculatelove/cp-library-v4-LaTeX/blob/b71bfa3eed658bfcad33278badcf61fe3ab44ec3/contents/0x10%20%E5%9F%BA%E7%A1%80/code/0x12%20%E5%85%89%E9%80%9F%E5%B9%82.cpp) | 本地验证见 `reference_basic_random.cpp`。 |
| `template/math/二进制最大公约数与位筛.cpp` | [埃氏筛](https://github.com/Calculatelove/cp-library-v4-LaTeX/blob/b71bfa3eed658bfcad33278badcf61fe3ab44ec3/contents/0x30%20%E6%95%B0%E5%AD%A6/code/0x34%20%E5%9F%83%E6%B0%8F%E7%AD%9B.cpp) | 本地验证见 `reference_basic_random.cpp`。 |
| `template/math/值域预处理最大公约数.cpp` | [gcd（基于值域预处理的快速 gcd）](https://github.com/Calculatelove/cp-library-v4-LaTeX/blob/b71bfa3eed658bfcad33278badcf61fe3ab44ec3/contents/0x30%20%E6%95%B0%E5%AD%A6/code/0x34%20gcd%EF%BC%88%E5%9F%BA%E4%BA%8E%E5%80%BC%E5%9F%9F%E9%A2%84%E5%A4%84%E7%90%86%E7%9A%84%E5%BF%AB%E9%80%9F%20gcd%EF%BC%89.cpp) | 本地验证见 `reference_basic_random.cpp`。 |
| `template/math/任意模数原根枚举.cpp` | [所有原根](https://github.com/Calculatelove/cp-library-v4-LaTeX/blob/b71bfa3eed658bfcad33278badcf61fe3ab44ec3/contents/0x30%20%E6%95%B0%E5%AD%A6/code/0x34%20%E6%89%80%E6%9C%89%E5%8E%9F%E6%A0%B9.cpp) | 本地验证见 `reference_basic_random.cpp`。 |
| `template/math/多维整除分块.cpp` | [数学 初等数论](https://github.com/Calculatelove/cp-library-v4-LaTeX/blob/b71bfa3eed658bfcad33278badcf61fe3ab44ec3/contents/0x30%20%E6%95%B0%E5%AD%A6/0x34%20%E6%95%B0%E5%AD%A6%20%E5%88%9D%E7%AD%89%E6%95%B0%E8%AE%BA.tex) | 本地验证见 `reference_basic_random.cpp`。 |
| `template/math/杨辉三角.cpp` | [数学 组合计数](https://github.com/Calculatelove/cp-library-v4-LaTeX/blob/b71bfa3eed658bfcad33278badcf61fe3ab44ec3/contents/0x30%20%E6%95%B0%E5%AD%A6/0x33%20%E6%95%B0%E5%AD%A6%20%E7%BB%84%E5%90%88%E8%AE%A1%E6%95%B0.tex) | 本地验证见 `reference_math_random.cpp`。 |
| `template/math/多项式微积分与转置卷积.cpp` | [多项式全家桶](https://github.com/Calculatelove/cp-library-v4-LaTeX/blob/b71bfa3eed658bfcad33278badcf61fe3ab44ec3/contents/0x30%20%E6%95%B0%E5%AD%A6/code/0x31%20%E5%A4%9A%E9%A1%B9%E5%BC%8F%E5%85%A8%E5%AE%B6%E6%A1%B6.cpp) | 本地验证见 `reference_math_random.cpp`。 |
| `template/math/多项式平移与等比求值.cpp` | [多项式全家桶](https://github.com/Calculatelove/cp-library-v4-LaTeX/blob/b71bfa3eed658bfcad33278badcf61fe3ab44ec3/contents/0x30%20%E6%95%B0%E5%AD%A6/code/0x31%20%E5%A4%9A%E9%A1%B9%E5%BC%8F%E5%85%A8%E5%AE%B6%E6%A1%B6.cpp) | 本地验证见 `reference_math_random.cpp`。 |
| `template/math/多项式幂投影.cpp` | [Power Projection](https://github.com/Calculatelove/cp-library-v4-LaTeX/blob/b71bfa3eed658bfcad33278badcf61fe3ab44ec3/contents/0x30%20%E6%95%B0%E5%AD%A6/code/0x31%20Power%20Projection.cpp) | 本地验证见 `reference_math_random.cpp`。 |
| `template/math/分块快速阶乘.cpp` | [快速阶乘算法](https://github.com/Calculatelove/cp-library-v4-LaTeX/blob/b71bfa3eed658bfcad33278badcf61fe3ab44ec3/contents/0x30%20%E6%95%B0%E5%AD%A6/code/0x31%20%E5%BF%AB%E9%80%9F%E9%98%B6%E4%B9%98%E7%AE%97%E6%B3%95.cpp) | 本地验证见 `reference_math_random.cpp`。 |
| `template/math/拆系数浮点卷积.cpp` | [MTT（拆系数 FFT）](https://github.com/Calculatelove/cp-library-v4-LaTeX/blob/b71bfa3eed658bfcad33278badcf61fe3ab44ec3/contents/0x30%20%E6%95%B0%E5%AD%A6/code/0x31%20MTT%EF%BC%88%E6%8B%86%E7%B3%BB%E6%95%B0%20FFT%EF%BC%89.cpp) | 本地验证见 `reference_math_random.cpp`。 |
| `template/math/半在线子集卷积.cpp` | [半在线子集卷积](https://github.com/Calculatelove/cp-library-v4-LaTeX/blob/b71bfa3eed658bfcad33278badcf61fe3ab44ec3/contents/0x30%20%E6%95%B0%E5%AD%A6/code/0x32%20%E5%8D%8A%E5%9C%A8%E7%BA%BF%E5%AD%90%E9%9B%86%E5%8D%B7%E7%A7%AF.cpp) | 本地验证见 `reference_math_random.cpp`。 |
| `template/math/有标号图计数.cpp` | [有标号强连通图计数](https://github.com/Calculatelove/cp-library-v4-LaTeX/blob/b71bfa3eed658bfcad33278badcf61fe3ab44ec3/contents/0x30%20%E6%95%B0%E5%AD%A6/code/0x33%20%E6%9C%89%E6%A0%87%E5%8F%B7%E5%BC%BA%E8%BF%9E%E9%80%9A%E5%9B%BE%E8%AE%A1%E6%95%B0.cpp) | 本地验证见 `reference_math_random.cpp`。 |
| `template/math/约数与倍数变换与卷积.cpp` | [GCD Convolution](https://judge.yosupo.jp/problem/gcd_convolution)、[LCM Convolution](https://judge.yosupo.jp/problem/lcm_convolution) | 直接；输入 index 0 为 0；LCM 大于数组上界的项不返回，另测合数模数。 |
| `template/math/两类斯特林数.cpp` | [Stirling Number of the Second Kind](https://judge.yosupo.jp/problem/stirling_number_of_the_second_kind)、[Nyaan Famous Series](https://nyaannyaan.github.io/library/fps/fps-famous-series.hpp) | 前者对应固定一行第二类卷积版；第一类为无符号版本，另用排列环数枚举验证。 |
| `template/math/线性递推快速求项.cpp` | [K-th Term of Linearly Recurrent Sequence](https://judge.yosupo.jp/problem/kth_term_of_linearly_recurrent_sequence)、[Nyaan Bostan–Mori](https://nyaannyaan.github.io/library/fps/nth-term.hpp) | 前者直接；递推系数顺序遵循文件头，模数固定 998244353；有理生成函数接口另对拍。 |
| `template/math/自适应辛普森积分.cpp` | [P4525 自适应辛普森法 1](https://www.luogu.com.cn/problem/P4525) | 应用；传入被积函数。局部采样误差不是对任意连续函数的严格误差保证。 |
| `template/math/积性函数求和.cpp` | [Counting Primes](https://judge.yosupo.jp/problem/counting_primes)、[Sum of Multiplicative Function (Large)](https://judge.yosupo.jp/problem/sum_of_multiplicative_function_large) | 前者对应 pi，后者传入 f(p^e) 回调；素数处支持二次多项式，规模须遵守 n <= 10^12 和内存限制，不声称全规模时限通过。 |
| `template/math/单纯形与线性规划.cpp` | [KACTL Simplex](https://github.com/kth-competitive-programming/kactl/blob/main/content/numerical/Simplex.h)、[P3980 志愿者招募](https://www.luogu.com.cn/problem/P3980) | 前者为算法参考，后者需建模；实数线性规划，不是整数规划，数值稳定性受条件数与缩放影响。 |
| `template/math/最短线性递推.cpp` | [Find Linear Recurrence](https://judge.yosupo.jp/problem/find_linear_recurrence)、[K-th Term of Linearly Recurrent Sequence](https://judge.yosupo.jp/problem/kth_term_of_linearly_recurrent_sequence) | 直接；质数模数、0-based，递推系数与题面定义需对齐。 |
| `template/math/离散对数.cpp` | [Discrete Logarithm](https://judge.yosupo.jp/problem/discrete_logarithm_mod) | 直接；用 `exbsgs` 处理非互质情况，支持的模数不超过 `INT_MAX`。 |
| `template/math/组合数.cpp` | [P1313 NOIP2011 计算系数](https://www.luogu.com.cn/problem/P1313)、[Binomial Coefficient (Prime Mod)](https://judge.yosupo.jp/problem/binomial_coefficient_prime_mod) | 前者用组合数配合两次快速幂；后者仅部分范围。模板要求 `n < mod` 且能存下 `O(n)` 阶乘表，不能直接过大 n 数据。 |
| `template/math/扩展欧几里得与中国剩余定理.cpp` | [P4777 扩展中国剩余定理](https://www.luogu.com.cn/problem/P4777) | 直接；支持非互质模数，合并后的 lcm 须能放入 `ll`。 |
| `template/math/行列式与矩阵树定理.cpp` | [Matrix Determinant](https://judge.yosupo.jp/problem/matrix_det)、[Counting Spanning Tree (Directed)](https://judge.yosupo.jp/problem/counting_spanning_tree_directed)、[Counting Spanning Tree (Undirected)](https://judge.yosupo.jp/problem/counting_spanning_tree_undirected) | 直接；有向矩阵树接口统计从根向外的树，模数要求为质数。 |
| `template/math/杜教筛.cpp` | [P4213 杜教筛](https://www.luogu.com.cn/problem/P4213) | 直接；`phi`、`mu` 返回 `ll`，要求 `0 <= n <= 4e9`。 |
| `template/math/扩展卢卡斯定理.cpp` | [P4720 扩展卢卡斯定理](https://www.luogu.com.cn/problem/P4720) | 对应公式；要完整预处理各质数幂的阶乘表，不能承诺通过大质数模数的全规模数据。 |
| `template/math/快速傅里叶变换与任意模数卷积.cpp` | [Convolution (Mod 1000000007)](https://judge.yosupo.jp/problem/convolution_mod_1000000007)、[P3803 多项式乘法（FFT）](https://www.luogu.com.cn/problem/P3803) | 分别验证精确任意模数卷积 `conv_mod` 与浮点卷积 `fft_mul`；浮点版本存在精度、舍入和整数范围限制。 |
| `template/math/类欧几里得.cpp` | [Sum of Floor of Linear](https://judge.yosupo.jp/problem/sum_of_floor_of_linear) | 直接；返回 `ll`，支持有符号 a、b，答案与全部中间量须在 `ll` 范围。 |
| `template/math/多项式基本运算.cpp` | [Inv](https://judge.yosupo.jp/problem/inv_of_formal_power_series)、[Log](https://judge.yosupo.jp/problem/log_of_formal_power_series)、[Exp](https://judge.yosupo.jp/problem/exp_of_formal_power_series)、[Pow](https://judge.yosupo.jp/problem/pow_of_formal_power_series)、[Sqrt](https://judge.yosupo.jp/problem/sqrt_of_formal_power_series)、[Division](https://judge.yosupo.jp/problem/division_of_polynomials) | 分别对应六种接口；固定模数 `998244353`，常数项和长度限制见源码。 |
| `template/math/多项式多点求值与快速插值.cpp` | [Multipoint Evaluation](https://judge.yosupo.jp/problem/multipoint_evaluation)、[Polynomial Interpolation](https://judge.yosupo.jp/problem/polynomial_interpolation) | 直接；复用 FPS，模数固定为 998244353；插值的横坐标必须模意义下互异，求值允许重复点。 |
| `template/math/子集卷积.cpp` | [Subset Convolution](https://judge.yosupo.jp/problem/subset_convolution)、[P6097 子集卷积](https://www.luogu.com.cn/problem/P6097) | 直接；两题模数不同，应显式传入；不是 FWT 的 OR 卷积。n = 20 时主要数组约 180 MiB。 |
| `template/math/快速沃尔什变换.cpp` | [P4717 快速莫比乌斯 / 沃尔什变换](https://www.luogu.com.cn/problem/P4717)、[Bitwise AND Convolution](https://judge.yosupo.jp/problem/bitwise_and_convolution)、[Bitwise XOR Convolution](https://judge.yosupo.jp/problem/bitwise_xor_convolution) | 直接能力；模板提供变换，卷积需变换、逐点乘、逆变换；不是子集卷积。 |
| `template/math/高斯消元.cpp` | [P3389 高斯消元法](https://www.luogu.com.cn/problem/P3389)、[System of Linear Equations](https://judge.yosupo.jp/problem/system_of_linear_equations) | 实数题直接；模数题部分，模板只返回一个解及状态，不返回题面要求的零空间基。 |
| `template/math/拉格朗日插值.cpp` | [P4781 拉格朗日插值](https://www.luogu.com.cn/problem/P4781) | 直接；任意互异横坐标的单点求值，`O(n^2)`，不是快速插值或多点求值。 |
| `template/math/线性筛积性函数.cpp` | [P3383 线性筛素数](https://www.luogu.com.cn/problem/P3383) | 直接；另有最小质因子、phi、mu，通过逐数暴力检查；存储多张表，不等于最省内存的纯筛。 |
| `template/math/卢卡斯定理.cpp` | [P3807 卢卡斯定理](https://www.luogu.com.cn/problem/P3807) | 直接；p 必须为质数且能存下 `O(p)` 表，题目查询的是 `C(n + m, n)`。 |
| `template/math/矩阵快速幂.cpp` | [Matrix Product](https://judge.yosupo.jp/problem/matrix_product)、[Pow of Matrix](https://judge.yosupo.jp/problem/pow_of_matrix) | 直接；非空、维度匹配、非负指数；不是矩阵逆。 |
| `template/math/矩阵求逆.cpp` | [Inverse Matrix](https://judge.yosupo.jp/problem/inverse_matrix)、[P4783 矩阵求逆](https://www.luogu.com.cn/problem/P4783) | 直接；0-based 方阵，质数模数不超过 INT_MAX，不可逆返回 false。 |
| `template/math/快速幂与逆元.cpp` | [P3811 乘法逆元](https://www.luogu.com.cn/problem/P3811)、[P5431 乘法逆元 2](https://www.luogu.com.cn/problem/P5431) | 分别对应线性与批量逆元；P5431 还需按题面求加权和。快速幂另以逐次乘法对拍，逆元只支持质数模数。 |
| `template/math/二次剩余.cpp` | [Sqrt Mod](https://judge.yosupo.jp/problem/sqrt_mod) | 直接；模数必须为质数，无解返回 `-1`。 |
| `template/math/快速数论变换与多项式乘法.cpp` | [Convolution](https://judge.yosupo.jp/problem/convolution_mod) | 直接；固定模数与原根，补零后的变换长度须符合源码上限。 |
| `template/math/素性测试与整数分解.cpp` | [Factorize](https://judge.yosupo.jp/problem/factorize)、[Primality Test](https://judge.yosupo.jp/problem/primality_test)、[P4718 Pollard-Rho](https://www.luogu.com.cn/problem/P4718) | 直接；前两题分别覆盖分解和判素，P4718 还需取最大质因子或输出 `Prime`。 |
| `template/math/原根.cpp` | [Primitive Root](https://judge.yosupo.jp/problem/primitive_root) | 直接；质数模数，先复制 PollardRho 中的依赖；支持 64 位无符号整数。 |
| `template/math/线性筛素数.cpp` | [Enumerate Primes](https://judge.yosupo.jp/problem/enumerate_primes) | 部分规模；普通筛需 `O(n)` 内存，不能用该题最高规模的压缩筛时限、内存作保证。 |
| `template/math/整除分块.cpp` | [Enumerate Quotients](https://judge.yosupo.jp/problem/enumerate_quotients) | 直接能力；每块取一次商，题目要求递增输出时需调整顺序。 |
| `template/math/异或线性基.cpp` | [P3812 线性基](https://www.luogu.com.cn/problem/P3812) | 直接求最大子集异或；`kth` 单独随机枚举验证，0-based 且包含 0、只算不同异或值。 |

## 字符串

| 文件 | 原题 / 验证题 | 对应关系与注意事项 |
| --- | --- | --- |
| `template/string/二维哈希.cpp` | [Nyaan 2D Rolling Hash](https://nyaannyaan.github.io/library/string/rolling-hash-2d.hpp) | 算法参考；矩阵哈希，比较时同时检查尺寸；随机测试没有碰撞不代表严格判等。 |
| `template/string/大字符集多模式匹配.cpp` | [AC 自动机（大字符集）](https://github.com/Calculatelove/cp-library-v4-LaTeX/blob/b71bfa3eed658bfcad33278badcf61fe3ab44ec3/contents/0x20%20%E5%AD%97%E7%AC%A6%E4%B8%B2/code/0x22%20AC%20%E8%87%AA%E5%8A%A8%E6%9C%BA%EF%BC%88%E5%A4%A7%E5%AD%97%E7%AC%A6%E9%9B%86%EF%BC%89.cpp) | 本地验证见 `reference_string_random.cpp`。 |
| `template/string/广义后缀自动机.cpp` | [广义 SAM（在线）](https://github.com/Calculatelove/cp-library-v4-LaTeX/blob/b71bfa3eed658bfcad33278badcf61fe3ab44ec3/contents/0x20%20%E5%AD%97%E7%AC%A6%E4%B8%B2/code/0x22%20%E5%B9%BF%E4%B9%89%20SAM%EF%BC%88%E5%9C%A8%E7%BA%BF%EF%BC%89.cpp) | 本地验证见 `reference_string_random.cpp`。 |
| `template/string/后缀自动机双向扩展.cpp` | [SAM 前端操作](https://github.com/Calculatelove/cp-library-v4-LaTeX/blob/b71bfa3eed658bfcad33278badcf61fe3ab44ec3/contents/0x20%20%E5%AD%97%E7%AC%A6%E4%B8%B2/code/0x22%20SAM%20%E5%89%8D%E7%AB%AF%E6%93%8D%E4%BD%9C.cpp) | 本地验证见 `reference_string_random.cpp`。 |
| `template/string/回文半长后缀与最少分割.cpp` | [PAM series-link](https://github.com/Calculatelove/cp-library-v4-LaTeX/blob/b71bfa3eed658bfcad33278badcf61fe3ab44ec3/contents/0x20%20%E5%AD%97%E7%AC%A6%E4%B8%B2/code/0x22%20PAM%20series-link.cpp) | 本地验证见 `reference_string_random.cpp`。 |
| `template/string/多模式匹配自动机.cpp` | [P5357 AC 自动机](https://www.luogu.com.cn/problem/P5357)、[P3808 AC 自动机（简单版）](https://www.luogu.com.cn/problem/P3808) | 直接返回每个模式串出现次数；P3808 统计次数非零的模式编号，重复模式串不能去重。仅小写字母。 |
| `template/string/林登分解.cpp` | [Lyndon Factorization](https://judge.yosupo.jp/problem/lyndon_factorization) | 直接；返回 0 和 n 在内的分界点，因子按字典序不增。 |
| `template/string/极大周期子串.cpp` | [Run Enumerate](https://judge.yosupo.jp/problem/runenumerate) | 直接；最小周期与 0-based 半开区间，结果按 period、l、r 排序；先复制 后缀数组.cpp。 |
| `template/string/位集优化最长公共子序列.cpp` | [AOJ ALDS1_10_C Longest Common Subsequence](https://judge.u-aizu.ac.jp/onlinejudge/description.jsp?id=ALDS1_10_C) | 直接求长度；不恢复 LCS 字符串。 |
| `template/string/字符串哈希.cpp` | [AOJ ALDS1_14_B String Search](https://judge.u-aizu.ac.jp/onlinejudge/description.jsp?id=ALDS1_14_B) | 应用；逐个子串与模式哈希比较，仍有碰撞概率，不构成严格字符串判等。 |
| `template/string/字符串匹配.cpp` | [P3375 KMP](https://www.luogu.com.cn/problem/P3375) | 直接；模板匹配位置 0-based，题目输出 1-based。 |
| `template/string/最长回文子串.cpp` | [Enumerate Palindromes](https://judge.yosupo.jp/problem/enumerate_palindromes)、[P3805 Manacher](https://www.luogu.com.cn/problem/P3805) | 对应回文半径与最长回文；各中心的半径定义需转换。 |
| `template/string/最小表示法.cpp` | [P1368 工艺](https://www.luogu.com.cn/problem/P1368) | 适配；模板只接收字符串，题目整数都在 0..29，可保序编码为单字节字符后调用，再输出旋转后的原序列。不能直接传 `vector`。 |
| `template/string/回文自动机.cpp` | [Eertree](https://judge.yosupo.jp/problem/eertree)、[P5496 回文树](https://www.luogu.com.cn/problem/P5496) | 对应建树能力；P5496 需另维护 fail 链回文个数并在线解密，不能把 `count()` 出现次数当答案。 |
| `template/string/后缀自动机.cpp` | [P3804 后缀自动机](https://www.luogu.com.cn/problem/P3804)、[Number of Substrings](https://judge.yosupo.jp/problem/number_of_substrings) | 应用；前者用状态长度乘出现次数，后者累计 `len - len[link]`；仅单串小写字母，不是广义 SAM。 |
| `template/string/后缀数组.cpp` | [Suffix Array](https://judge.yosupo.jp/problem/suffixarray)、[P3809 后缀排序](https://www.luogu.com.cn/problem/P3809) | 直接；SA 的位置 0-based，P3809 输出须加 1。 |
| `template/string/字典树.cpp` | [P2580 于是他错误的点名开始了](https://www.luogu.com.cn/problem/P2580) | 应用；字典树判断存在性，重复点名需另维护已访问标记。仅小写字母。 |
| `template/string/扩展字符串匹配.cpp` | [Z Algorithm](https://judge.yosupo.jp/problem/zalgorithm)、[P5410 扩展 KMP](https://www.luogu.com.cn/problem/P5410) | 直接；P5410 还需按题目计算异或校验和。 |

## 其他算法

| 文件 | 原题 / 验证题 | 对应关系与注意事项 |
| --- | --- | --- |
| `template/others/最长上升子序列与方案.cpp` | [Longest Increasing Subsequence](https://judge.yosupo.jp/problem/longest_increasing_subsequence) | 直接；输入转为 1-based，返回原下标；非递减版另做随机 DP 对拍。 |
| `template/others/公历日期换算.cpp` | [日期公式](https://github.com/Calculatelove/cp-library-v4-LaTeX/blob/b71bfa3eed658bfcad33278badcf61fe3ab44ec3/contents/0x10%20%E5%9F%BA%E7%A1%80/code/0x11%20%E6%97%A5%E6%9C%9F%E5%85%AC%E5%BC%8F.cpp) | 本地验证见 `reference_basic_random.cpp`。 |
| `template/others/整数取整与前缀异或.cpp` | [精确取对数](https://github.com/Calculatelove/cp-library-v4-LaTeX/blob/b71bfa3eed658bfcad33278badcf61fe3ab44ec3/contents/0x10%20%E5%9F%BA%E7%A1%80/code/0x11%20%E7%B2%BE%E7%A1%AE%E5%8F%96%E5%AF%B9%E6%95%B0.cpp) | 本地验证见 `reference_basic_random.cpp`。 |
| `template/others/随机抽样与有标号树.cpp` | [生成随机树](https://github.com/Calculatelove/cp-library-v4-LaTeX/blob/b71bfa3eed658bfcad33278badcf61fe3ab44ec3/contents/0x10%20%E5%9F%BA%E7%A1%80/code/0x11%20%E7%94%9F%E6%88%90%E9%9A%8F%E6%9C%BA%E6%A0%91.cpp) | 本地验证见 `reference_basic_random.cpp`。 |
| `template/others/缓冲整数读写.cpp` | [超级快读](https://github.com/Calculatelove/cp-library-v4-LaTeX/blob/b71bfa3eed658bfcad33278badcf61fe3ab44ec3/contents/0x10%20%E5%9F%BA%E7%A1%80/code/0x11%20%E8%B6%85%E7%BA%A7%E5%BF%AB%E8%AF%BB.cpp) | 本地验证见 `reference_basic_random.cpp`。 |
| `template/others/博弈状态函数.cpp` | [Nyaan Grundy Number](https://nyaannyaan.github.io/library/math/grundy-number.hpp) | 算法参考；只适用有限无环正常规则公平游戏，组合状态另用直接胜负 DP 验证。 |
| `template/others/笛卡尔树.cpp` | [Cartesian Tree](https://judge.yosupo.jp/problem/cartesian_tree) | 直接；相等元素的决策、根父亲的输出形式按题目转换。 |
| `template/others/舞蹈链精确覆盖.cpp` | [P4929 Dancing Links](https://www.luogu.com.cn/problem/P4929) | 直接；精确覆盖第一解，输入行的列编号须合法且不重复；不是重复覆盖或带权最小覆盖。 |
| `template/others/单调凸包与斜率优化.cpp` | [P3195 HNOI2008 玩具装箱](https://www.luogu.com.cn/problem/P3195) | 应用；先展开 DP 转移成直线最小值。要求斜率不增、横坐标不减；截距、交叉乘积等中间量须放入 `ll`，不能只检查 DP 答案，也不能直接用于任意顺序直线。 |
| `template/others/分治三维偏序.cpp` | [P3810 三维偏序 / 陌上花开](https://www.luogu.com.cn/problem/P3810) | 直接能力；返回每个点被其他点支配的数量，题目最终需要统计数量分布。 |
| `template/others/常用定义.cpp` | 无独立原题；`chkmin`、`chkmax`、模加减和类型别名 | 辅助定义；烟测中的断言验证边界，不拿 A+B 题冒充验证题。 |
| `template/others/离散化.cpp` | [P1955 程序自动分析](https://www.luogu.com.cn/problem/P1955) | 应用；离散化编号后配合 DSU，离散化本身不是整题算法。 |
| `template/others/决策单调性.cpp` | [CF 321E Ciel and Gondolas](https://codeforces.com/problemset/problem/321/E) | 题目对应分治 DP 单层转移，须自行准备代价函数；二分栈另以 `monotone_dp_random.cpp` 对拍验证，要求决策间的严格更优关系为后缀，非整题通过记录。 |
| `template/others/单调队列多重背包.cpp` | [P1776 宝物筛选](https://www.luogu.com.cn/problem/P1776) | 单调队列多重背包，逐种加入物品。 |
| `template/others/莫队.cpp` | [P1494 小 Z 的袜子](https://www.luogu.com.cn/problem/P1494) | 应用；补全窗口增删与记录答案函数，维护颜色计数、同色点对数与分数约分，单点区间单独处理。 |
| `template/others/回滚莫队.cpp` | [P5906 回滚莫队](https://www.luogu.com.cn/problem/P5906) | 文件尾示例维护相同值的最大下标差；由 `print_usage_check.py` 提取并与暴力枚举对拍。 |
| `template/others/带修改莫队.cpp` | [P1903 带修莫队 / 数颜色](https://www.luogu.com.cn/problem/P1903) | 应用；补全增删与记录答案函数，维护不同值个数，颜色建议离散化。 |
| `template/others/树上莫队.cpp` | [SPOJ COT2 Count on a tree II](https://www.spoj.com/problems/COT2/)、[洛谷收录题面](https://www.luogu.com.cn/problem/SP10707) | 应用；静态路径颜色数，补全按点增删与记录答案函数。原站返回 403，已核对洛谷题面；不是 P4074 的带修改树上莫队。 |
| `template/others/单调栈与左右最近更小与更大.cpp` | [P5788 单调栈](https://www.luogu.com.cn/problem/P5788) | 直接；greater 设为 true，取 right，不存在时把 n + 1 转为题目的 0。 |
| `template/others/整体二分与动态区间第几小.cpp` | [P2617 Dynamic Rankings](https://www.luogu.com.cn/problem/P2617) | 直接；离线带修改区间第 k 小，按时间记录操作。 |
| `template/others/滑动窗口最值.cpp` | [P1886 单调队列 / 滑动窗口](https://www.luogu.com.cn/problem/P1886) | 直接；数组和结果按源码的 0-based 约定使用。 |
| `template/others/稀疏表.cpp` | [Static RMQ](https://judge.yosupo.jp/problem/staticrmq) | 适配；模板固定取 max，没有比较器参数。此题数值可安全取负，建表前取负、查询后取负；半开区间转闭区间。 |
| `template/others/三分搜索.cpp` | [P3382 三分](https://www.luogu.com.cn/problem/P3382) | 应用；传入多项式求值，必须单峰，题面本身有精度警告。 |
| `template/others/树哈希.cpp` | [P5043 树同构 / BJOI2015 树的同构](https://www.luogu.com.cn/problem/P5043) | 应用；模板是有根树哈希，题面无根树需先处理重心或枚举根。固定哈希有碰撞风险。 |

## 计算几何

二维几何先复制 `点与向量.cpp`，再按文件头复制依赖；`三维凸包.cpp` 独立使用 `P3`，不依赖二维定义。不引入自定义头文件。下列题目覆盖对应能力，不代表一个题验证了整份文件中的所有函数。

| 文件 | 原题 / 验证题 | 对应关系与注意事项 |
| --- | --- | --- |
| `template/geometry/嵌套凸多边形切线.cpp` | [QOJ 14714 三角形内部](https://qoj.ac/problem/14714) | 应用；严格嵌套凸多边形的两侧切点与合法弦区间，复用 `点与向量.cpp` 的基础定义。题目计数留在 `inside_triangle_submission.cpp`，官方样例与随机暴力对拍见 `nested_hull_random.cpp`；未声称在线 AC。 |
| `template/geometry/整点凸壳与闵可夫斯基和.cpp` | [闵可夫斯基和](https://github.com/Calculatelove/cp-library-v4-LaTeX/blob/b71bfa3eed658bfcad33278badcf61fe3ab44ec3/contents/0x70%20%E8%AE%A1%E7%AE%97%E5%87%A0%E4%BD%95/code/0x72%20%E9%97%B5%E5%8F%AF%E5%A4%AB%E6%96%AF%E5%9F%BA%E5%92%8C.cpp) | 本地验证见 `reference_basic_random.cpp`。 |
| `template/geometry/最小面积包围矩形.cpp` | [CGAL Minimum Rectangle](https://doc.cgal.org/latest/Bounding_volumes/group__PkgBoundingVolumesRef.html) | 算法参考；严格逆时针凸包，另测 0 / 1 / 2 点退化；枚举所有边方向作真值，不声称精确实数几何。 |
| `template/geometry/圆.cpp` | [AOJ CGL_7_D 圆与直线交点](https://judge.u-aizu.ac.jp/onlinejudge/description.jsp?id=CGL_7_D)、[CGL_7_E 两圆交点](https://judge.u-aizu.ac.jp/onlinejudge/description.jsp?id=CGL_7_E)、[CGL_7_F 点到圆切线](https://judge.u-aizu.ac.jp/onlinejudge/description.jsp?id=CGL_7_F)、[CGL_7_G 公切线](https://judge.u-aizu.ac.jp/onlinejudge/description.jsp?id=CGL_7_G)、[CGL_7_I 两圆交面积](https://judge.u-aizu.ac.jp/onlinejudge/description.jsp?id=CGL_7_I) | 分别对应交点、切点、公切线与交面积；无穷多交点不返回无限列表，退化圆按源码约定。 |
| `template/geometry/二维凸包最大点积查询.cpp` | [CGAL 2D Convex Hulls and Extreme Points](https://doc.cgal.org/latest/Convex_hull_2/index.html) | 极点查询参考。整数方向的最大点积与包含关系对照直接枚举。 |
| `template/geometry/二维动态凸包.cpp` | [CGAL 2D Convex Hulls and Extreme Points](https://doc.cgal.org/latest/Convex_hull_2/index.html) | 静态凸包用于块内重建。插入、按编号删除和查询在本地与存活点集对拍。 |
| `template/geometry/平面最近点对.cpp` | [Closest Pair](https://judge.yosupo.jp/problem/closest_pair) | 直接；返回原输入点对下标，少于两点时为 `{-1, -1}`。 |
| `template/geometry/圆面积并与周长并.cpp` | [Green's Theorem](https://sites.science.oregonstate.edu/BridgeBook/talk/book/sguide/green) | 算法参考；面积用解析值与独立竖切片积分对拍，周长用解析值与独立圆弧采样验证；支持包含、重复圆和洞，浮点近退化须另核精度。 |
| `template/geometry/三维凸包.cpp` | [CGAL 3D Convex Hulls](https://doc.cgal.org/latest/Convex_hull_3/index.html) | 算法参考；独立增量实现，dim < 3 时三角面为空、面积体积为 0，不返回平面凸包面积。 |
| `template/geometry/凸包与直径与闵可夫斯基和.cpp` | [Static Convex Hull](https://judge.yosupo.jp/problem/static_convex_hull)、[AOJ CGL_4_B Diameter of a Convex Polygon](https://judge.u-aizu.ac.jp/onlinejudge/description.jsp?id=CGL_4_B) | 凸包和直径分别对应；共线边界点规则及输出起点需转换。闵可夫斯基和另做点对和凸包对拍。 |
| `template/geometry/凸多边形包含查询.cpp` | [CF 166B Polygons](https://codeforces.com/problemset/problem/166/B)、[AOJ CGL_3_C Polygon-Point Containment](https://judge.u-aizu.ac.jp/onlinejudge/description.jsp?id=CGL_3_C) | 前者逐点判断严格内部，边界不接受；后者只适合凸多边形子任务。`build` 会取凸包，不能用于一般凹多边形。 |
| `template/geometry/半平面交.cpp` | [P4196 半平面交 / CQOI2006 凸多边形](https://www.luogu.com.cn/problem/P4196) | 直接；有向边保留左侧，求交后取面积。无界与退化交返回空。 |
| `template/geometry/直线与线段.cpp` | [AOJ CGL_1_A Projection](https://judge.u-aizu.ac.jp/onlinejudge/description.jsp?id=CGL_1_A)、[CGL_2_B Intersection](https://judge.u-aizu.ac.jp/onlinejudge/description.jsp?id=CGL_2_B)、[CGL_2_D Distance](https://judge.u-aizu.ac.jp/onlinejudge/description.jsp?id=CGL_2_D) | 分别验证投影、线段相交与距离；直线端点不能重合，求两直线交点必须不平行。 |
| `template/geometry/最小圆覆盖.cpp` | [P1742 最小圆覆盖](https://www.luogu.com.cn/problem/P1742) | 直接；随机增量与浮点判定，实际精度另须检查，不以随机小整数测试保证所有实数退化输入。 |
| `template/geometry/点与向量.cpp` | [Sort Points by Argument](https://judge.yosupo.jp/problem/sort_points_by_argument) | 基础定义；分别用极角排序、几何恒等式和下游几何测试验证，不是独立完整解题代码。 |
| `template/geometry/多边形.cpp` | [AOJ CGL_3_A Area](https://judge.u-aizu.ac.jp/onlinejudge/description.jsp?id=CGL_3_A)、[CGL_3_C Polygon-Point Containment](https://judge.u-aizu.ac.jp/onlinejudge/description.jsp?id=CGL_3_C)、[CGL_4_C Convex Cut](https://judge.u-aizu.ac.jp/onlinejudge/description.jsp?id=CGL_4_C) | 分别对应面积、一般简单多边形点包含与凸多边形切割；原切割入口在 `geometry_cut_submission.cpp`。 |
| `template/geometry/矩形面积并与周长并.cpp` | [Area of Union of Rectangles](https://judge.yosupo.jp/problem/area_of_union_of_rectangles)、[P5490 扫描线](https://www.luogu.com.cn/problem/P5490)、[P1856 USACO5.5 矩形周长](https://www.luogu.com.cn/problem/P1856) | 面积并与周长并分别验证；不把面积题通过当周长题通过。 |

## 链接维护

```sh
python3 support/verify/check_sources.py
python3 support/verify/check_sources.py --network
```

第一条核对文件一一对应、源码哈希和测试入口；第二条额外读取 Library Checker 官方固定版本的 `info.toml` 与题面、核对线上内容 SHA-256，保存记录到 `build/source-audit/`。其他站点的人工题面核对与访问限制见本表，不用 HTTP 200 冒充内容校验。
