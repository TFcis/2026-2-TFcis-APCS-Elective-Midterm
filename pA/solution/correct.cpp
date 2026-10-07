// 預期正解：O(n*s) 的 dp + 前綴和
// f[i][j] = 抵達第 i 階、最後一步（速度）為 j 的方法數 (1 <= j <= s)
// 從第 i-j 階、速度 k 轉移到速度 j 的條件：max(1,k-b) <= j <= min(s,k+a)
//   即 k 的範圍為 [max(1,j-a), min(s,j+b)]，對第 i-j 階的速度前綴和做區間查詢即可
// 第一步（速度 0）可走 1..min(s,a)；答案為 sum_{j<=min(s,b)} f[n][j]
#include <bits/stdc++.h>
using namespace std;

const int MOD = 998244353;

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int n, s, a, b;
	cin >> n >> s >> a >> b;
	int W = s + 1;
	// P[i*W + k] = f[i][1] + ... + f[i][k]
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
	int e = min(s, b);
	cout << (P[(size_t)n * W + e]) % MOD << "\n";
	return 0;
}
