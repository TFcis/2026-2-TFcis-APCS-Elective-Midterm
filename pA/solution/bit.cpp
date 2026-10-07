// 每個階梯位置維護一棵 BIT（下標為速度），轉移時對 BIT 做區間查詢
// 複雜度 O(n*s*log s)，常數小
#include <bits/stdc++.h>
using namespace std;

const int MOD = 998244353;

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int n, s, a, b;
	cin >> n >> s >> a >> b;
	int W = s + 1;
	vector<int> T((size_t)(n + 1) * W, 0);
	auto upd = [&](int pos, int k, int v) {
		int *t = &T[(size_t)pos * W];
		for (; k <= s; k += k & -k) {
			t[k] += v;
			if (t[k] >= MOD) t[k] -= MOD;
		}
	};
	auto qry = [&](int pos, int k) {
		const int *t = &T[(size_t)pos * W];
		int r = 0;
		for (; k > 0; k -= k & -k) {
			r += t[k];
			if (r >= MOD) r -= MOD;
		}
		return r;
	};
	for (int i = 1; i <= n; i++) {
		for (int j = 1; j <= s && j <= i; j++) {
			long long v = 0;
			if (i == j) {
				if (j <= a) v = 1;
			} else {
				int lo = max(1, j - a), hi = min(s, j + b);
				if (lo <= hi) v = (qry(i - j, hi) - qry(i - j, lo - 1) + MOD) % MOD;
			}
			if (v) upd(i, j, (int)v);
		}
	}
	cout << qry(n, min(s, b)) << "\n";
	return 0;
}
