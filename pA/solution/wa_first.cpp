// 第一步以為可以直接走到速度上限 s（忘記從速度 0 起步要受加速上限 a 限制）
// a >= s 時沒差（s1/s2/s5 會對）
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
				if (i == j) v += 1; // 錯：沒檢查 j <= a
				if (i - j >= 1) {
					const int *pre = &P[(size_t)(i - j) * W];
					int lo = max(1, j - a), hi = min(s, j + b);
					if (lo <= hi) v += pre[hi] - pre[lo - 1] + MOD;
				}
			}
			cur[j] = (cur[j - 1] + v) % MOD;
		}
	}
	cout << P[(size_t)n * W + min(s, b)] << "\n";
	return 0;
}
