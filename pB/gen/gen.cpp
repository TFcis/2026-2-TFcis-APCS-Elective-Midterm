#include <bits/stdc++.h>
#include "testlib.h"
using namespace std;

// 用法（最後多餘的參數僅用於改變亂數種子）：
//   plant n m amax d q p k0 flip t
//       A 的餘數（mod m）只取 d 種（d 會被截到可用種數與 n 以內，每種至少出現一次，順序隨機）
//       B 以週期 q（q | m）的樣式 pat 重複而成；pat 先以 p/1000 機率隨機填 1，
//       再把所有 A 餘數平移 k0 後對應的位置強制設為 1（保證 k0 可行）
//       k0 = -1 表示在 [0, m) 隨機；flip = 1 時把某個必要位置改回 0（多半變成無解或答案改變）
//   rnd n m amax p t
//       A 在 [1, amax] 均勻隨機，B 每格以 p/1000 機率為 1（無任何保證）
//   trap n m amax t
//       專門對付「依序檢查 k、遇到失敗就跳出」的暴力：m 須為偶數。
//       B 前半為 1、後半為 0；A 前 n-1 個同餘數 r1，最後一個餘數為 r1+m/2，答案必為 -1，
//       但幾乎每個 k 都會跑完 n-1 個元素才失敗（A 不洗牌）
//   trapfront n m amax t   同 trap 但把特殊元素放第一個（暴力很快就跳出，當對照）
//   same n m v t           A 全部等於 v，B 隨機；p 固定 500
//   raw n m <A_1> ... <A_n> <B>  直接輸出（給手動小測資）
typedef long long ll;

int N, M;
ll AMAX;

// 餘數 r 在 [1, amax] 中的最小值；不存在回傳 -1
static ll minVal(int r) {
	ll v = (r == 0 ? M : r);
	return v <= AMAX ? v : -1;
}

// 在 [1, amax] 中隨機挑一個餘數為 r 的值（呼叫前需保證存在）
static int pickVal(int r) {
	ll lo = minVal(r);
	ll cnt = (AMAX - lo) / M + 1;
	return (int)(lo + (ll)rnd.next(0, (int)min<ll>(cnt - 1, INT_MAX)) * M);
}

static void printTest(const vector<int>& a, const string& b) {
	printf("%d %d\n", (int)a.size(), (int)b.size());
	for (size_t i = 0; i < a.size(); i++) printf(i ? " %d" : "%d", a[i]);
	printf("\n%s\n", b.c_str());
}

int main(int argc, char* argv[]) {
	registerGen(argc, argv, 1);

	string mode = argv[1];
	if (mode == "raw") {
		int n = atoi(argv[2]);
		vector<int> a;
		for (int i = 0; i < n; i++) a.push_back(atoi(argv[4 + i]));
		printTest(a, argv[4 + n]);
	} else if (mode == "plant") {
		N = atoi(argv[2]); M = atoi(argv[3]); AMAX = atoll(argv[4]);
		int d = atoi(argv[5]), q = atoi(argv[6]), p = atoi(argv[7]);
		int k0 = atoi(argv[8]), flip = atoi(argv[9]);
		if (k0 < 0) k0 = rnd.next(0, M - 1);
		vector<int> cand;
		for (int r = 0; r < M; r++) if (minVal(r) != -1) cand.push_back(r);
		shuffle(cand.begin(), cand.end());
		d = min(d, min((int)cand.size(), N));
		vector<int> R(cand.begin(), cand.begin() + d);
		vector<int> a;
		for (int i = 0; i < N; i++) a.push_back(pickVal(i < d ? R[i] : R[rnd.next(0, d - 1)]));
		shuffle(a.begin(), a.end());
		vector<int> pat(q);
		for (int i = 0; i < q; i++) pat[i] = rnd.next(0, 999) < p;
		for (int r : R) pat[(r + k0) % q] = 1;
		if (flip) pat[(R[rnd.next(0, d - 1)] + k0) % q] = 0;
		string b(M, '0');
		for (int i = 0; i < M; i++) b[i] = '0' + pat[i % q];
		printTest(a, b);
	} else if (mode == "rnd") {
		N = atoi(argv[2]); M = atoi(argv[3]); AMAX = atoll(argv[4]);
		int p = atoi(argv[5]);
		vector<int> a;
		for (int i = 0; i < N; i++) a.push_back(rnd.next(1, (int)AMAX));
		string b(M, '0');
		for (int i = 0; i < M; i++) b[i] = '0' + (rnd.next(0, 999) < p);
		printTest(a, b);
	} else if (mode == "trap" || mode == "trapfront") {
		N = atoi(argv[2]); M = atoi(argv[3]); AMAX = atoll(argv[4]);
		int r1 = rnd.next(0, M - 1);
		while (minVal(r1) == -1 || minVal((r1 + M / 2) % M) == -1) r1 = rnd.next(0, M - 1);
		int r2 = (r1 + M / 2) % M;
		vector<int> a;
		for (int i = 0; i < N - 1; i++) a.push_back(pickVal(r1));
		if (mode == "trap") a.push_back(pickVal(r2));
		else a.insert(a.begin(), pickVal(r2));
		string b(M, '0');
		for (int i = 0; i < M / 2; i++) b[i] = '1';
		printTest(a, b);
	} else if (mode == "same") {
		N = atoi(argv[2]); M = atoi(argv[3]);
		int v = atoi(argv[4]);
		vector<int> a(N, v);
		string b(M, '0');
		for (int i = 0; i < M; i++) b[i] = '0' + rnd.next(0, 1);
		printTest(a, b);
	} else {
		fprintf(stderr, "unknown mode %s\n", mode.c_str());
		return 1;
	}
	return 0;
}
