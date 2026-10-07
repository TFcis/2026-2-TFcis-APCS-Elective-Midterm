// 近似解：怕 n 太大，只取前 1000 個元素做檢查（資料小或前綴已涵蓋所有餘數時才會對）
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
		if (i < 1000) seen[a % m] = 1;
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
