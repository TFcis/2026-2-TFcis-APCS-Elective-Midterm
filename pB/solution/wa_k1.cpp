// 錯誤：k 從 1 枚舉到 m（忘了 k = 0 也是合法答案；k = m 與 k = 0 等價但會輸出 m）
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
	vector<int> res;
	for (int r = 0; r < m; r++)
		if (seen[r]) res.push_back(r);
	for (int k = 1; k <= m; k++) {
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
