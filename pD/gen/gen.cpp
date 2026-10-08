#include <bits/stdc++.h>
#include "testlib.h"
using namespace std;

typedef vector<int> vi;

/*
 * 測資產生器。輸出格式：第一行 "n k"，第二行 n 個 A_i。
 *
 *   gen rand n k z seed
 *       每票獨立：以 z% 機率為廢票 0，否則 1..k 均勻隨機
 *   gen const n k v seed
 *       全部 A_i = v
 *   gen plant n k m R p1 pv pz z gap tight t1 want vmask seed
 *       「種植」一個區間長度為 m 的方案（最後一區可能不足 m 人），每區依預定類型填入票：
 *         R     : 有人得票的候選人為 1..R（2 <= R <= k）
 *         p1    : 約 p1% 的區由 1 號單獨最高；其餘區由 2..R 隨機一人單獨最高
 *         pv    : 約 pv% 的區改成「並列最高」（該區作廢）
 *         pz    : 約 pz% 的區是「重度廢票區」（廢票佔 60%~100%，可能比任何候選人票都多、或整區都是廢票）
 *         z     : 其餘區每票為廢票的機率（%）
 *         gap   : 單獨最高與次高的目標差距（>= 1；區太小或奇偶不合時自動放大）
 *         tight : 0~100，0 表示各候選人票數盡量接近（近乎平手的大區），100 表示最高者遠遠領先
 *         t1    : 同 tight，但只用於「1 號單獨最高」的區；-1 表示與 tight 相同
 *       並用內建評估器重複抽樣（上限視 n*k 縮減），直到滿足（T = 所有可行 m 的集合，m=1 可行等價於 1 號是全局唯一最高票）：
 *         want  : -2 不限；-1 T 為空；-3 T 非空；-7 T 非空且 m=1 不可行（1 號不是最高票卻有勝機）；
 *                 -8 |T| >= 2；-9 |T| >= 2 且 m=1 不可行；0 T 包含 m；>0 T 包含 want
 *         vmask : 要「讓這些錯誤解法(變體)答錯」的 bitmask（變體編號見 evalv）；0 不限
 *       若抽樣上限內達不到，輸出最後一次抽樣（之後以實際執行結果檢查）。
 */

// ======================= 評估器 =======================
struct Ev {
	int n, k;
	vi a;
	vi pre;  // pre[i*(k+1)+c] = a[0..i) 中 c 的個數
	void build() {
		pre.assign((size_t)(n + 1) * (k + 1), 0);
		for (int i = 0; i < n; i++) {
			memcpy(&pre[(size_t)(i + 1) * (k + 1)], &pre[(size_t)i * (k + 1)], sizeof(int) * (k + 1));
			pre[(size_t)(i + 1) * (k + 1) + a[i]]++;
		}
	}
	int cnt(int l, int r, int c) const {
		return pre[(size_t)r * (k + 1) + c] - pre[(size_t)l * (k + 1) + c];
	}
};

// 區間 [l,r) 的民意：>0 為候選人；0 無人；-1 為「廢票(0)當成候選人且唯一最高」(僅 zeroMode=1)
int regionWinner(const Ev& e, int l, int r, int zeroMode, int tieMode) {
	int best = -1, bc = -1;
	bool tie = false;
	for (int c = zeroMode ? 0 : 1; c <= e.k; c++) {
		int x = e.cnt(l, r, c);
		if (x > best) best = x, bc = c, tie = false;
		else if (x == best) tie = true;
	}
	if (best == 0 && !zeroMode) return 0;
	if (tie && tieMode == 0) return 0;
	if (bc == 0) return -1;
	return bc;
}

struct Mode {
	int zm = 0;           // 1: 廢票當成候選人
	int tm = 0;           // 1: 區內並列取最小編號
	int em = 0;           // 1: 得分並列也算當選
	bool incl0 = false;   // 廢票得分也當對手
	bool scoreZero = false;
	bool third = false;   // 只看 1 號票數是否超過 1/k
	bool dropLast = false;
	bool mergeLast = false;
};

// 區間長度 m 是否讓 1 號當選
bool scan(const Ev& e, int m, const Mode& md) {
	vi sc(e.k + 1, 0);
	int nreg = 0, wins = 0;
	for (int l = 0; l < e.n; l += m) {
		int r = min(e.n, l + m);
		if (md.dropLast && r - l < m) break;
		if (md.mergeLast && e.n - r < m) r = e.n;
		nreg++;
		if (md.third) {
			if ((long long)e.cnt(l, r, 1) * e.k > r - l) wins++;
		} else {
			int w = regionWinner(e, l, r, md.zm, md.tm);
			if (w > 0) sc[w]++;
			else if (w == -1 && md.scoreZero) sc[0]++;
		}
		if (r == e.n) break;
	}
	if (md.third) return (long long)wins * e.k > nreg;
	for (int c = md.incl0 ? 0 : 2; c <= e.k; c++) {
		if (c == 1) continue;
		if (md.em == 0 ? sc[1] <= sc[c] : sc[1] < sc[c]) return false;
	}
	return true;
}

