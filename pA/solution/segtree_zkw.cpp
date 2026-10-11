// 每個階梯位置維護一棵 zkw 線段樹（非遞迴、bottom-up，葉節點下標為速度），
// 轉移時對上一個位置的樹做區間查詢，其餘與標準解的 dp 相同
// 複雜度 O(n*s*log s)，常數比遞迴式線段樹小
// 記憶體：每個位置 2*sz 個 int，s = 500 時 sz = 512，約 410MB
#include <bits/stdc++.h>
using namespace std;

const int MOD = 998244353;

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int n, s, a, b;
	cin >> n >> s >> a >> b;
	int sz = 1;
	while (sz < s + 1) sz <<= 1; // 葉節點下標 0..sz-1，速度 j 放在 sz + j
	int W = 2 * sz;
	vector<int> T((size_t)(n + 1) * W, 0);
	auto upd = [&](int pos, int j, int v) {
		int *t = &T[(size_t)pos * W];
		for (int p = j + sz; p >= 1; p >>= 1) {
			t[p] += v;
			if (t[p] >= MOD) t[p] -= MOD;
		}
	};
	// 查詢速度在 [l, r] 的總和
	auto qry = [&](int pos, int l, int r) {
		const int *t = &T[(size_t)pos * W];
		long long res = 0;
		for (l += sz, r += sz + 1; l < r; l >>= 1, r >>= 1) {
			if (l & 1) res += t[l++];
			if (r & 1) res += t[--r];
		}
		return (int)(res % MOD);
	};
	for (int i = 1; i <= n; i++) {
		for (int j = 1; j <= s && j <= i; j++) {
			long long v = 0;
			if (i == j) {
				if (j <= a) v = 1;
			} else {
				int lo = max(1, j - a), hi = min(s, j + b);
				if (lo <= hi) v = qry(i - j, lo, hi);
			}
			if (v) upd(i, j, (int)v);
		}
	}
	cout << qry(n, 1, min(s, b)) << "\n";
	return 0;
}
