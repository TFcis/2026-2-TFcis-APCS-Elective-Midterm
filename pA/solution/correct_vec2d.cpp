// 標準解（O(n*s) 的 dp + 前綴和）的另一種寫法：
// 使用 vector<vector<long long>> 二維陣列，且每個位置先用一個迴圈算出各速度的方法數，
// 再用另一個迴圈把它轉成前綴和（而不是邊算邊累加）
// f[i][j] = 抵達第 i 階、最後一步為 j 的方法數；轉移時對第 i-j 階的前綴和做區間查詢
// 記憶體：(n+1)*(s+1) 個 long long，s = 500 時約 400MB
#include <bits/stdc++.h>
using namespace std;

const long long MOD = 998244353;

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int n, s, a, b;
	cin >> n >> s >> a >> b;
	// P[i][j]：處理完位置 i 後為前綴和 f[i][1] + ... + f[i][j]；處理中則暫存 f[i][j]
	vector<vector<long long>> P(n + 1, vector<long long>(s + 1, 0));
	for (int i = 1; i <= n; i++) {
		// 第一個迴圈：算出 f[i][j]
		for (int j = 1; j <= s && j <= i; j++) {
			long long v = 0;
			if (i == j) {
				if (j <= a) v = 1;
			} else {
				int lo = max(1, j - a), hi = min(s, j + b);
				if (lo <= hi) v = (P[i - j][hi] - P[i - j][lo - 1] + MOD) % MOD;
			}
			P[i][j] = v;
		}
		// 第二個迴圈：轉成前綴和
		for (int j = 1; j <= s; j++) P[i][j] = (P[i][j] + P[i][j - 1]) % MOD;
	}
	cout << P[n][min(s, b)] % MOD << "\n";
	return 0;
}
