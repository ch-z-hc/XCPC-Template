/*
小写字母多模式匹配，模式非空，先插入再建表，追加模式后须重建。
S 个节点、p 个模式串，建表 O(26S)，单次文本查询 O(|s| + S + p)。
根为 1，空儿子为 0。失配可退回根继续扫描。query 按从 0 开始的模式编号返回次数。
*/

struct AC {
    struct Node {
        array < int, 26 > ch{}, go{};
        int fail = 0;
    };

    V < Node > tr;
    V < int > pos, ord;

    AC() { clear(); }

    void clear() {
        tr.assign(2, Node{});
        pos.clear(); ord.clear();
    }

    int insert(const string &s) {
        int u = 1;
        for (char c : s) {
            int x = c - 'a';
            if (!tr[u].ch[x]) {
                tr[u].ch[x] = int(tr.size());
                tr.emplace_back();
            }
            u = tr[u].ch[x];
        }
        int id = int(pos.size());
        pos.push_back(u);
        return id;
    }

    void build() {
        ord = {1};
        for (int i = 0; i < int(ord.size()); i ++) {
            int u = ord[i];
            for (int c = 0; c < 26; c ++) {
                int v = tr[u].ch[c];
                int fallback = u == 1 ? 1 : tr[tr[u].fail].go[c];
                tr[u].go[c] = v ? v : fallback;
                if (v) {
                    tr[v].fail = fallback;
                    ord.push_back(v);
                }
            }
        }
    }

    V < ll > query(const string &s) {
        V < ll > cnt(tr.size()), ans(pos.size());
        int u = 1;
        for (char c : s) {
            u = tr[u].go[c - 'a'];
            cnt[u] ++;
        }
        for (int i = int(ord.size()) - 1; i > 0; i --) {
            int v = ord[i];
            cnt[tr[v].fail] += cnt[v];
        }
        for (int i = 0; i < int(pos.size()); i ++) ans[i] = cnt[pos[i]];
        return ans;
    }
};

/*
AC ac; ac.clear();
int id = ac.insert("aba"); ac.build();
auto cnt = ac.query("ababa");
*/
