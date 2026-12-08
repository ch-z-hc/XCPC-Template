/*
依赖「后缀自动机」。在固定小写文本上双向扩展子串，状态为 (节点, 长度)。
从 (1, 0) 出发，prepend 向左、append 向右加字符，失败返回 (0, 0)。建表 O(n)，单次扩展 O(1)。
*/

struct BiSAM {
    SAM sam;
    string s;
    V < int > pos;
    V < array < int, 26 > > go;

    BiSAM() {}
    BiSAM(const string &text) { build(text); }

    void build(const string &text) {
        s = text;
        sam.clear();
        pos.assign(2, -1);
        for (int i = 0; i < int(s.size()); i ++) {
            int u = sam.extend(s[i]);
            pos.resize(sam.tr.size(), -1);
            pos[u] = i;
        }
        V < V < int > > child(pos.size());
        for (int v = 2; v < int(pos.size()); v ++) child[sam.tr[v].fa].push_back(v);
        go.assign(pos.size(), {});
        auto dfs = [&](auto &&self, int u) -> void {
            for (int v : child[u]) {
                self(self, v);
                pos[u] = pos[v];
                go[u][s[pos[v] - sam.tr[u].len] - 'a'] = v;
            }
        };
        dfs(dfs, 1);
    }

    pii prepend(pii state, char c) {
        auto [u, len] = state;
        if (!u) return {0, 0};
        if (len == sam.tr[u].len) {
            u = go[u][c - 'a'];
            if (!u) return {0, 0};
        } else if (s[pos[u] - len] != c) return {0, 0};
        return {u, len + 1};
    }

    pii append(pii state, char c) {
        int u = state.fi;
        if (!u || !(u = sam.tr[u].ch[c - 'a'])) return {0, 0};
        return {u, state.se + 1};
    }
};

/*
BiSAM b("ababa");
auto st = b.append({1, 0}, 'b'); st = b.prepend(st, 'a');
*/
