// 每個階梯位置維護一棵遞迴式線段樹（區間和），轉移時做區間查詢
// 複雜度 O(n*s*log s)，常數比 BIT 大
#include <bits/stdc++.h>
using namespace std;

const int MOD = 998244353;
int s;
int W;
vector<int> T;

void upd(int *t, int id, int l, int r, int p, int v) {
	if (l == r) {
		t[id] = (t[id] + v) % MOD;
		return;
	}
	int m = (l + r) / 2;
	if (p <= m) upd(t, id * 2, l, m, p, v);
	else upd(t, id * 2 + 1, m + 1, r, p, v);
	t[id] = (t[id * 2] + t[id * 2 + 1]) % MOD;
}

int qry(const int *t, int id, int l, int r, int ql, int qr) {
	if (ql <= l && r <= qr) return t[id];
	int m = (l + r) / 2;
	long long res = 0;
	if (ql <= m) res += qry(t, id * 2, l, m, ql, qr);
	if (qr > m) res += qry(t, id * 2 + 1, m + 1, r, ql, qr);
	return res % MOD;
}

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int n, a, b;
	cin >> n >> s >> a >> b;
	W = 4 * s + 4;
	T.assign((size_t)(n + 1) * W, 0);
	for (int i = 1; i <= n; i++) {
		int *cur = &T[(size_t)i * W];
		for (int j = 1; j <= s && j <= i; j++) {
			long long v = 0;
			if (i == j) {
				if (j <= a) v = 1;
			} else {
				int lo = max(1, j - a), hi = min(s, j + b);
				if (lo <= hi) v = qry(&T[(size_t)(i - j) * W], 1, 1, s, lo, hi);
			}
			if (v) upd(cur, 1, 1, s, j, (int)v);
		}
	}
	cout << qry(&T[(size_t)n * W], 1, 1, s, 1, min(s, b)) << "\n";
	return 0;
}
