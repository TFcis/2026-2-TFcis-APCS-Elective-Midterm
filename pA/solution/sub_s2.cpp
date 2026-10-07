// s = a = b = 2：每步可走 1 或 2 階，任何速度都能轉移到任何速度，結尾也一定煞得住
// 即經典爬樓梯（費氏數列）f[i] = f[i-1] + f[i-2]
#include <bits/stdc++.h>
using namespace std;

const int MOD = 998244353;

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int n, s, a, b;
	cin >> n >> s >> a >> b;
	vector<long long> f(n + 2, 0);
	f[0] = 1;
	for (int i = 1; i <= n; i++) f[i] = (f[i - 1] + (i >= 2 ? f[i - 2] : 0)) % MOD;
	cout << f[n] << "\n";
	return 0;
}
