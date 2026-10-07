// 前綴和 dp，但區間差 pre[hi]-pre[lo-1] 沒有補 MOD，取模後可能出現負數
// 答案小於 MOD 之前不會出錯，一旦繞過 MOD 就可能錯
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
					if (lo <= hi) v += pre[hi] - pre[lo - 1]; // 錯：可能為負
				}
			}
			cur[j] = (cur[j - 1] + v) % MOD; // 負值未修正
		}
	}
	cout << P[(size_t)n * W + min(s, b)] << "\n"; // 可能輸出負數
	return 0;
}
