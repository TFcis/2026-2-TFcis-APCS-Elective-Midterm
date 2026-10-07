// 驗證用的替代解：O(n*s^2) 的 dp，不使用前綴和，直接枚舉上一步速度
// 以「從前一階轉移出去」(push) 的方向寫，和正解 (pull + 前綴和) 寫法不同
#include <bits/stdc++.h>
using namespace std;

const int MOD = 998244353;

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int n, s, a, b;
	cin >> n >> s >> a >> b;
	vector<vector<int>> f(n + 1, vector<int>(s + 1, 0));
	for (int j = 1; j <= min(s, a) && j <= n; j++) f[j][j] = 1;
	for (int i = 1; i < n; i++) {
		for (int k = 1; k <= s; k++) {
			if (!f[i][k]) continue;
			int lo = max(1, k - b), hi = min(s, k + a);
			for (int j = lo; j <= hi && i + j <= n; j++) {
				f[i + j][j] += f[i][k];
				if (f[i + j][j] >= MOD) f[i + j][j] -= MOD;
			}
		}
	}
	long long ans = 0;
	for (int j = 1; j <= min(s, b); j++) ans += f[n][j];
	cout << ans % MOD << "\n";
	return 0;
}
