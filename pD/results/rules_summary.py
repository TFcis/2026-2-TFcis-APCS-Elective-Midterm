"""彙整 results/rules_dist.log：各種多解挑選規則下，答案的分布集中程度。用法（WSL，於 pD/）：python3 results/rules_summary.py"""
from collections import Counter

names = ["R0 最大m(現行)", "R1 得分最大", "R2 分差最大", "R3 分差/區間數最大", "R4 最小m"]
rows = []
for ln in open('results/rules_dist.log'):
    p = ln.split()
    t = p[0]
    n = int(open('tests/%s.in' % t).readline().split()[0])
    rows.append((t, n, list(map(int, p[1:6])), int(p[6])))
rows = [r for r in rows if not r[0].startswith('0-')]
print("測資數(不含範例):", len(rows))
print("可行 m 個數 = 0:", sum(1 for r in rows if r[3] == 0), " =1:", sum(1 for r in rows if r[3] == 1),
      " >=2:", sum(1 for r in rows if r[3] >= 2))
multi = [r for r in rows if r[3] >= 2]


def qof(n, a):
    return 'neg' if a == -1 else (n + a - 1) // a


for i, nm in enumerate(names):
    vals = [r[2][i] for r in rows]
    qs = Counter(qof(r[1], r[2][i]) for r in rows)
    top = Counter(vals).most_common(1)[0]
    # 區間數 q 的分桶
    b = Counter()
    for q, c in qs.items():
        if q == 'neg':
            b['-1'] += c
        elif q <= 3:
            b['q<=3'] += c
        elif q <= 10:
            b['q4~10'] += c
        else:
            b['q>10'] += c
    diff = sum(1 for r in multi if r[2][i] != r[2][0])
    print("%-18s 相異答案數=%3d  最常見答案=%s(%d筆)  分桶=%s  多解題中與現行不同=%d/%d" %
          (nm, len(set(vals)), top[0], top[1], dict(b), diff, len(multi)))
print("可行 m 個數分布:", sorted(Counter(min(r[3], 10) for r in rows).items()), "(10 表示 >=10)")
