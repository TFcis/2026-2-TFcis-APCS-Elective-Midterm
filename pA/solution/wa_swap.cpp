// 把加速上限 a 與減速上限 b 的角色弄反（轉移與起步都用反的，結尾條件用對的 b）
// a == b 時結果相同（s2/s5 會對）
#include <bits/stdc++.h>
using namespace std;

const int MOD = 998244353;

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int n, s, a, b;
	cin >> n >> s >> a >> b;
	int e = min(s, b);
	swap(a, b);
	int W = s + 1;
	vector<int> P((size_t)(n + 1) * W, 0);
	for (int i = 1; i <= n; i++) {
		int *cur = &P[(size_t)i * W];
		for (int j = 1; j <= s; j++) {
			long long v = 0;
			if (j <= i) {
				if (i == j && j <= a) v += 1;
				if (i - j >= 1) {
					const int *pre = &P[(size_t)(i - j) * W];
					int lo = max(1, j - a), hi = min(s, j + b);
					if (lo <= hi) v += pre[hi] - pre[lo - 1] + MOD;
				}
			}
			cur[j] = (cur[j - 1] + v) % MOD;
		}
	}
	cout << P[(size_t)n * W + e] << "\n";
	return 0;
}
