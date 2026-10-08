#!/usr/bin/env python3
"""產生 gen/data（固定亂數種子，結果可重現）。用法（WSL，於 pD/）：python3 results/make_data.py > gen/data

gen 參數說明見 gen/gen.cpp 開頭註解。plant 的 want / vmask：
  want : -2 不限 | -1 無可行 m | -3 有可行 m | -7 有可行 m 且 m=1 不可行 | -8 至少 2 組 | -9 至少 2 組且 m=1 不可行 | 0 含 m
  vmask: 要讓哪些錯誤解法（變體編號）答錯。1 廢票當候選人(得分參與) 2 廢票當候選人(得分不參與)
         3 只看 1 號票數>1/k 4 區內並列取小編號 5 得分並列算當選 6 全局票數>n/k -> 全部 m 7 全局最高票 -> 全部 m
         8 只輸出最小可行 m 9 只輸出最大可行 m 10 無視不足 m 人的最後一區 11 只考慮 n 的因數 12 最後一區併入前一區 13 m 上限誤用 n 14 m 上限誤用 floor(n/2)
"""
import math
import random

R_ = random.Random(20261008)
seed = [100]
out = []


def sd():
    seed[0] += 1
    return seed[0]


def mask(vs):
    return sum(1 << v for v in vs)


def plant(n, k, m, R, p1, pv, pz, z, gap, tight, t1, want, vs):
    out.append("gen\tplant %d %d %d %d %d %d %d %d %d %d %d %d %d %d" %
               (n, k, m, min(R, k), p1, pv, pz, z, gap, tight, t1, want, mask(vs), sd()))


def rand(n, k, z):
    out.append("gen\trand %d %d %d %d" % (n, k, z, sd()))


def const(n, k, v):
    out.append("gen\tconst %d %d %d %d" % (n, k, v, sd()))


def sub(name, comment=None):
    out.append("")
    if comment:
        out.append("# " + comment)
    out.append("@subtask " + name)


