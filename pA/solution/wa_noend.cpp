// 忘記「抵達 n 時必須煞得住」：答案直接加總 f[n][*]
// s <= b 時結論相同，所以在 s1/s2/s5/nobrake 會對，其餘會錯
#include <bits/stdc++.h>
using namespace std;

const int MOD = 998244353;

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int n, s, a, b;
	cin >> n >> s >> a >> b;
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
	cout << P[(size_t)n * W + s] << "\n";
	return 0;
}
