// 預想假解 [RE] 的改良版：只算到 max(A) + m 為止的 C，查表檢查每個 k。
// A_i 小時（例如 A_i <= m）能過；max(A) 接近 1e9 時陣列過大而 RE / MLE
#include <bits/stdc++.h>
using namespace std;

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int n, m;
	cin >> n >> m;
	vector<int> a(n);
	int mx = 0;
	for (auto &x : a) cin >> x, mx = max(mx, x);
	string b;
	cin >> b;
	vector<char> c((size_t)mx + m + 1);
	for (size_t i = 0; i < c.size(); i++) c[i] = b[i % m];
	for (int k = 0; k < m; k++) {
		bool ok = true;
		for (int i = 0; i < n && ok; i++)
			if (c[a[i] + k] != '1') ok = false;
		if (ok) {
			cout << k << "\n";
			return 0;
		}
	}
	cout << -1 << "\n";
	return 0;
}