def pick_m(n, nondiv=False):
    """區間長度 m*（log-uniform 於 [2, n/2]）；nondiv 時要求 n % m != 0"""
    hi = max(2, n // 2)
    for _ in range(100):
        m = int(math.exp(R_.uniform(math.log(2), math.log(hi + 1))))
        m = max(2, min(m, hi))
        if not nondiv or n % m:
            return m
    return 2


def families(ns, kf, zero, rsmall=5, cnt=None):
    """針對各類錯誤解法的種植測資。ns: 候選 n；kf(): 取 k；zero: 是否允許廢票"""
    pz = 30 if zero else 0
    z0 = 12 if zero else 0
    rs = lambda k: min(k, rsmall)

    jobs = []

    def one(name, fn, nondiv=False):
        jobs.append((fn, nondiv))

    # 有解且不是 n：1 號不是全局最高票，但某個區間長度能當選
    one("mid_void1", lambda n, k, m: plant(n, k, m, min(k, 4), 40, 0, pz, 5, 1, 100, 0, -9, [1]) if zero else
        plant(n, k, m, min(k, 4), 40, 10, 0, 0, 1, 100, 0, -9, [3]))
    one("mid_void2", lambda n, k, m: plant(n, k, m, min(k, 4), 40, 0, pz, 5, 1, 100, 0, -9, [2]) if zero else
        plant(n, k, m, min(k, 4), 40, 10, 0, 0, 1, 100, 0, -9, [4]))
    one("mid_third", lambda n, k, m: plant(n, k, m, min(k, 4), 40, 0, 0, 40 if zero else 0, 1, 100, 0, -9, [3]))
    one("mid_regtie", lambda n, k, m: plant(n, k, m, min(k, 4), 34, 33, pz // 2, z0, 1, 100, 0, -9, [4]))
    one("mid_scoretie", lambda n, k, m: plant(n, k, m, 2, 50, 0, 0, z0, 1, 100, 0, -2, [5]))
    one("mid_scoretie2", lambda n, k, m: plant(n, k, m, 3, 40, 10, 0, z0, 2, 100, 0, -2, [5]))
    one("mid_maxscore", lambda n, k, m: plant(n, k, m, min(k, 3), 60, 0, pz // 2, z0, 1, 100, 0, -9, [8, 9]))
    one("mid_maxscore2", lambda n, k, m: plant(n, k, m, min(k, 4), 40, 5, pz // 2, z0, 1, 100, 0, -9, [8, 9]))
    one("mid_droplast", lambda n, k, m: plant(n, k, m, min(k, 4), 40, 10, pz // 2, z0, 1, 100, 0, -9, [10]), True)
    one("mid_divisor", lambda n, k, m: plant(n, k, m, min(k, 4), 40, 10, pz // 2, z0, 1, 100, 0, -9, [11]), True)
    one("mid_merge", lambda n, k, m: plant(n, k, m, min(k, 4), 40, 10, pz // 2, z0, 1, 100, 0, -9, [12]), True)
    one("mid_merge2", lambda n, k, m: plant(n, k, m, min(k, 4), 35, 15, 0, z0, 1, 100, 0, -9, [10, 12]), True)
    one("mid_exact", lambda n, k, m: plant(n, k, m, min(k, 5), 40, 20, pz // 2, z0, 1, 100, 0, 0, []), True)
    # 1 號不是全局最高票卻有勝機（m = 1 不可行）：只有一組、或有多組
    one("steal_single", lambda n, k, m: plant(n, k, m, min(k, 4), 40, 10, pz // 2, z0, 1, 100, 0, -7, [10]), True)
    one("steal_multi", lambda n, k, m: plant(n, k, m, min(k, 3), 50, 0, pz // 2, z0, 1, 100, 0, -9, [4]))
    # 1 號是全局唯一最高票（m = 1 可行），且有多組可行 m
    if zero:
        one("n_total", lambda n, k, m: plant(n, k, m, k, 100, 0, 0, 55, 1, 0, -1, -8, [6]))
        one("n_void", lambda n, k, m: plant(n, k, m, rs(k), 100, 0, 0, 60, 1, 0, -1, -8, [1, 2]))
    one("n_plain", lambda n, k, m: plant(n, k, m, rs(k), 100, 0, 0, z0, 1, 0, -1, -8, [13]))
    # 答案為 -1
    one("neg_total", lambda n, k, m: plant(n, k, m, min(k, 4), 28, 0, 0, z0, 1, 60, 0, -1, [6]))
    one("neg_third", lambda n, k, m: plant(n, k, m, min(k, 3), 40, 0, 0, z0, 1, 70, 0, -1, [3]))
    one("neg_regtie", lambda n, k, m: plant(n, k, m, min(k, 3), 30, 40, 0, z0, 1, 40, 0, -1, [4]))
    one("neg_scoretie", lambda n, k, m: plant(n, k, m, 2, 50, 0, 0, z0, 1, 40, 0, -1, [5]))
    one("neg_divisor", lambda n, k, m: plant(n, k, m, min(k, 3), 30, 10, 0, z0, 1, 40, 0, -1, [11]), True)
    if cnt is not None:
        jobs[:] = R_.sample(jobs, min(cnt, len(jobs)))
    for (fn, nondiv) in jobs:
        n = R_.choice(ns)
        k = kf()
        fn(n, k, pick_m(n, nondiv))


def main():
    out.append("# 由 results/make_data.py 產生；gen 參數說明見 gen/gen.cpp 開頭註解")
    out.append("")
    out.append("@subtask samples")
    out.append("manual example-1.in")
    out.append("manual example-2.in")
    out.append("manual example-3.in")
    out.append("manual example-4.in")

    # ---------------- k2n100 ----------------
    sub("k2n100", "k = 2，n <= 100")
    const(1, 2, 1)
    const(100, 2, 1)
    const(100, 2, 0)
    rand(5, 2, 0)
    rand(33, 2, 20)
    rand(99, 2, 40)
    small = [12, 20, 30, 45, 60, 77, 90, 99, 100]
    families(small, lambda: 2, True, rsmall=2, cnt=8)
    # n 為奇數：m 的上限 ceil(n/2) 也可行（擋 floor(n/2) 與誤用 n）
    plant(99, 2, 33, 2, 100, 0, 0, 0, 1, 0, -1, -8, [13, 14])

    # ---------------- k8 ----------------
    sub("k8", "k <= 8")
    out.append("@include k2n100")
    rand(1, 5, 0)
    rand(30, 8, 30)
    rand(1000, 8, 5)
    families([200, 360, 720, 1000, 3000, 5040], lambda: R_.randint(3, 8), True, cnt=8)
    families([20000, 50000, 83160, 99991, 100000], lambda: R_.randint(3, 8), True, cnt=6)
    # 大 n：答案為 -1 或很小，窮舉所有長度也找不到（暴力 O(n^2) 必定超時）
    plant(100000, 8, 50, 8, 28, 5, 5, 5, 1, 0, -1, -1, [])
    plant(83160, 8, 1000, 3, 40, 10, 10, 5, 1, 50, 0, -1, [])
    rand(99991, 8, 20)
    plant(999, 8, 37, 8, 100, 0, 0, 5, 1, 0, -1, -8, [13, 14])
    plant(99991, 8, 1000, 8, 100, 0, 0, 5, 1, 0, -1, -8, [13, 14])
    const(100000, 8, 0)

    # ---------------- novoid ----------------
    sub("novoid", "沒有廢票（A_i != 0）")
    rand(2, 2, 0)
    rand(120, 100, 0)
    rand(840, 4, 0)
    const(100000, 100, 100)
    const(83160, 2, 1)
    nv = [60, 120, 360, 840, 2520, 5040, 20000, 50000, 83160, 99991, 100000]
    families(nv, lambda: R_.randint(2, 100), False, cnt=8)
    families(nv, lambda: R_.randint(2, 100), False, rsmall=6, cnt=8)
    families(nv, lambda: R_.randint(2, 20), False, rsmall=3, cnt=6)
    plant(100000, 100, 40, 100, 25, 0, 0, 0, 1, 0, -1, -1, [])
    plant(99991, 100, 700, 100, 20, 0, 0, 0, 1, 20, -1, -1, [])
    plant(100000, 100, 3, 3, 30, 0, 0, 0, 1, 60, 0, -1, [])
    plant(99999, 100, 1000, 100, 100, 0, 0, 0, 1, 0, -1, -8, [13, 14])
    # 全部 100 位候選人都有票、答案為 -1：每個區間長度都要完整掃過（種子固定，不影響其他測資）
    out.append("gen	rand 100000 100 0 9001")

    # ---------------- n1000 ----------------
    sub("n1000", "n <= 1000")
    out.append("@include k2n100")
    rand(1, 100, 100)
    rand(720, 100, 20)
    rand(960, 7, 10)
    const(840, 100, 0)
    const(997, 50, 7)
    nn = [101, 150, 240, 360, 500, 720, 840, 997, 1000]
    families(nn, lambda: R_.randint(2, 100), True, cnt=8)
    families(nn, lambda: R_.randint(2, 100), True, rsmall=3, cnt=8)
    families(nn, lambda: R_.randint(9, 100), True, rsmall=8, cnt=8)
    plant(999, 50, 27, 50, 100, 0, 0, 5, 1, 0, -1, -8, [13, 14])

    # ---------------- full ----------------
    sub("full", "無額外限制")
    rand(100000, 100, 5)
    rand(83160, 100, 30)
    rand(98280, 100, 90)
    ff = [5000, 20000, 50000, 83160, 98280, 99991, 100000]
    families(ff, lambda: R_.randint(30, 100), True, cnt=12)
    families(ff, lambda: R_.randint(9, 100), True, rsmall=4, cnt=12)
    families(ff, lambda: R_.randint(9, 100), True, rsmall=8, cnt=12)
    families(ff, lambda: R_.randint(2, 100), True, rsmall=3, cnt=8)
    plant(99999, 100, 3, 100, 100, 0, 10, 5, 1, 0, -1, -8, [13, 14])
    # 大 n、大 k、答案 -1：每個區間長度都要掃
    plant(100000, 100, 60, 100, 25, 10, 10, 5, 1, 0, -1, -1, [])
    plant(99991, 100, 500, 100, 20, 10, 10, 5, 1, 20, -1, -1, [])
    plant(100000, 100, 5, 100, 15, 5, 10, 5, 1, 0, 60, -1, [])
    plant(100000, 100, 2, 100, 15, 5, 10, 30, 1, 0, 60, -1, [])
    # 大 n、大 k、答案是中間值
    plant(100000, 100, 2000, 100, 40, 5, 10, 5, 1, 10, 0, -9, [])
    plant(99991, 100, 777, 100, 40, 5, 10, 5, 1, 10, 0, -9, [])
    print("\n".join(out))


main()
