"""統計測資答案：可行 m 個數 t 的分布、m=1 是否可行（1 號是否為全局唯一最高票）等。用法（WSL，於 pD/）：python3 results/answer_stats.py"""
import glob, os
from collections import Counter
rows = []
for f in sorted(glob.glob('tests/*.out')):
    nm = os.path.basename(f)[:-4]
    if nm.startswith('0-'):
        continue
    ls = open(f).read().split('\n')
    t = int(ls[0])
    ms = list(map(int, ls[1].split())) if t else []
    n = int(open('tests/%s.in' % nm).readline().split()[0])
    rows.append((nm, n, t, ms))
print("測資數(不含範例):", len(rows))
tb = Counter()
for r in rows:
    t = r[2]
    tb['t=0' if t == 0 else 't=1' if t == 1 else 't=2~3' if t <= 3 else 't=4~20' if t <= 20 else 't>20'] += 1
print("t 分桶:", dict(tb))
steal = [r for r in rows if r[2] > 0 and r[3][0] != 1]
print("1 號不是全局最高票(m=1 不可行)但有勝機:", len(steal), " 其中 t=1:", sum(1 for r in steal if r[2] == 1), " t>=2:", sum(1 for r in steal if r[2] >= 2))
print("m=1 可行(1 號為全局最高票):", sum(1 for r in rows if r[2] > 0 and r[3][0] == 1))
firsts = Counter(r[3][0] for r in rows if r[2])
print("最小可行 m 的相異值數:", len(firsts), " 最常見:", firsts.most_common(3))
lasts = Counter(r[3][-1] for r in rows if r[2])
print("最大可行 m 的相異值數:", len(lasts), " 最常見:", lasts.most_common(3))
ts = Counter(r[2] for r in rows)
print("t 的相異值數:", len(ts), " 最常見:", ts.most_common(4))
