#include "testlib.h"
#include <string>
#include <vector>
using namespace std;

const int MAXN = 500000;
const int MAXM = 5000;
const int MAXA = 1000000000;

// 子任務 n2k 的 n 上限、m20 的 m 上限
const int N2K_N = 2000;
const int M20_M = 20;

int main(int argc, char* argv[]) {
	registerValidation(argc, argv);

	// testlib 已吃掉自己的參數，剩下 argv[1] 為子任務名稱（沒有則視為 full）
	string sub = argc >= 2 ? argv[1] : "full";

	int n = inf.readInt(1, MAXN, "n");
	inf.readSpace();
	int m = inf.readInt(1, MAXM, "m");
	inf.readEoln();

	vector<int> a = inf.readInts(n, 1, MAXA, "A");
	inf.readEoln();

	string b = inf.readToken("[01]+", "B");
	ensuref((int)b.size() == m, "|B| must equal m, got |B|=%d m=%d", (int)b.size(), m);
	inf.readEoln();
	inf.readEof();

	if (sub == "m1") {
		ensuref(m == 1, "m1: m must be 1, got %d", m);
	} else if (sub == "n1") {
		ensuref(n == 1, "n1: n must be 1, got %d", n);
	} else if (sub == "ale") {
		for (int i = 0; i < n; i++)
			ensuref(a[i] <= m, "ale: A_%d=%d must be <= m=%d", i + 1, a[i], m);
	} else if (sub == "n2k") {
		ensuref(n <= N2K_N, "n2k: n<=%d required, got %d", N2K_N, n);
	} else if (sub == "m20") {
		ensuref(m <= M20_M, "m20: m<=%d required, got %d", M20_M, m);
	}
	// samples / full: 無額外限制

	return 0;
}
