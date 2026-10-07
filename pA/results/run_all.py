#!/usr/bin/env python3
"""跑所有解法 vs 所有測資（透過 tps invoke），結果存 results/cache.json 與 results/report.txt。
快取鍵 = md5(解法原始碼 + 測資 .in)，只有解法或測資變動的組合才會重跑。
用法（在 WSL 內、pA 目錄下）：python3 results/run_all.py [解法檔名...]
"""
import hashlib, json, os, re, subprocess, sys

BASE = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
os.chdir(BASE)
CACHE = "results/cache.json"
LINE = re.compile(r"^(\d+-\d+)\s+sol\[(\w+)\]\s+([\d.]+)\s+check\[(\w+)\]\s+\S+\s+\[([^\]]+)\]")
SHORT = {"Correct": "AC", "Wrong Answer": "WA", "Time Limit Exceeded": "TLE", "Runtime Error": "RE"}


def md5(*paths):
    h = hashlib.md5()
    for p in paths:
        with open(p, "rb") as f:
            h.update(f.read())
    return h.hexdigest()


def parse_into(entry, out, keys):
    for ln in out.splitlines():
        m = LINE.match(ln)
        if m and m.group(1) in keys:
            t, _, tm, _, verdict = m.groups()
            entry[t] = {"key": keys[t], "verdict": SHORT.get(verdict, verdict), "time": float(tm)}


def main():
    sols = json.load(open("solutions.json"))
    names = [a for a in sys.argv[1:] if a != "--reparse"] or list(sols)
    cache = json.load(open(CACHE)) if os.path.exists(CACHE) else {}
    mapping = {}
    for ln in open("tests/mapping"):
        st, t = ln.split()
        mapping.setdefault(st, []).append(t)
    tests = sorted({t for v in mapping.values() for t in v})

    if "--reparse" in sys.argv:  # 由既有 log 重建快取
        sys.argv.remove("--reparse")
        names = sys.argv[1:] or list(sols)
        for name in names:
            src = "solution/" + name
            keys = {t: md5(src, "tests/%s.in" % t) for t in tests}
            entry = cache[name] = {}
            parse_into(entry, open("results/%s.log" % name).read(), keys)
        json.dump(cache, open(CACHE, "w"), indent=1)
        names = []

    for name in names:
        src = "solution/" + name
        entry = cache.setdefault(name, {})
        stale = []
        for t in tests:
            key = md5(src, "tests/%s.in" % t)
            if entry.get(t, {}).get("key") != key:
                stale.append((t, key))
        if not stale:
            print(name, "cached")
            continue
        pat = ",".join(t for t, _ in stale)
        print(name, "running", len(stale), "tests", flush=True)
        out = subprocess.run(["tps", "invoke", src, "-r", "-t", pat],
                             stdout=subprocess.PIPE, stderr=subprocess.STDOUT,
                             universal_newlines=True).stdout
        with open("results/%s.log" % name, "a") as lf:
            lf.write(out + "\n")
        keys = dict(stale)
        parse_into(entry, out, keys)
        json.dump(cache, open(CACHE, "w"), indent=1)

    # 報告
    order = sorted(mapping, key=lambda k: min(int(t.split("-")[0]) for t in mapping[k]) if k != "samples" else -1)
    order = ["samples", "s1", "s2", "s5", "nobrake", "n8", "s10", "mid", "full"]
    rows = ["| solution | " + " | ".join(order) + " |", "|" + "---|" * (len(order) + 1)]
    mism = []
    for name in sols:
        e = cache.get(name, {})
        cells = []
        for st in order:
            vs = [e.get(t, {}).get("verdict", "?") for t in mapping[st]]
            tms = [e.get(t, {}).get("time") or 0 for t in mapping[st]]
            ok = all(v == "AC" for v in vs)
            bad = sorted({v for v in vs if v != "AC"})
            cell = ("AC" if ok else "/".join(bad)) + " (%.2fs)" % max(tms)
            exp = sols[name].get("except", {}).get(st, sols[name]["verdict"])
            expect_ac = exp in ("correct", "model_solution")
            if expect_ac != ok:
                cell += " !!"
                mism.append((name, st, exp, "/".join(bad) or "AC"))
            cells.append(cell)
        rows.append("| %s | %s |" % (name, " | ".join(cells)))
    with open("results/report.txt", "w") as f:
        f.write("# pA 解法 × 子任務 結果\n\n（括號為該子任務最大執行時間；`!!` 表示與 solutions.json 預期不符）\n\n")
        f.write("\n".join(rows) + "\n\n## 與預期不符\n")
        for m in mism:
            f.write("- %s @ %s：預期 %s，實際 %s\n" % m)
    print("\n".join(rows))
    print("mismatch:", len(mism))


main()
