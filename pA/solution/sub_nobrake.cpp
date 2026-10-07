// n <= 1000, s <= b：不必擔心煞車不及（結尾速度 <= s <= b 恆成立）
// 直接 O(n*s*s) 的 dp，答案為 f[n][*] 全部加總，不檢查結尾條件
#include <bits/stdc++.h>
using namespace std;

const int MOD = 998244353;

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int n, s, a, b;
	cin >> n >> s >> a >> b;
	vector<vector<long long>> f(n + 1, vector<long long>(s + 1, 0));
	for (int i = 1; i <= n; i++) {
		for (int j = 1; j <= s && j <= i; j++) {
			if (i == j) {
				if (j <= a) f[i][j] = 1;
			} else {
				for (int k = max(1, j - a); k <= min(s, j + b); k++) f[i][j] += f[i - j][k];
				f[i][j] %= MOD;
			}
		}
	}
	long long ans = 0;
	for (int j = 1; j <= s; j++) ans += f[n][j];
	cout << ans % MOD << "\n";
	return 0;
}
