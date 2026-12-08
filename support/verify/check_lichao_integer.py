"""用 Python 任意精度整数核对动态开点纯整数李超树；覆盖小值域全点与大值域 [-10^9, 10^9] 直线/线段混合。"""
from pathlib import Path
import random
import subprocess

ROOT = Path(__file__).resolve().parents[2]
NEG_INF = -(1 << 63)


def run_suite(binary, rng, wide, cases):
    for test in range(cases):
        if wide:
            L, R = -10**9, 10**9
            if test % 5 == 1:
                L, R = 0, 10**9
            elif test % 5 == 2:
                L, R = -10**9, 0
            steps = 160
        else:
            L, R = -20, 20
            if test % 10 == 1:
                L, R = 7, 7
            elif test % 10 == 2:
                L, R = 5, 3
            steps = 120

        segs = []
        ops = []
        expected = []
        hot = [L, R] if L <= R else [0]
        if L <= 0 <= R:
            hot.append(0)

        for step in range(steps):
            mode = rng.randrange(5)
            if mode == 0:
                if wide:
                    k = rng.randint(-10**9, 10**9)
                    b = rng.randint(-10**18, 10**18)
                else:
                    k = rng.randint(-30, 30)
                    b = rng.randint(-100, 100)
                ops.append(f"1 {k} {b}")
                if L <= R:
                    segs.append((L, R, k, b))
            elif mode <= 2:
                if wide:
                    l = rng.randint(L - 50, R + 50)
                    r = rng.randint(L - 50, R + 50)
                    k = rng.randint(-10**9, 10**9)
                    b = rng.randint(-10**18, 10**18)
                else:
                    l = rng.randint(L - 10, R + 10)
                    r = rng.randint(L - 10, R + 10)
                    k = rng.randint(-30, 30)
                    b = rng.randint(-100, 100)
                if step % 9 != 0 and l > r:
                    l, r = r, l
                if step % 13 == 0:
                    r = l
                ops.append(f"2 {l} {r} {k} {b}")
                cl, cr = max(l, L), min(r, R)
                if cl <= cr:
                    segs.append((cl, cr, k, b))
                    hot.extend([cl, cr])
                    if cl > L:
                        hot.append(cl - 1)
                    if cr < R:
                        hot.append(cr + 1)
            else:
                if L > R:
                    x = 0
                elif rng.randrange(2) == 0:
                    x = rng.choice(hot)
                else:
                    x = rng.randint(L, R)
                ops.append(f"0 {x}")
                best = NEG_INF
                for sl, sr, sk, sb in segs:
                    if sl <= x <= sr:
                        val = sk * x + sb
                        if val > best:
                            best = val
                expected.append(best)

        if not wide and L <= R:
            for x in range(L, R + 1):
                ops.append(f"0 {x}")
                best = NEG_INF
                for sl, sr, sk, sb in segs:
                    if sl <= x <= sr:
                        val = sk * x + sb
                        if val > best:
                            best = val
                expected.append(best)

        data = f"{L} {R} {len(ops)}\n" + "\n".join(ops) + "\n"
        run = subprocess.run([str(binary)], input=data, capture_output=True, text=True, timeout=20)
        assert run.returncode == 0, (wide, test, run.stderr)
        got = list(map(int, run.stdout.split()))
        assert got == expected, (wide, test, got[:10], expected[:10])


def main():
    out = ROOT / "build/linux-verify"
    out.mkdir(parents=True, exist_ok=True)
    binary = out / "lichao_integer"
    subprocess.run([
        "g++", "-std=c++17", "-O2", "-g", "-Wall", "-Wextra", "-pedantic",
        "-D_GLIBCXX_ASSERTIONS", "-fsanitize=address,undefined", "-fno-sanitize-recover=all",
        str(ROOT / "support/verify/oj/lichao_integer.cpp"), "-o", str(binary),
    ], check=True)
    rng = random.Random(20261011)
    run_suite(binary, rng, wide=False, cases=200)
    run_suite(binary, rng, wide=True, cases=200)
    print("PASS: Li Chao, 200 small-domain + 200 wide [-1e9, 1e9] cases, Python exact oracle")


if __name__ == "__main__":
    main()
