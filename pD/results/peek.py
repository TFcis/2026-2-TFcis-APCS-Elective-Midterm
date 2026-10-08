"""查看某筆測資在區間長度 m 下各區間的民意與得分。用法：python3 results/peek.py <測資名> <m>"""
import sys
from collections import Counter
nm, m = sys.argv[1], int(sys.argv[2])
f = open('tests/%s.in' % nm).read().split()
n, k = int(f[0]), int(f[1])
a = list(map(int, f[2:]))
print('n', n, 'k', k, 'global', Counter(a).most_common(6))
sc = Counter()
for l in range(0, n, m):
    c = Counter(x for x in a[l:l + m] if x)
    top = c.most_common(3)
    w = top[0][0] if top and (len(top) == 1 or top[0][1] > top[1][1]) else None
    print(' region', l, min(n, l + m), 'top', top, '->', w)
    if w: sc[w] += 1
print('scores', sc)
