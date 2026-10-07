#include "testlib.h"
#include <algorithm>
#include <string>
using namespace std;

typedef long long ll;

const int MAXN = 200000;
const ll MAXM = 1000000000000LL;  // 1e12
const ll MAXX = 1000000000LL;     // 1e9
const ll MAXT = 1000000000LL;     // 1e9

int main(int argc, char* argv[]) {
	registerValidation(argc, argv);

	// 子任務名稱由 command-line 傳入；未知名稱（例如 samples）視為無額外限制
	string sub = "full";
	for (int i = 1; i < argc; i++) {
		string s = argv[i];
		if (s == "n1" || s == "n2" || s == "samet" || s == "reach" || s == "n8" ||
		    s == "n2k" || s == "m1e6" || s == "full")
			sub = s;
	}

	int n = inf.readInt(1, MAXN, "n");
	inf.readSpace();
	ll m = inf.readLong(1, MAXM, "m");
	inf.readSpace();
	ll x = inf.readLong(1, MAXX, "x");
	inf.readEoln();

	// 1 <= p < m，且 p 兩兩相異；m = 1 時沒有合法的 p，readLongs 會自行失敗
	vector<ll> p = inf.readLongs(n, 1, m - 1, "p");
	inf.readEoln();

	vector<ll> t = inf.readLongs(n, 1, MAXT, "t");
	inf.readEoln();
	inf.readEof();

	vector<ll> sp = p;
	sort(sp.begin(), sp.end());
	for (int i = 1; i < n; i++)
		ensuref(sp[i - 1] != sp[i], "p must be pairwise distinct, but p = %lld appears twice", sp[i]);

	if (sub == "n1") {
		ensuref(n == 1, "subtask n1: n must be 1, but n = %d", n);
	} else if (sub == "n2") {
		ensuref(n == 2, "subtask n2: n must be 2, but n = %d", n);
	} else if (sub == "samet") {
		for (int i = 1; i < n; i++)
			ensuref(t[i] == t[0], "subtask samet: all t must be equal, but t[1] = %lld, t[%d] = %lld", t[0], i + 1, t[i]);
	} else if (sub == "reach") {
		ensuref(sp[0] <= x, "subtask reach: destination must be reachable, but min p = %lld > x = %lld", sp[0], x);
	} else if (sub == "n8") {
		ensuref(n <= 8, "subtask n8: n must be <= 8, but n = %d", n);
	} else if (sub == "n2k") {
		ensuref(n <= 2000, "subtask n2k: n must be <= 2000, but n = %d", n);
	} else if (sub == "m1e6") {
		ensuref(m <= 1000000, "subtask m1e6: m must be <= 1e6, but m = %lld", m);
	}

	return 0;
}
