// s <= 10：陣列開 [N][11]，直接枚舉上一步速度的 O(n*s*s) dp，不用前綴和
#include <bits/stdc++.h>
using namespace std;

const int MOD = 998244353;
const int N = 100005;
int f[N][11];

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int n, s, a, b;
	cin >> n >> s >> a >> b;
	s = min(s, 10); // 子任務保證 s <= 10
	for (int i = 1; i <= n; i++) {
		for (int j = 1; j <= s && j <= i; j++) {
			long long v = 0;
			if (i == j) {
				if (j <= a) v = 1;
			} else {
				for (int k = max(1, j - a); k <= min(s, j + b); k++) v += f[i - j][k];
			}
			f[i][j] = v % MOD;
		}
	}
	long long ans = 0;
	for (int j = 1; j <= min(s, b); j++) ans += f[n][j];
	cout << ans % MOD << "\n";
	return 0;
}
