// s = a = b <= 5：任何速度都能轉移到 [1, s] 的任何速度，結尾一定煞得住
// 即每步走 1..s 階的爬樓梯，f[i] = f[i-1] + ... + f[i-s]
#include <bits/stdc++.h>
using namespace std;

const int MOD = 998244353;

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int n, s, a, b;
	cin >> n >> s >> a >> b;
	vector<long long> f(n + 1, 0);
	f[0] = 1;
	for (int i = 1; i <= n; i++) {
		for (int j = 1; j <= s && j <= i; j++) f[i] += f[i - j];
		f[i] %= MOD;
	}
	cout << f[n] << "\n";
	return 0;
}
