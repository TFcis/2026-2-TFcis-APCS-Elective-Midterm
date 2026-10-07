// O(n*s*s) dp，但加總時用 int 累加沒開 long long，累加多個接近 mod 的值時會溢位
// 只有答案很小、或每次只加兩個數（s=2）時才不會出事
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
			int v = 0;
			if (i == j) {
				if (j <= a) v = 1;
			} else {
				for (int k = max(1, j - a); k <= min(s, j + b); k++) v += f[i - j][k];
			}
			f[i][j] = v % MOD;
		}
	}
	int ans = 0;
	for (int j = 1; j <= min(s, b); j++) ans += f[n][j];
	cout << ans % MOD << "\n";
	return 0;
}
