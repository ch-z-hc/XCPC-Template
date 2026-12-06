# 项目说明

## 在线阅读与下载

- [HTML 在线阅读](https://chzhc.cn/xcpc/)：目录搜索、单篇阅读与一键复制代码。
- 源码卡片上的「编辑」打开私密对照编辑器。每份修改可单独提交待审，公开阅读页使用已发布的源码。编辑器从同次构建的 `assets/sources.json` 取得原版。
- [PDF 在线阅读](https://chzhc.cn/xcpc/pdf.html)：算法模板册和 OEIS 2 合 1 打印版。
- PDF 下载：[算法模板册](https://chzhc.cn/xcpc/template.pdf)、[OEIS 2 合 1 打印版](https://chzhc.cn/xcpc/oeis-2up.pdf)。

HTML 直接从源码生成，与 PDF 共用章节顺序、词法配色和代码内容。页面保留 HTML / PDF / OEIS 三个入口，PDF 使用浏览器原生阅读器。网站部署到 `https://chzhc.cn/xcpc/`，不再使用 GitHub Pages、Deployments 或 Releases；PDF 保留在本机并随静态网站发布，不提交到 Git。

各章按 XCPC 场上查用的优先级编排。遇到多种题型都能直接套用的模板优先放前面，其次是常见进阶模板和同题型的变体，适用范围窄的专项模板靠后。基础篇排在依赖它的篇目之前，同组线段树按加乘、单侧最值、双侧最值的顺序放在一起。排序依据是常见题型的覆盖面和套用价值，训练题与赛题只用来校准判断。[CSES 题单](https://cses.fi/problemset/) · [ICPC 亚洲东部决赛题解](https://icpcarchive.github.io/Asia-East-Continent/Asia-East-Continent-Final-Contest/The-2024-ICPC-Asia-East-Continent-Final-Contest/tutorials_zh-cn.pdf) · [NWERC 2024 题解](https://2024.nwerc.eu/main/solutions.pdf)

更新时生成、校验相应产物，将已校验的 `template.pdf`、`oeis-2up.pdf` 放入 `dist/`，运行资源版本化与检查后部署该目录。只修改 HTML 样式时可复用现有 PDF；修改模板源码后，需另行生成并校验新版 PDF。提交、推送源码与部署网站是独立步骤。OEIS 原版仅作为本地生成缓存，不发布。

### HTML 本地构建与检查

```text
python -m pip install -r requirements-pages.txt
python support/tools/generate_html.py --code-font /path/to/MapleMono-NF-CN-Regular.ttf --font-license /path/to/LICENSE.txt
cp template.pdf oeis-2up.pdf dist/
python support/tools/version_pages.py --site dist
python support/verify/html_book_check.py --site dist
python -m http.server 8765 --bind 127.0.0.1 --directory dist
```

生成器默认从 `build/pages-font/` 读取 Maple Mono Regular、Bold 和 OFL 许可，可通过 `--code-font`、`--code-bold-font` 和 `--font-license` 指定。代码使用随页发布的 WOFF2 子集；构建不再需要苹方、宋体或文字 SVG 快照。`html_book_check.py` 核对全部篇目的代码文本、目录锚点、字体覆盖和本地 PDF 资源。

网页沿用主站的白底、蓝色链接、青色虚线标题与轻量分隔线。标题、目录和界面使用主站完整共享字体接口 `https://chzhc.cn/guestbook/fonts.css`（中文霞鹜文楷、英文和数字 Maple Mono），此接口直接提供字体源资产，不是博客构建裁剪版。代码保留 One Dark Pro Mix 配色与 Maple Mono NF CN，打印 PDF 不受网页样式影响。CSS、脚本、代码字体与 PDF 阅读路径带内容哈希，根目录 PDF 下载地址仍保留。

浏览器检查另需 `python -m pip install playwright==1.58.0` 和 `python -m playwright install chromium`；启动上面的预览服务后运行 `python support/verify/html_ui_check.py --url http://127.0.0.1:8765/`。可通过 `--browser` 使用已有 Chromium；Linux 下加 `--isolated-fonts`，用只包含 DejaVu 的独立 Fontconfig 验证未安装中文字体时的渲染。检查覆盖真实剪贴板、备用复制与失败反馈、搜索、前后篇和历史导航、320 / 390 / 768 px 布局、手机目录和禁用 JavaScript 时的阅读。截图保存在 `build/html-preview/`。

HTML 为每个文件保留稳定锚点；`/` 或 `Ctrl/Cmd + K` 聚焦搜索。代码可手动选中或点击复制，复制保留原始空格、缩进和末尾换行。原首页的 `#template` / `#oeis` 链接会转到相应 PDF 阅读器。

## 目录结构

- `template/`：可直接复制的 C++17 算法模板，按数据结构、图论、数学等分类；
- `support/`：个人码风、验证程序和开发工具；
- `output/pdf/`：自动生成的打印册；
- 根目录：最终打印用的 `template.pdf`、`oeis-2up.pdf`，以及打印依赖和项目说明等配置。

## 约定

- 算法片段放在分类目录中，默认不包含 `int main()`。
- `template/` 下的 `.cpp` 使用中文算法名；结构体和函数名仍保留便于抄写的原接口。
- `int main()` 只保留在比赛入口、验证程序或明确的工具程序中。
- 文件头只写用途、时间复杂度和使用前提，空间难以判断或会限制规模时再标注。简单模板可省略头注释。文件尾用示例覆盖所有对外操作和有区别的重载。
- DFS 使用递归，不使用显式栈模拟或遍历序倒推；算法本身需要的 BFS 和栈不受影响。
- 对拍程序属于验证工具，可以保留自己的 `main()`，但不要混入算法片段。

## 个人码风

复制依赖、精度和溢出限制写在顶部。参数、返回值和重置方式随底部调用示例说明。函数旁只保留不直观的局部原因。中文与英文、数字之间留空格，路径、标识符和代码表达式内部保持原样。计算几何保留原有注释文字，多行注释也用 `/* ... */`。

算法实现参考 C.L. 的组织方式。标准库总头、`V`、`fi`、`se`、`pii`、`ll` 和 `using namespace std;` 由比赛主程序统一提供。片段按需声明额外类型，例如 `ull`。循环可写 `i ++`。比赛主程序、Linux 编译与运行和对拍沿用个人版本。几何中沿用个人版本的篇目包括「点与向量」「直线与线段」「多边形」「凸包、直径与闵可夫斯基和」和「凸多边形包含查询」。其余二维几何片段继续复用 `P`、`db`、`EPS`。[参考库源码](https://github.com/Calculatelove/cp-library-v4-LaTeX/tree/b71bfa3eed658bfcad33278badcf61fe3ab44ec3/contents)

常量写 `const`，不写 `constexpr`；少量结构体共用常量使用 `static const`，片段末尾的配套定义也要复制。普通查询函数不加尾部 `const`，不再支持通过 `const` 对象调用；原版几何保留原写法。大数组、字符串等输入仍用 `const &`，避免整份复制并支持临时参数；局部引用直接用 `auto &`。

## To Do 对应关系

Microsoft To Do 中的每个模板任务，对应一个可直接复制的 `.cpp` 片段。
完成一个模板的标准是：代码整理、接口说明、验证题和一次编译/运行验证都完成。

各模板的原题 / 公开验证题见 [题源索引](verify/SOURCES.md)；实际验证范围和使用限制见 [审查报告](verify/AUDIT.md)。题目链接不等于整题通过记录；李超树已修复整数线段数学同值的编号判定，浮点调用仍受舍入误差影响。

## 调用方式

这些文件不依赖自定义头文件，均为无 `main()` 的算法片段。

`support/tools/contest_main.cpp` 保存你的比赛起手式，`support/verify/` 和对拍工具也可以有 `main()`。

计算几何按点与向量、直线与线段、多边形、凸包、圆等拆开，原函数接口不变。先复制 `点与向量.cpp`，再按文件头注明的依赖复制所需部分；基础定义只需一份。原凸多边形切割示例移至 `support/verify/geometry_cut_submission.cpp`；拆分前的两份完整文件备份在 `build/geometry-before-split-20261010/`。

三维凸包独立使用 `P3`，无需复制二维基础定义。`极大周期子串.cpp` 先复制后缀数组，`上下界最小费用流.cpp` 先复制常规费用流；依赖均写在各文件头。

`嵌套凸多边形切线.cpp` 先复制 `点与向量.cpp`，复用 `P`、`db` 和 `cross`。`build(p, q)` 要求两个严格逆时针凸多边形且 `q` 严格位于 `p` 内部，O(n + m) 求两侧切点 `left / right` 和合法弦区间 `l / r`。切点为内凸包原下标；区间使用展开下标，只有访问外凸包坐标时取模。相切算合法，坐标差和叉积须在 `db` 的精度 / 数值范围内；输入按值传入，空间 O(n + m)。可复用切点求支撑方向，或在区间上改写计数 / DP；不适用于任意顺序的外点切线查询。QOJ 14714 的前缀和计数示例在 `support/verify/inside_triangle_submission.cpp`，不混入几何片段。直径和最小面积包围矩形也使用旋转卡壳，分别保留在原文件。

二维最大点积查询独立使用整数 `HullQuery::P`，不混用浮点 `P` / `EPS`；坐标与查询系数绝对值不超过 `1e9`。二维动态凸包先复制最大点积查询片段；分块更新摊还 O(B log(B + 1))，最大点积查询 O(ceil(Q / B) log(B + 1))，Q 为累计插入次数。`snapshot` / `contains` 会重建全局凸包，O(Q log(Q + 1))；反复包含查询可复用快照。

`等距拉格朗日插值.cpp` 先复制组合数，`两类斯特林数.cpp` 先复制 NTT，`线性递推快速求项.cpp` 先复制 FPS；`最小面积包围矩形.cpp` 只依赖点向量定义，输入需先取得严格逆时针凸包。

## 打印模板册

从 `.cpp` 原文生成 A4 竖版单栏 PDF，保留代码空格和缩进。视觉风格参考 [Calculatelove 的竖版笔记](https://calculatelove.github.io/cp-library-v4-LaTeX/)：左右 20 mm 页边距、单栏目录、苹方标题、浅灰圆角代码卡片、蓝灰／绿色词法高亮、无横线页眉和居中页码。不显示代码行号，不额外插入接口说明或使用提示。

代码基准为 8 pt、行距 10.5 pt。短代码优先完整放在同一页，必要时略微缩小；放不完整且剩余不足半页时，标题和代码一起换页；长代码在剩余至少半页时才接排，并在 7.5–8.5 pt 内按实际行宽与页数自动选择字号，行距同比例调整。先减少页数，再在这些页内尽量放大，使末页靠近页底；如果另起一页不增加该份代码所需的新增页数，并能让末页收在页底附近，则优先这样放置。同一份代码跨页保持同一字号和行距。若字号上限或行宽限制使末页仍有空白，后续代码可接排，不把字强行放大或拉开行距。函数边界由 Tree-sitter C++ 识别：能放入单页的函数保持完整，紧邻注释和模板声明尽量随函数移动。单个函数在 7.5 pt 下仍超过一页时，才允许内部分页，并保留能整页容纳的语句块；解析失败会停止构建。分页前运行 `python support/verify/function_pagination_check.py`，整册检查也会验证实际换页位置。正文不删空行、不自动折行、不改变源码。

分页采用先测量、再决定整体放置或拆分的方式，对应 [ReportLab 的 `KeepTogether` / `CondPageBreak`](https://docs.reportlab.com/reportlab/userguide/ch9_other_useful_flowables/) 和 [tcolorbox 的最小首段约束](https://github.com/T-F-S/tcolorbox/blob/master/doc/latex/tcolorbox/tcolorbox.doc.breakable.tex)。当前生成器直接绘制 Canvas，因此在绘制前执行约束；“半页”是本册为避免页尾短开头选择的参数，并非上述工具的默认值。

```text
python -m pip install -r requirements-print.txt
python support/tools/generate_print.py
python support/verify/print_pagination_check.py
python support/verify/print_book_check.py
```

输出为 `output/pdf/template.pdf`，默认生成成功后同步更新根目录的 `template.pdf`；旁边的 `.layout.json` 用于检查逐行完整性，不需要打印。更新源码后重新生成即可，不手工维护第二份代码。通过 `--output` 导出其他文件时不覆盖根目录的正式打印版。

比赛主程序省略 `chkmin` 和 `chkmax`，需要的片段在开头自行定义。

类型别名保留 `typedef unsigned long long ull;`。`typedef` 遵循 C++ 类型和作用域规则，`#define` 在预处理阶段替换同名记号，直到 `#undef` 或文件结尾。例如 `typedef int* Ptr; Ptr a, b;` 中两个变量都是指针，改用 `#define Ptr int*` 后，第二个变量是 `int`。

在 VS Code 的集成终端选择 Bash，进入题目目录。首次按册中设置 `CXXFLAGS`，再执行 `make a && ./a < input.txt`。已经编译且只换输入时，执行 `./a < input2.txt` 即可。调试断点时用 F5。

册首收录 `support/tools/linux_commands.txt` 中的 Linux 竞赛常用命令，包括编译、调试、输入输出重定向、栈大小、测时、限时运行和答案比较。

字体分别为：正文中文宋体、正文西文 Latin Modern Roman、数学 Latin Modern Math、标题苹方、代码与中文注释 Maple Mono NF CN。先按 [字体准备说明](fonts/README.md) 放置字体文件；缺少字体时停止生成，不使用替代字体。使用到的字体嵌入 PDF；源码注释中的公式仍为代码原文。新增模板时也需更新生成脚本的 `CHAPTERS`，漏收文件会直接报错。

打印选择 A4、竖向、100% 原尺寸；双面选择长边翻转。

排版主要参考 [Calculatelove/cp-library-v4-LaTeX](https://github.com/Calculatelove/cp-library-v4-LaTeX) 的竖版字体、目录和代码卡片；保持本库的算法内容、章节编号和无行号规则，不引入另一份代码或 LaTeX 构建链。

## OEIS 检索附册

OEIS 独立于算法模板册，不保留常用数列详解。使用 [Dusker233/OEIS-PrintMirror 的 2025-07-11 快照](https://github.com/Dusker233/OEIS-PrintMirror/releases/tag/Daily_Update_2025-07-11)，实测正文收录 31,120 条不同数列，含简介共 975 页。直接保留原版 A4 竖向双栏排版、数列和公式，不重新抄录或改写。

```text
python -m pip install -r requirements-print.txt
python support/tools/prepare_oeis.py
```

输出为原版 `output/pdf/oeis.pdf` 和最终打印版 `output/pdf/oeis-2up.pdf`，完整校验后同步更新根目录的 `oeis-2up.pdf`。首次运行下载固定版本，校验 SHA-256、页数和 A4 页面尺寸后才保存；已有原版时离线校验并生成 2 合 1 版，不访问网络。打印版将连续两页左右并排，每个原页面外侧添加细灰色虚线框，保留原文和矢量文字，并逐页核对文字完整性。PDF 属于生成资料，不提交到 Git。

正文按去掉前导 0、1 后的数值字典序排列，下划线标出检索前缀的第一项。先打表得到若干项，再按前缀定位，用定义、公式和后续项确认；不能只凭前几项相同认定规律。

这是有公式、非负、单调不下降数列的筛选镜像，并非 OEIS 全库；上游还过滤重复项过多或数字过长的序列，最多保留前 25 项。数据范围截至 A385846，快照日期不是本项目的生成日期。镜像仓库已于 2025-08-07 归档，不会自动更新。

原版由 Kaiqi Wang（Sun Yat-sen University）制作，见 [africamonkey/OEIS-Spider](https://github.com/africamonkey/OEIS-Spider)；后续镜像由 Dusker233 维护。数列数据和公式来自 [OEIS](https://oeis.org/)，按 [OEIS 的 CC BY-SA 4.0 许可](https://oeis.org/LICENSE) 使用，不改变其他代码的许可。

最终打印文件固定放在项目根目录：`template.pdf` 和 `oeis-2up.pdf`。之后分别运行上面的两个生成脚本，会同步覆盖对应的根目录文件；桌面旧副本不再同步更新。

附册打印选择根目录的 `oeis-2up.pdf`：共 488 页，A4、横向、100% 原尺寸、每面 1 页，双面选择短边翻转，共需 244 张纸。文件已经完成 2 合 1 拼版，不要在打印设置里再次多页缩印；最后一页右半留空。原版 `output/pdf/oeis.pdf` 仍保留，不作为此次最终打印文件。

## 对拍工具

网页和打印册收录 `support/tools/stress/pai.sh` 与随机生成器 `gen.cpp`。在题目目录编译生成器 `gen`、正解 `sol` 和暴力 `bf` 后，从网页复制对应终端的整段代码。Bash 读到末尾的 `)` 开始执行，也可保存后用 `bash pai.sh` 运行。Windows PowerShell 通过 Git Bash 执行同一份脚本。

每轮先显示从 1 开始的组号，再运行 `./gen >in` 生成输入，用 `diff -Z ans out` 按行比较，忽略行尾空白。遇到差异或程序异常退出时停止，当前输入保存在 `in`。编译和反例复现见[对拍说明](tools/stress/README.md)。

## 回归验证

`support/verify/` 包含集成烟测和随机测试。编译使用 `g++ -std=c++17 -O2 -Wall -Wextra -pedantic`，运行生成的可执行文件；构建产物放在 `build/`。

正式验证在 Linux 下运行：

```text
bash support/verify/run_linux.sh
```

脚本将栈设为 256 MiB，先检查所有模板和验证程序的语法，再运行无输入测试，启用 ASan / UBSan 和标准库断言。`deep_stack.cpp` 验证 20 万节点深链、边双大环和 20 万条边的欧拉路递归，需要上述栈设置。

- `snippets_smoke.cpp`：公开接口烟测；
- `monotone_dp_random.cpp`：决策单调性分治与二分栈，对拍朴素转移，覆盖同值、负费用、不可达层与大规模调用次数；
- `common_templates_random.cpp`、`template_regressions.cpp`：常用模板随机测试和已知边界回归；
- `dsu_on_tree_random.cpp`、`geometry_random.cpp`、`li_chao_random.cpp`、`suffix_array_random.cpp`：专项随机测试；
- `graph_random.cpp`：LCA、SCC、双连通分量、欧拉路、匹配、差分约束和可撤销并查集；
- `flow_random.cpp`：三种网络流与小规模穷举对拍，覆盖自环、重边和负环；
- `remaining_templates_random.cpp`：递推、变换、组合数、筛法、其他数据结构和字符串。
- `new_ds_random.cpp`、`new_tree_random.cpp`：带权并查集、主席树、Treap、01 Trie、树链剖分、虚树、点分治和 2-SAT；
- `new_flow_random.cpp`：上下界流、KM 和 Hopcroft-Karp；
- `new_math_random.cpp`、`new_poly_random.cpp`：数论、消元、FPS、FFT 和任意模数卷积；
- `new_string_random.cpp`、`new_offline_random.cpp`、`new_geometry_random.cpp`：字符串、离线查询和几何补充。

`mcmf_submission_standalone.cpp` 是需要题目输入的独立验证入口，不是无输入随机测试。

新增模板另有四组 `extra_*_random.cpp`，覆盖随机暴力对拍和数值边界；公开题验证使用 Library Checker 官方数据。题目对应、验证范围和复跑命令见 [验证说明](verify/README.md)。

`more_ds_random.cpp`、`more_graph_random.cpp` 覆盖吉司机线段树、可持久化数组、点分树和斯坦纳树的随机暴力对拍、重初始化与边界回归。

前批新增的 14 个片段由 `batch_math_random.cpp`、`batch_string_random.cpp` 和各专项 `*_random.cpp` 验证；包含匹配穷举、流量穷举、字符串穷举、几何独立真值和历史版本分叉。算法参考与改写来源见 [参考资料](verify/REFERENCES.md)。

参考库补充篇目由 `reference_basic_random.cpp`、`reference_string_random.cpp` 和 `reference_math_random.cpp` 验证。覆盖整点凸集和、版本合并、广义后缀自动机、回文分割、多项式幂投影以及六类有标号图的穷举计数。

常用补充由 `completion_math_random.cpp`、`completion_structures_random.cpp` 和 `min_rectangle_random.cpp` 验证，覆盖等距插值、线段树搜索、LIS、整除变换、函数图、斯特林数、二维哈希、包围矩形、区间集合、SG 和 Bostan–Mori；递归深链另加入 `deep_stack.cpp`。

## 接口索引

可能失败的接口使用 `bool` 加输出参数；只在返回 `true` 时使用输出。
逆元、模平方根和斯坦纳树的合法答案均非负，因此用 `-1` 表示失败。
模板不使用 `optional`、异常、具名类型转换或类型萃取；李超树整数和浮点插入分别调用。
比赛模板不使用 `tie` 元组比较、`move`；保留 lambda。比赛入口默认单测，多测时在循环前读入 `t`。
比赛模板和入口默认使用 `int` / `long long`，直接用 `cout` 输出。只有三维凸包的整数模式在计算法向量、判向和体积时使用 `__int128_t`。
所有整数中间量也必须满足源码头部的范围，不能只看最终答案；验证程序可用宽整数作独立真值，不印入册。
快速幂与逆元要求 `mod <= INT_MAX`，杜教筛要求 `n <= 4e9`；李超树、斜率优化和费用流须检查中间乘积。
CRT 与 Pollard–Rho 保留大模数范围，使用倍增模乘；Pollard–Rho 每次模乘为 `O(log n)`，较大半素数需关注时限。
本轮逐项修改与复验见 [竞赛接口审计](verify/AUDIT_CONTEST_INTERFACES_20261012.md)。
打印前的使用陷阱与处理记录见 [最终易用性审查](verify/AUDIT_PRINT_USABILITY_20261013.md)。

| 文件 | 对外接口 |
| --- | --- |
| `template/math/等距拉格朗日插值.cpp` | `LagrangeEq::build`、`query`；连续整数采样的线性时间求值，依赖 `组合数.cpp` |
| `template/math/高精度整数与分数.cpp` | `BigInt`、`Fraction` |
| `template/math/宽整数模乘.cpp` | `Wide`、`wide_mul` |
| `template/math/固定底数快速幂.cpp` | `FixedPower::init`、`pow` |
| `template/math/二进制最大公约数与位筛.cpp` | `binary_gcd`、`prime_flags` |
| `template/math/值域预处理最大公约数.cpp` | `GcdTable::init`、`query` |
| `template/math/任意模数原根枚举.cpp` | `min_root`、`all_roots` |
| `template/math/多维整除分块.cpp` | `quotient_blocks` |
| `template/math/杨辉三角.cpp` | `pascal` |
| `template/math/多项式微积分与转置卷积.cpp` | `poly_deriv`、`poly_integ`、`cyclic_fold`、`poly_corr`、`sparse_power` |
| `template/math/多项式平移与等比求值.cpp` | `taylor_shift`、`chirp_z`、`shift_samples` |
| `template/math/多项式幂投影.cpp` | `power_projection` |
| `template/math/分块快速阶乘.cpp` | `fast_factorial` |
| `template/math/拆系数浮点卷积.cpp` | `split_conv` |
| `template/math/半在线子集卷积.cpp` | `subset_recurrence` |
| `template/math/有标号图计数.cpp` | `GraphCount::connected`、`dag`、`strong`、`bipartite` |
| `template/others/最长上升子序列与方案.cpp` | `lis(a, strict)`；1-based 数组，返回严格递增 / 非递减子序列的下标方案 |
| `template/others/公历日期换算.cpp` | `day_number`、`civil_date` |
| `template/others/整数取整与前缀异或.cpp` | `floor_div`、`ceil_div`、`int_sqrt`、`int_log`、`prefix_xor` |
| `template/others/随机抽样与有标号树.cpp` | `Sampler::integer`、`real`、`sample`、`tree`、`mix` |
| `template/others/缓冲整数读写.cpp` | `FastInput::read`、`FastOutput::write`、`put`、`flush` |
| `template/math/约数与倍数变换与卷积.cpp` | `divisor_zeta`、`multiple_zeta`、`gcd_conv`、`lcm_conv`；支持合数模数 |
| `template/graph/函数图分解与跳跃.cpp` | `FuncGraph::build`、`jump`、`dis`；每点恰有一条出边，保存环与入环信息 |
| `template/math/两类斯特林数.cpp` | `stirling1`、`stirling2`、`stirling2_row`；无符号第一类、第二类与 NTT 求固定一行 |
| `template/string/二维哈希.cpp` | `Hash2D::build`、`query`；字节矩阵双模哈希，0-based 闭矩形 |
| `template/string/大字符集多模式匹配.cpp` | `SparseAC::insert`、`build`、`step(1, c)`、`count`，失配可回到根 1 |
| `template/string/广义后缀自动机.cpp` | `GSAM::extend(1, c)`、`insert`、`build`、`contains`、`distinct` |
| `template/string/后缀自动机双向扩展.cpp` | `BiSAM::build`、`prepend`、`append`、`lcs`，空串状态 `{1, 0}`，失败 `{0, 0}` |
| `template/string/回文半长后缀与最少分割.cpp` | `PalPartition::init`、`insert`、`build`、`half`、`series`、`cut` |
| `template/geometry/最小面积包围矩形.cpp` | `min_rectangle(hull)`；严格逆时针凸包，返回面积与四角，依赖 `点与向量.cpp` |
| `template/geometry/整点凸壳与闵可夫斯基和.cpp` | `IntHull::chain`、`hull`、`sum` |
| `template/ds/区间集合与最小未出现数.cpp` | `IntervalSet::insert`、`erase`、`contains`、`mex`、`clear`；维护整数半开区间的并 |
| `template/ds/整体加一与集合异或和.cpp` | `XorSet::add`、`add_one`、`query` |
| `template/others/博弈状态函数.cpp` | `grundy(g, sg)`；写入 SG 值，有向环返回 `false` |
| `template/math/线性递推快速求项.cpp` | `bostan_mori`、`linear_kth`；有理生成函数系数与大阶递推，依赖 `多项式基本运算.cpp` |
| `template/ds/可持久化二进制字典树.cpp` | `PXorTrie::init`、`insert`、`merge`、`max_xor(left, right, x, ans)`；空差集返回 `false` |
| `template/ds/二维最近邻.cpp` | `KDTree::build`、`nearest(x, y, ans, exclude)`、`query`；最近邻为空返回 `false` |
| `template/graph/第几短游走.cpp` | `KWalk::init`、`add_edge`、`query(s, t, k)`；非负边权，按边序列区分游走 |
| `template/graph/上下界最小费用流.cpp` | `LRCostFlow::init`、`add_edge`、`add_supply`、`solve`；上下界与点的净供给，支持负费用与负环 |
| `template/graph/支配树.cpp` | `Dominator::init`、`add_edge`、`build(root)`；`idom[root] = root`，不可达为 0 |
| `template/graph/一般图最大权匹配.cpp` | `WBlossom::init`、`add_edge`、`solve`；一般图最大总权匹配，`match` 保存方案 |
| `template/graph/最大团与最大独立集.cpp` | `MaxClique::init`、`add_edge`、`clique`、`indep`；返回精确最优顶点集合 |
| `template/math/积性函数求和.cpp` | `Min25::init`、`sum`、`pi`；素数处至多二次多项式，传入素数幂回调 |
| `template/math/单纯形与线性规划.cpp` | `Simplex::solve(A, b, c)`；最大化 `c*x`，约束 `A*x <= b`、`x >= 0` |
| `template/string/林登分解.cpp` | `duval(s)`；返回含 0 和 n 的分界点，0-based 半开区间 |
| `template/string/极大周期子串.cpp` | `runs(s)`；返回 `{最小周期, l, r}`，依赖 `后缀数组.cpp` |
| `template/geometry/圆面积并与周长并.cpp` | `circle_union(cs)`；返回圆并的面积与周长，依赖 `点与向量.cpp`、`直线与线段.cpp`、`圆.cpp` |
| `template/geometry/三维凸包.cpp` | `P3`、`Hull3D::build(ps, eps, integer, seed)`、`area`、`volume`；随机增量与冲突图，期望 O(n log n)，可选精确整数判向 |
| `template/geometry/二维凸包最大点积查询.cpp` | `HullQuery::build`、`query(a, b, ans)`、`contains`；独立整点凸包，最大点积查询 O(log n)，空集返回 false |
| `template/geometry/二维动态凸包.cpp` | `DynamicHull::add`、`erase(id)`、`query`、`snapshot`、`contains`；依赖 `HullQuery`，分块在线插入删除，重复点按编号分别删除 |
| `template/others/舞蹈链精确覆盖.cpp` | `DLX::init`、`add_row`、`solve(rows)`；写入精确覆盖行编号，无解返回 `false` |
| `template/ds/吉司机线段树.cpp` | `Beats::init`、`add`、`chmin`、`chmax`、`query`、`query_min`、`query_max`；区间加、截断、和与最值 |
| `template/ds/可持久化数组.cpp` | `PArray::init`、`modify(root, pos, value)`、`query(root, pos)`；`root` 为初始根，修改返回新根 |
| `template/graph/点分树.cpp` | `CentroidTree::init`、`add_edge`、`build`、`modify(u, delta)`、`query(u, radius)`；动态点权的距离范围和 |
| `template/graph/最小斯坦纳树.cpp` | `Steiner::init`、`add_edge`、`solve(terminals)`；最小连接代价，不可连通返回 `-1` |
| `template/math/子集卷积.cpp` | `subset_conv(a, b, mod)`；0-based 位掩码，支持合数模数 |
| `template/math/多项式多点求值与快速插值.cpp` | `Multipoint::build`、`eval`、`interp`；依赖 `多项式基本运算.cpp`，固定模数 `998244353` |
| `template/graph/重构树.cpp` | `KruskalTree::add_edge`、`build(rev)`、`lca`、`query(u, v, ans)`；不连通返回 `false` |
| `template/graph/圆方树.cpp` | `block_cut_tree(n, blocks)`；输入点双顶点列表，返回广义圆方森林 |
| `template/graph/边双缩点树.cpp` | `bridge_tree(cnt, bel, edges)`；返回保留原桥编号的缩点森林 |
| `template/graph/长链剖分与祖先查询.cpp` | `KthAncestor::add_edge`、`build(root)`、`query(u, k)`；长链剖分，查询 `O(1)` |
| `template/graph/最小割树.cpp` | `GomoryHu::add_edge`、`build`、`query`；依赖 `最大流.cpp`，无向非负容量 |
| `template/ds/李超线段树.cpp` | `LiChao::add_line`、`add_seg`；浮点用 `add_line_real`、`add_seg_real`；`query_id`、浮点 `query`；仅整数直线用 `query_int(x, ans)` |
| `template/ds/左偏树与可并堆.cpp` | `LeftistHeap::init`、`push`、`merge`、`top`、`pop`；合并与删除返回新根 |
| `template/others/单调栈与左右最近更小与更大.cpp` | `monotonic_bounds(a, greater = false)`；左右最近严格更小 / 更大元素 |
| `template/others/单调凸包与斜率优化.cpp` | `CHT::add`、`query`、`clear`；斜率不增、横坐标不减、求最小值 |
| `template/math/快速幂与逆元.cpp` | `pow_mod`、`linear_inverse`、`batch_inverse`；`mod <= INT_MAX`，逆元要求质数模数 |
| `template/math/矩阵求逆.cpp` | `matrix_inv(a, mod, b)`；写入逆矩阵，不可逆返回 `false` |
| `template/math/原根.cpp` | `primitive_root`；质数模数，依赖 `素性测试与整数分解.cpp` |
| `template/ds/并查集.cpp` | `DSU::init`、`find`、`merge`、`same`、`size`，`cnt` 为连通块数 |
| `template/ds/树状数组.cpp` | `Fenwick::init`、`add`、`query`；单点加、前缀和与区间和 |
| `template/ds/可撤销并查集.cpp` | `RollbackDSU::merge`、`snapshot`、`rollback` |
| `template/ds/线段树与树上二分.cpp` | `SegTree::init`、`modify`、`query`、`first_ge`、`last_ge`、`kth`；`kth` 要求所有元素非负 |
| `template/ds/线段树分治.cpp` | `init(n, q)`、`add(l, r, id)`、`dfs(1, 1, q)`。全局 `edge` 存边，`ask[t]` 存询问，`ans[t]` 存答案。示例依赖 `可撤销并查集.cpp` |
| `template/geometry/点与向量.cpp` | `P`、`db`、`EPS`、`sign`、`cmp`、`rad`；正 X 轴极角序 `polar_cmpX`，任意非零射线起排用 `sort(v.begin(), v.end(), polar_cmp(dir))` |
| `template/geometry/直线与线段.cpp` | `Line`、`isLL`、`isSS`、`isLS`、`onSeg`、`proj`、`reflect`、`nearest`、`disSS` 等 |
| `template/geometry/多边形.cpp` | `area`、`convexCut`；一般简单多边形用 `contain(ps, p)`，O(n)；有序严格凸多边形用 `containConvex(ps, p)`，O(log n) |
| `template/geometry/凸包与直径与闵可夫斯基和.cpp` | `convexHull`、`convexHullNonStrict`、`checkConvexHull`（简单多边形的逆时针凸性）、`convexDiameter`（顺逆时针均可）、`MincowskySum` |
| `template/geometry/嵌套凸多边形切线.cpp` | `NestedHull::build(p, q)`；`left / right` 两侧切点，`l / r` 展开合法弦区间，依赖 `点与向量.cpp`，旋转卡壳 O(n + m) |
| `template/graph/二分图匹配.cpp` | `Kuhn::add_edge`、`solve` |
| `template/graph/桥.cpp` | `Bridge::add_edge`、`find` |
| `template/graph/割点.cpp` | `CutVertex::add_edge`、`find` |
| `template/graph/差分约束.cpp` | `Diff::add`、`solve`；全 0 初始化，负环返回 false；使用 ll，松弛中间量不得溢出 |
| `template/graph/堆优化最短路.cpp` | `dijkstra` |
| `template/graph/树上启发式合并.cpp` | `DSUOnTree::add_edge`、`build(root)`；按题意补全 `add`、`del`、`query` |
| `template/graph/有向图欧拉路.cpp` | `euler_d` |
| `template/graph/无向图欧拉路.cpp` | `euler_u` |
| `template/graph/最小生成树.cpp` | `Edge`、`MST`、`kruskal`；结果为 `sum`、`ids`、`ok` |
| `template/graph/倍增最近公共祖先.cpp` | `LCA::add_edge`、`build`、`lca` |
| `template/graph/最大流.cpp` | `Dinic::add_edge`、`flow` |
| `template/graph/势能最短路费用流.cpp` | `MCMF::add_edge`、`flow`；无负环常规题 |
| `template/graph/容量缩放费用流.cpp` | `ScalingMCMF::add_edge`、`flow`；UOJ 487 / Capacity Scaling |
| `template/graph/强连通分量.cpp` | `SCC::add_edge`、`build`，`bel` 保存分量编号 |
| `template/graph/点双连通分量.cpp` | `VBCC::add_edge`、`build`、`bcc`（每项的 `v` 为顶点，`e` 为边编号） |
| `template/graph/边双连通分量.cpp` | `EBCC::add_edge`、`build`、`bcc`（每项含 `v`、`e`）、`bel`、`is_bridge` |
| `template/math/自适应辛普森积分.cpp` | `simpson` |
| `template/math/组合数.cpp` | `Comb::init`、`choose` |
| `template/math/快速沃尔什变换.cpp` | `fwt_or`、`fwt_and`、`fwt_xor` 及逆变换 |
| `template/math/快速数论变换与多项式乘法.cpp` | `ntt`、`multiply` |
| `template/math/线性筛素数.cpp` | `primes` |
| `template/math/线性筛积性函数.cpp` | `Sieve::build`，`prime`、`lp`、`phi`、`mu` |
| `template/math/整除分块.cpp` | `div_blocks` |
| `template/math/异或线性基.cpp` | `Basis::insert`、`contains`、`max_xor`、`kth(k, ans)`；0-based，包含 0，越界返回 `false` |
| `template/others/笛卡尔树.cpp` | `Cartesian::build` |
| `template/others/莫队.cpp` | `Mo::Query`、`Mo::solve(n, qs)`；按题意补全 `add`、`del`、`answer` |
| `template/others/滑动窗口最值.cpp` | `window_min`、`window_max` |
| `template/others/稀疏表.cpp` | `ST::build`、`query`、`SparseTable<T, op>` |
| `template/others/常用定义.cpp` | 传入模数的 `add(x, y, mod)`、`sub(x, y, mod)` |
| `template/others/三分搜索.cpp` | `ternary_min`、`ternary_max` |
| `template/string/多模式匹配自动机.cpp` | `AC::insert`、`build`、`query` |
| `template/string/字符串匹配.cpp` | `get_pi`、`kmp` |
| `template/string/最长回文子串.cpp` | `Manacher::build`、`query`、`longest` |
| `template/string/后缀自动机.cpp` | `SAM::build`、`count`、`query` |
| `template/string/字典树.cpp` | `Trie::clear`、`insert`、`find`、`prefix`、`count`，根为 1，前缀不存在时 `find` 返回 0 |
| `template/others/离散化.cpp` | `discretize(a, key)`；返回 1-based 编号，`key` 输出排序去重后的值，恢复为 `key[id[i] - 1]` |
| `template/string/后缀数组.cpp` | `SA::build`、`lcp` |
| `template/graph/欧拉序最近公共祖先.cpp` | `EulerLCA::add_edge`、`build`、`lca` |
| `template/graph/换根动态规划与距离和.cpp` | `reroot` |
| `template/graph/树的直径.cpp` | `tree_diameter` |
| `template/graph/拓扑排序.cpp` | `topo(g, order)`；写入拓扑序，有环返回 `false` |
| `template/others/树哈希.cpp` | `tree_hash(g, root = 1)` |
| `template/math/矩阵快速幂.cpp` | `matrix_mul`、`matrix_pow` |
| `template/math/拉格朗日插值.cpp` | `lagrange` |
| `template/math/最短线性递推.cpp` | `bm`、`kth` |
| `template/ds/带权与异或并查集.cpp` | `WDSU`、`XDSU`：`init`、`find`、`merge`、`query(u, v, ans)`；不连通返回 `false` |
| `template/ds/主席树.cpp` | `PST::build`、`kth`、`count` |
| `template/ds/无旋平衡树.cpp` | `Treap::insert`、`erase`、`rank`、`kth(k, ans)`、`pre(x, ans)`、`suf(x, ans)`；`SeqTreap::insert`、`erase`、`reverse`、`query`、`at` |
| `template/ds/二进制字典树.cpp` | `XorTrie::init`、`insert`、`erase`、`max_xor(x, ans)`；空集返回 `false` |
| `template/graph/树链剖分.cpp` | `HLD::add_edge`、`build`、`lca`、`path`；子树区间为 `[in[u], out[u]]` |
| `template/graph/二元可满足性.cpp` | `SAT::add`、`force`、`solve`，`ans` 保存布尔解 |
| `template/graph/虚树.cpp` | `VTree::add_edge`、`build`、`query`；`nodes` 为虚树节点，`t` 为带距离的虚树边 |
| `template/graph/点分治.cpp` | `Centroid::add_edge`、`query(k)`，统计距离不超过 `k` 的无序点对 |
| `template/graph/上下界网络流.cpp` | `LRFlow::add_edge`、`solve`；无参为可行循环流，`solve(s, t, mode)` 求可行 / 最大 / 最小流，`f` 保存各边流量 |
| `template/graph/二分图最大权匹配.cpp` | `KM::add_edge`、`solve`；最大权左侧完全匹配，`ml` / `mr` 为匹配 |
| `template/graph/分层增广二分图匹配.cpp` | `HK::add_edge`、`solve`、`cover`；`cover` 在最大匹配后返回最小点覆盖 |
| `template/math/扩展欧几里得与中国剩余定理.cpp` | `exgcd`、`inv`（无逆元返回 `-1`）、`crt(r, m, ans, mod)`（无解或 lcm 超出 ll 返回 `false`） |
| `template/math/离散对数.cpp` | `bsgs`、`exbsgs`，返回最小非负指数或 `-1` |
| `template/math/卢卡斯定理.cpp` | `Lucas::init`、`choose` |
| `template/math/素性测试与整数分解.cpp` | `is_prime`、`factor`，支持 64 位无符号整数 |
| `template/math/高斯消元.cpp` | `gauss`、`gauss_mod`、`gauss_xor`；返回 `0` 无解 / `1` 唯一解 / `2` 多解 |
| `template/math/多项式基本运算.cpp` | `FPS::mul`、`inv`、`ln`、`exp`、`pow`、`divmod`；`sqrt(a, n, ans)` 无解返回 `false`，模数 `998244353` |
| `template/math/快速傅里叶变换与任意模数卷积.cpp` | `fft`、`fft_mul`、`conv_mod`，后者为任意正 `int` 模数的精确卷积 |
| `template/string/扩展字符串匹配.cpp` | `get_z`、`exkmp`，字符串位置为 0-based |
| `template/string/字符串哈希.cpp` | `Hash::build`、`query`、`lcp`，双模哈希 |
| `template/string/回文自动机.cpp` | `PAM::init`、`insert`、`build`、`distinct`、`count` |
| `template/string/最小表示法.cpp` | `min_rotation`，返回最小循环表示的起始位置 |
| `template/others/分治三维偏序.cpp` | `dominance`，统计每点被其他点三维支配的数量 |
| `template/others/整体二分与动态区间第几小.cpp` | `KthOffline::init`、`modify`、`query`、`solve`，离线求带修改区间第 k 小 |
| `template/geometry/圆.cpp` | `Circle`、`isCL`、`isCC`、`tangent_points`、`common_tangents`、`circle_area`、`circumcircle(a, b, c, ans)`、`diameter_circle` |
| `template/geometry/半平面交.cpp` | `half_plane` |
| `template/geometry/最小圆覆盖.cpp` | `min_circle` |
| `template/geometry/平面最近点对.cpp` | `ClosestPair::build`，返回原下标，`d2` 为最短距离平方 |
| `template/geometry/凸多边形包含查询.cpp` | `ConvexQuery::build`、`query`，返回 0 外部 / 1 边界 / 2 内部 |
| `template/geometry/矩形面积并与周长并.cpp` | `RectUnion::solve`，返回矩形并的面积与周长 |
| `template/ds/仿射线段树.cpp` | `AffineSeg::init`、`modify`、`query`；修改为乘后加 |
| `template/ds/单侧最值线段树.cpp` | `AddMinMaxSeg<>` 支持 `add`、`chmin`、最小值查询；`AddMinMaxSeg<false>` 对应 `add`、`chmax`、最大值查询。两版均用 `modify(l, r, d, v)` 先加后取最值 |
| `template/ds/区间加与截断线段树.cpp` | `ClampSeg::init`、`add`、`chmin`、`chmax`、`modify(l,r,d,lo,hi)`、`query`；先加再截断，查询返回最小值和最大值 |
| `template/ds/二维树状数组.cpp` | `Fenwick2D::build`、`add`、`query`，离线收集更新坐标，查询闭矩形 |
| `template/ds/动态开点线段树合并与分裂.cpp` | `MergeSegTree::init`、`add`、`query`、`kth`、`merge`、`split`；合并消耗源根 |
| `template/ds/动态树.cpp` | `LCT::init`、`same`、`link`、`cut`、`modify`、`query`；维护点权路径和 |
| `template/graph/离线动态连通性.cpp` | `DynConn::init`、`add`、`erase`、`query`、`solve` |
| `template/graph/零一最短路.cpp` | `bfs01`，边权只能为 0 或 1 |
| `template/graph/全源最短路.cpp` | `floyd`，原地更新距离矩阵，返回是否无负环 |
| `template/graph/重赋权全源最短路.cpp` | `Johnson::init`、`add_edge`、`solve(dis)`；写入距离矩阵，存在负环返回 `false` |
| `template/graph/全局最小割.cpp` | `MinCut::init`、`add_edge`、`solve`，返回割权与一侧顶点 |
| `template/graph/最小树形图.cpp` | `DMST::init`、`add_edge`、`solve(root, ans)`；写入最小权，不可达返回 `false` |
| `template/graph/一般图匹配.cpp` | `Blossom::init`、`add_edge`、`solve`，`match` 保存匹配 |
| `template/math/类欧几里得.cpp` | `floor_sum`，返回 `ll`，支持有符号参数，所有中间量须放入 `ll` |
| `template/math/二次剩余.cpp` | `sqrt_mod`；质数模数，不存在平方根返回 `-1` |
| `template/math/杜教筛.cpp` | `DuJiao::init`、`phi`、`mu`；前缀和返回 `ll`，`n <= 4e9` |
| `template/math/扩展卢卡斯定理.cpp` | `ExLucas::init`、`choose`，任意正 `int` 模数，预处理规模受质数幂大小限制 |
| `template/math/行列式与矩阵树定理.cpp` | `det`、`matrix_tree`，质数模数；有向版本为从根向外的树 |
| `template/others/回滚莫队.cpp` | `MoRollback::solve(n, qs)`；补全按下标加入的 `add`、保存和恢复状态的 `snapshot`、`rollback`，以及记录答案的 `answer` |
| `template/others/带修改莫队.cpp` | `MoModify::init`、`modify`、`query`、`solve()`；补全 `add`、`del`、`answer`，按值增删 |
| `template/others/树上莫队.cpp` | `MoTree::init`、`add_edge`、`build`、`query`、`solve()`；补全 `add`、`del`、`answer`，按点增删 |
| `template/others/决策单调性.cpp` | `dc_dp(prev, cost)` 分治计算一层，`binary_stack_dp(n, cost, base)` 二分栈顺序递推；均取最小值，`cost(l, r)` 为闭区间费用 |
| `template/others/单调队列多重背包.cpp` | `bounded_knapsack`，加入一种物品的多重背包转移 |
| `template/string/位集优化最长公共子序列.cpp` | `bitset_lcs`，只求 LCS 长度，支持任意字节 |

## 约定

- 图和树模板通常使用 1-based 顶点编号；具体例外写在文件注释中。
- `template/math/快速数论变换与多项式乘法.cpp` 使用模数 `998244353`。
- `template/math/拉格朗日插值.cpp` 要求横坐标在模数意义下互异且模数为质数。
- `template/graph/树的直径.cpp` 的边权默认为非负数。
- `template/graph/换根动态规划与距离和.cpp` 是“所有点到所有点距离和”的换根 DP 实例；其他换根转移需按题目修改。
- 莫队与 DSU on Tree 使用结构体成员维护题目状态。先按文件尾示例替换成员声明，再按题意修改统计方式。
- `template/graph/树上启发式合并.cpp` 的 `add` 与 `del` 必须互为逆操作；`query(u)` 记录子树答案，`build(root)` 结束后统计状态恢复为空。
- 莫队每次 `solve` 前须清空题目统计状态；普通莫队和回滚莫队按下标，带修改莫队按值，树上莫队按顶点。回滚莫队求解结束后恢复空状态。
- `template/others/树哈希.cpp` 是随机化哈希，不能当作严格同构判定。
- 李超树的整数参数使用有理数精确比较，交叉乘积等全部中间量须放入 `ll`；所有横坐标在 `[0, 40000]` 且 `|k|`、`|b|`、`|y| <= 10^9` 是充分范围。浮点参数仍为浮点比较，不要混用后仍要求精确判等。
- 李超树按整个密集区间分配约 `4 * (R - L + 1)` 个 `int`，不是动态开点或坐标压缩；坐标范围必须能存下。`query` 是浮点近似值；整数 DP 只用 `add_line`，并在 `query_int(x, ans)` 返回 `true` 后读取 `ll` 答案。
- 回滚莫队的示例求相同值的最大下标差；其余莫队和树上启发式合并的示例统计不同值 / 颜色数。示例中的值域须先离散化；带修改莫队还要包含所有将来修改的值。
- `CHT` 仅用于斜率不增、查询横坐标不减的最小值问题；不满足单调性时使用李超树等结构。
