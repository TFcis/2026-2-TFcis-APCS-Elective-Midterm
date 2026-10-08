"""統計每筆測資的答案對應的區間數 q = ceil(n/答案)。用法（WSL，於 pD/）：python3 results/analyze.py [q|neg]  列出該 q 的測資指令"""
import sys
idx = {'samples': 0, 'k2n100': 1, 'k8': 2, 'novoid': 3, 'n1000': 4, 'full': 5}
tests = {}   # 子任務 -> [(測資名, 指令)]
own = {}
cur = None
for ln in open('gen/data', encoding='utf-8'):
    ln = ln.rstrip('\n')
    if not ln.strip() or ln.startswith('#'):
        continue
    if ln.startswith('@subtask'):
        cur = ln.split()[1]; tests[cur] = []; own[cur] = 0; continue
    if ln.startswith('@include'):
        for nm in ln.split()[1:]:
            tests[cur] += tests[nm]
        continue
    own[cur] += 1
    tests[cur].append(('%d-%02d' % (idx[cur], own[cur]), ln.strip()))
seen = set()
hist = {}
want = sys.argv[1] if len(sys.argv) > 1 else None
for s, l in tests.items():
    for nm, c in l:
        if nm in seen:
            continue
        seen.add(nm)
        n = int(open('tests/%s.in' % nm).readline().split()[0])
        a = int(open('tests/%s.out' % nm).read())
        q = 'neg' if a == -1 else (n + a - 1) // a
        hist[q] = hist.get(q, 0) + 1
        if want is not None and str(q) == want:
            print(nm, n, a, c)
if want is None:
    print(sorted(hist.items(), key=lambda x: -x[1]))