/*
 * 變體編號（回傳該變體會輸出的 m 集合）：
 *  0 正確解               1 廢票當候選人(得分也參與比較)   2 廢票當候選人(得分不參與)
 *  3 只看1號票數>1/k      4 區內並列取最小編號             5 得分並列也算當選
 *  6 全局票數>n/k -> 全部 m，否則空   7 全局最高票 -> 全部 m，否則空
 *  8 只輸出最小的可行 m   9 只輸出最大的可行 m              10 無視不足 m 人的最後一區
 * 11 只考慮 n 的因數     12 不足 m 人的最後一區併入前一區   13 m 上限誤用 n   14 m 上限誤用 floor(n/2)
 * 15 僅輸出 m 的順序錯（集合相同，不在此評估）
 */
vi evalv(const Ev& e, int v, const vi& correct) {
	int n = e.n, k = e.k, cap = max(1, (n + 1) / 2);
	Mode md;
	vi res;
	switch (v) {
	case 0: break;
	case 1: md.zm = 1, md.incl0 = true, md.scoreZero = true; break;
	case 2: md.zm = 1; break;
	case 3: md.third = true; break;
	case 4: md.tm = 1; break;
	case 5: md.em = 1; break;
	case 6:
		if ((long long)e.cnt(0, n, 1) * k > n)
			for (int m = 1; m <= cap; m++) res.push_back(m);
		return res;
	case 7: {
		int c1 = e.cnt(0, n, 1);
		bool ok = c1 > 0;
		for (int c = 2; c <= k; c++)
			if (e.cnt(0, n, c) >= c1) ok = false;
		if (ok)
			for (int m = 1; m <= cap; m++) res.push_back(m);
		return res;
	}
	case 8:
		if (!correct.empty()) res.push_back(correct.front());
		return res;
	case 9:
		if (!correct.empty()) res.push_back(correct.back());
		return res;
	case 10: md.dropLast = true; break;
	case 11:
		for (int m = 1; m <= cap; m++)
			if (n % m == 0 && scan(e, m, md)) res.push_back(m);
		return res;
	case 12: md.mergeLast = true; break;
	case 13: cap = n; break;
	case 14: cap = max(1, n / 2); break;
	default: return correct;
	}
	for (int m = 1; m <= cap; m++)
		if (scan(e, m, md)) res.push_back(m);
	return res;
}

// ======================= 產生器 =======================
vi genRand(int n, int k, int z) {
	vi a(n);
	for (int i = 0; i < n; i++) a[i] = (rnd.next(100) < z) ? 0 : rnd.next(1, k);
	return a;
}

// 在 V 張有效票、C 位候選人中決定各自票數。tie=true 時要做出「最高並列」。
// cntOut[0] 為主角 w，cntOut[1] 為次高 r。回傳是否成功做到「單獨最高/並列」。
bool planCounts(int V, int C, bool tie, int gap, int tight, vi& cntOut) {
	for (int g = gap;; g++) {
		int gg = tie ? 0 : g;
		int lo = -1, hi = -1;
		for (int a = 1; a <= V; a++) {
			int b = tie ? a : max(a - gg, 0);
			if (a + b > V) break;
			long long rest = V - a - b;
			long long capr = (long long)(C - 2) * (tie ? a : a - 1);
			if (rest <= capr) {
				if (lo < 0) lo = a;
				hi = a;
			}
		}
		if (lo >= 0) {
			int a = lo + (int)((long long)(hi - lo) * rnd.next(0, tight) / 100);
			int b = tie ? a : max(a - gg, 0);
			cntOut.assign(C, 0);
			cntOut[0] = a;
			cntOut[1] = b;
			int rest = V - a - b;
			int capO = tie ? a : a - 1;
			vi open;
			for (int i = 2; i < C; i++) open.push_back(i);
			while (rest > 0 && !open.empty()) {
				int j = rnd.next((int)open.size());
				int c = open[j];
				cntOut[c]++;
				rest--;
				if (cntOut[c] >= capO) {
					open[j] = open.back();
					open.pop_back();
				}
			}
			return true;
		}
		if (tie || g > V) return false;
	}
}

