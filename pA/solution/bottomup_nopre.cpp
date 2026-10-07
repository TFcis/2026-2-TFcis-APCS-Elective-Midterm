// bottom-up dp，沒有使用前綴和：f[i][j] 由 f[i-j][k] 對所有合法 k 逐一加總
// 複雜度 O(n*s*s)，s <= 10 可過
#include <bits/stdc++.h>
using namespace std;

const int MOD = 998244353;

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int n, s, a, b;
	cin >> n >> s >> a >> b;
	vector<vector<int>> f(n + 1, vector<int>(s + 1, 0));
	for (int i = 1; i <= n; i++) {
		for (int j = 1; j <= s && j <= i; j++) {
			long long v = 0;
			if (i == j) {
				if (j <= a) v = 1;
			} else {
				int lo = max(1, j - a), hi = min(s, j + b);
				for (int k = lo; k <= hi; k++) v += f[i - j][k];
			}
			f[i][j] = v % MOD;
		}
	}
	long long ans = 0;
	for (int j = 1; j <= min(s, b); j++) ans += f[n][j];
	cout << ans % MOD << "\n";
	return 0;
}
