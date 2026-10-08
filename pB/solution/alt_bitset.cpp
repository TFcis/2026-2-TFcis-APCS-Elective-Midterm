// 驗證用的另一種解法（bitset）：把 B 接成兩倍長 B2，ok[k] = AND_{r 出現過} B2[k + r]
// 對每種出現過的餘數 r 做一次 ok &= (B2 >> r)，最後取 ok 的最低位（只看 k < m）。O(n + m * m / 64)
#include <bits/stdc++.h>
using namespace std;

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int n, m;
	cin >> n >> m;
	vector<char> seen(m, 0);
	for (int i = 0; i < n; i++) {
		int a;
		cin >> a;
		seen[a % m] = 1;
	}
	string b;
	cin >> b;
	bitset<10000> b2, ok;
	for (int i = 0; i < 2 * m; i++)
		if (b[i % m] == '1') b2[i] = 1;
	ok.set();
	for (int r = 0; r < m; r++)
		if (seen[r]) ok &= (b2 >> r);
	for (int k = 0; k < m; k++) {
		if (ok[k]) {
			cout << k << "\n";
			return 0;
		}
	}
	cout << -1 << "\n";
	return 0;
}
