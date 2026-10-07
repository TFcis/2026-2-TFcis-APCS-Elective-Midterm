// 預想假解 [RE]：真的把 C 的前 1e9 項全算出來，再直接查表（記憶體超過限制 / 太慢）
#include <bits/stdc++.h>
using namespace std;

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int n, m;
	cin >> n >> m;
	vector<int> a(n);
	for (auto &x : a) cin >> x;
	string b;
	cin >> b;
	const long long LIM = 1000000000LL + 2005;
	vector<char> c(LIM);
	for (long long i = 0; i < LIM; i++) c[i] = b[i % m];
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
