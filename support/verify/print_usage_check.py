"""检查模板公共约定与可回调框架的直接编译运行。"""
from pathlib import Path
import re
import subprocess

ROOT = Path(__file__).resolve().parents[2]
OUT = ROOT / "build/print-usage"


def run_example(path, body):
    source = (ROOT / path).read_text(encoding="utf-8")
    printed = source.rsplit("/*", 1)[1].split("*/", 1)[0]
    assert body.count("PRINTED_EXAMPLE") == 1, path
    body = body.replace("PRINTED_EXAMPLE", printed)
    generated = OUT / Path(path).name
    generated.write_text(source + "\nint main() {\n" + body + "\n}\n", encoding="utf-8")
    executable = generated.with_suffix("")
    subprocess.run(["g++", "-std=c++17", "-O2", "-Wall", "-Wextra", "-pedantic",
                    "-fsanitize=address,undefined", "-fno-sanitize-recover=all",
                    "-include", str(ROOT / "support/verify/contest_preamble.hpp"), str(generated), "-o", str(executable)], check=True)
    subprocess.run([str(executable)], check=True)
    print(f"PASS: direct callback example, {path}", flush=True)


def main():
    OUT.mkdir(parents=True, exist_ok=True)
    preamble = (ROOT / "support/verify/contest_preamble.hpp").read_text().splitlines()
    defaults = {line for line in preamble if line and line != "#pragma once"}
    starter = (ROOT / "support/tools/contest_main.cpp").read_text().splitlines()
    assert defaults <= set(starter)
    for path in (ROOT / "template").glob("*/*.cpp"):
        assert defaults.isdisjoint(line.strip() for line in path.read_text().splitlines()), path
    for path in (ROOT / "template").glob("*/*.cpp"):
        assert not re.search(r"\b(?:tie|move)\s*\(", path.read_text(encoding="utf-8")), path
        assert "boost::" not in path.read_text(encoding="utf-8"), path
    print("PASS: contest snippets contain no tie, move, or Boost dependencies", flush=True)
    for path in list((ROOT / "template").glob("*/*.cpp")) + [ROOT / "support/tools/contest_main.cpp"]:
        assert not re.search(r"\bconstexpr\b", path.read_text(encoding="utf-8")), path
    print("PASS: contest snippets and starter contain no constexpr", flush=True)
    qualifier = OUT / "qualifier_usage"
    subprocess.run(["g++", "-std=c++17", "-O0", "-Wall", "-Wextra", "-pedantic",
                    str(ROOT / "support/verify/fixtures/qualifier_usage.cpp"), "-o", str(qualifier)], check=True)
    subprocess.run([str(qualifier)], check=True)
    run_example("template/others/莫队.cpp", """
    int n = 5, m = 3;
    V < int > a{0, 1, 2, 1, 3, 2};
    V < Mo::Query > qs{{1, 3, 0}, {2, 5, 1}, {4, 4, 2}};
    {
        PRINTED_EXAMPLE
        assert(ans == V < int >({2, 3, 1}));
    }
    """)
    run_example("template/others/回滚莫队.cpp", """
    mt19937 rng(5906);
    for (int rep = 0; rep < 1500; rep ++) {
        int n = 1 + rng() % 60;
        int q = rng() % (2 * n + 1);
        int m = rep % 4 == 0 ? 1 : 1 + rng() % n;
        V < int > a(n + 1);
        for (int i = 1; i <= n; i ++) a[i] = rep % 4 == 1 ? i : 1 + rng() % m;
        if (rep % 4 == 1) m = n;
        V < MoRollback::Query > qs;
        V < int > expected(q);
        for (int id = 0; id < q; id ++) {
            int l = 1 + rng() % n, r = 1 + rng() % n;
            if (l > r) swap(l, r);
            if (id == 0) l = 1, r = n;
            if (id == 1) r = l;
            qs.push_back({l, r, id});
            for (int i = l; i <= r; i ++)
                for (int j = i + 1; j <= r; j ++)
                    if (a[i] == a[j]) expected[id] = max(expected[id], j - i);
        }
        shuffle(qs.begin(), qs.end(), rng);
        PRINTED_EXAMPLE
        assert(ans == expected && hist.empty() && best == 0);
        assert(first == V < int >(m + 1) && last == first);
    }
    """)
    run_example("template/others/带修改莫队.cpp", """
    {
        V < int > a{0, 1, 2, 1};
        int m = 3, p = 1, x = 3, l = 1, r = 3;
        PRINTED_EXAMPLE
        assert(ans[id] == 3);
    }
    MoModify mo; mo.init({0, 1, 2, 1, 3, 2});
    mo.query(1, 5); mo.modify(3, 4); mo.query(1, 3);
    mo.modify(2, 1); mo.query(1, 3);
    for (int repeat = 0; repeat < 2; repeat ++) {
        V < int > cnt(5), ans(mo.qs.size()); int kinds = 0;
        mo.solve(
            [&](int x) { if (cnt[x] ++ == 0) kinds ++; },
            [&](int x) { if (-- cnt[x] == 0) kinds --; },
            [&](int id) { ans[id] = kinds; });
        assert(ans == V < int >({3, 3, 2}));
    }
    """)
    run_example("template/others/树上莫队.cpp", """
    {
        int n = 3, m = 2, u = 1, v = 3;
        V < pii > edges{{1, 2}, {2, 3}}; V < int > color{0, 1, 2, 1};
        PRINTED_EXAMPLE
        assert(ans[id] == 2);
    }
    MoTree mo(5); mo.add_edge(1, 2); mo.add_edge(1, 3);
    mo.add_edge(3, 4); mo.add_edge(3, 5); mo.build();
    mo.query(2, 4); mo.query(4, 5); mo.query(3, 3); mo.query(2, 5);
    V < int > color = {0, 1, 2, 1, 3, 2};
    for (int repeat = 0; repeat < 2; repeat ++) {
        V < int > cnt(4), ans(mo.qs.size()); int kinds = 0;
        mo.solve(
            [&](int u) { if (cnt[color[u]] ++ == 0) kinds ++; },
            [&](int u) { if (-- cnt[color[u]] == 0) kinds --; },
            [&](int id) { ans[id] = kinds; });
        assert(ans == V < int >({3, 3, 1, 2}));
    }
    """)
    run_example("template/graph/树上启发式合并.cpp", """
    {
        int n = 3, m = 2;
        V < pii > edges{{1, 2}, {2, 3}}; V < int > color{0, 1, 2, 1};
        PRINTED_EXAMPLE
        assert(ans == V < int >({0, 2, 2, 1}));
    }
    DSUOnTree dsu(5); dsu.add_edge(1, 2); dsu.add_edge(1, 3);
    dsu.add_edge(3, 4); dsu.add_edge(3, 5);
    V < int > color = {0, 1, 2, 1, 3, 2};
    for (int repeat = 0; repeat < 2; repeat ++) {
        V < int > cnt(4), ans(6); int kinds = 0;
        dsu.solve(1,
            [&](int u) { if (cnt[color[u]] ++ == 0) kinds ++; },
            [&](int u) { if (-- cnt[color[u]] == 0) kinds --; },
            [&](int u) { ans[u] = kinds; });
        assert(ans == V < int >({0, 3, 1, 3, 1, 1}));
        assert(kinds == 0 && cnt == V < int >(4, 0));
    }
    """)
    entry = (ROOT / "support/tools/contest_main.cpp").read_text(encoding="utf-8")
    entry = entry.replace("void solve() {",
                          "void solve() { int x; cin >> x; cout << x << '\\n';", 1)
    path = OUT / "contest_entry.cpp"
    path.write_text(entry, encoding="utf-8")
    binary = path.with_suffix("")
    subprocess.run(["g++", "-std=c++17", "-O2", "-Wall", "-Wextra", "-pedantic",
                    str(path), "-o", str(binary)], check=True)
    result = subprocess.run([str(binary)], input="37\n", capture_output=True, text=True, check=True)
    assert result.stdout == "37\n", result.stdout
    print("PASS: single-case entry preserves the first input value", flush=True)


if __name__ == "__main__":
    main()