vi genPlant(int n, int k, int m, int R, int p1, int pv, int pz, int z, int gap, int tight, int t1) {
	(void)k;
	int nreg = (n + m - 1) / m;
	int n1 = p1 > 0 ? max(1, (int)((long long)nreg * p1 / 100)) : 0;
	int nv = pv > 0 ? max(1, (int)((long long)nreg * pv / 100)) : 0;
	int nz = pz > 0 ? max(1, (int)((long long)nreg * pz / 100)) : 0;
	n1 = min(n1, nreg);
	nv = min(nv, nreg - n1);
	// type: 0 = rival wins, 1 = candidate 1 wins, 2 = tie
	vi type(nreg, 0);
	for (int i = 0; i < n1; i++) type[i] = 1;
	for (int i = n1; i < n1 + nv; i++) type[i] = 2;
	shuffle(type.begin(), type.end());
	vi heavy(nreg, 0);
	for (int i = 0; i < min(nz, nreg); i++) heavy[i] = 1;
	shuffle(heavy.begin(), heavy.end());

	vi a;
	a.reserve(n);
	for (int i = 0; i < nreg; i++) {
		int L = min(m, n - i * m);
		int tg = (type[i] == 1 && t1 >= 0) ? t1 : tight;
		int zc = 0;
		if (heavy[i]) zc = (int)((long long)L * rnd.next(60, 100) / 100);
		else if (z > 0)
			for (int j = 0; j < L; j++) zc += rnd.next(100) < z;
		int V = L - zc;
		vi region;
		if (V > 0) {
			vi ids;
			for (int c = 1; c <= R; c++) ids.push_back(c);
			shuffle(ids.begin(), ids.end());
			int w = (type[i] == 1) ? 1 : (type[i] == 0 ? rnd.next(2, R) : ids[0]);
			ids.erase(find(ids.begin(), ids.end(), w));
			ids.insert(ids.begin(), w);
			vi cnts;
			bool tie = (type[i] == 2);
			if (!planCounts(V, R, tie, gap, tg, cnts)) {
				tie = false;
				planCounts(V, R, false, gap, tg, cnts);
			}
			for (int j = 0; j < R; j++)
				for (int t = 0; t < cnts[j]; t++) region.push_back(ids[j]);
		}
		while ((int)region.size() < L) region.push_back(0);
		shuffle(region.begin(), region.end());
		for (int x : region) a.push_back(x);
	}
	return a;
}

void output(const vi& a, int k) {
	printf("%d %d\n", (int)a.size(), k);
	for (int i = 0; i < (int)a.size(); i++) printf("%d%c", a[i], i + 1 == (int)a.size() ? '\n' : ' ');
}

int main(int argc, char* argv[]) {
	registerGen(argc, argv, 1);
	string mode = argv[1];
	if (mode == "rand") {
		int n = atoi(argv[2]), k = atoi(argv[3]), z = atoi(argv[4]);
		output(genRand(n, k, z), k);
	} else if (mode == "const") {
		int n = atoi(argv[2]), k = atoi(argv[3]), v = atoi(argv[4]);
		output(vi(n, v), k);
	} else if (mode == "plant") {
		int n = atoi(argv[2]), k = atoi(argv[3]), m = atoi(argv[4]), R = atoi(argv[5]);
		int p1 = atoi(argv[6]), pv = atoi(argv[7]), pz = atoi(argv[8]), z = atoi(argv[9]);
		int gap = atoi(argv[10]), tight = atoi(argv[11]), t1 = atoi(argv[12]), want = atoi(argv[13]);
		long long vmask = atoll(argv[14]);
		R = min(R, k);
		int pc = 1 + __builtin_popcountll(vmask);
		double units = (double)n * (log((double)n) + 1.0) * (k + 1) * (1.0 + pc);
		int tries = (int)max(1.0, min(3000.0, 2e9 / units));
		vi best;
		bool found = false;
		int usedTries = 0, lastT = -2;
		for (int t = 0; t < tries; t++) {
			usedTries = t + 1;
			vi a = genPlant(n, k, m, R, p1, pv, pz, z, gap, tight, t1);
			best = a;
			if (want == -2 && vmask == 0) {
				found = true;
				break;
			}
			Ev e;
			e.n = n, e.k = k, e.a = a;
			e.build();
			vi T = evalv(e, 0, vi());
			lastT = (int)T.size();
			bool has1 = !T.empty() && T.front() == 1;
			bool ok = true;
			if (want == -1 && !T.empty()) ok = false;
			if (want == -3 && T.empty()) ok = false;
			if (want == -7 && (T.empty() || has1)) ok = false;
			if (want == -8 && T.size() < 2) ok = false;
			if (want == -9 && (T.size() < 2 || has1)) ok = false;
			if (want == 0 && !binary_search(T.begin(), T.end(), m)) ok = false;
			if (want > 0 && !binary_search(T.begin(), T.end(), want)) ok = false;
			for (int v = 1; ok && v < 15; v++) {
				if (!(vmask >> v & 1)) continue;
				if (evalv(e, v, T) == T) ok = false;
			}
			if (ok) {
				found = true;
				break;
			}
		}
		fprintf(stderr, "[plant] %s tries=%d |T|=%d\n", found ? "OK" : "NOTFOUND", usedTries, lastT);
		// 環境變數 HUNT_LOG 指向檔案時，另外記錄每個 plant 測資的篩選結果（供人工檢查，不影響輸出）
		if (const char* hl = getenv("HUNT_LOG")) {
			if (FILE* f = fopen(hl, "a")) {
				fprintf(f, "%s tries=%d |T|=%d |", found ? "OK      " : "NOTFOUND", usedTries, lastT);
				for (int i = 1; i < argc; i++) fprintf(f, " %s", argv[i]);
				fprintf(f, "\n");
				fclose(f);
			}
		}
		output(best, k);
	}
	return 0;
}
