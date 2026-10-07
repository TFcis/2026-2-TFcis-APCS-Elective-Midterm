// 錯誤：把 A_i 當成 1-indexed 位置而減 1（題目只有 C 的第一項是 C_0，C_{A_i+k} 不需要再減 1）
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
		seen[(a - 1) % m] = 1;
	}
	string b;
	cin >> b;
	vector<int> res;
	for (int r = 0; r < m; r++)
		if (seen[r]) res.push_back(r);
	for (int k = 0; k < m; k++) {
		bool ok = true;
		for (int r : res)
			if (b[(r + k) % m] != '1') {
				ok = false;
				break;
			}
		if (ok) {
			cout << k << "\n";
			return 0;
		}
	}
	cout << -1 << "\n";
	return 0;
}
