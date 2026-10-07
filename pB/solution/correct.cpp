// 預期正解：C 以 m 為週期，所以 A_i 只有 A_i % m 有意義，答案若存在必 < m
// 用 bucket 記錄 A 出現過哪些餘數 r（最多 m 種），再枚舉 k = 0..m-1，
// 檢查每個出現過的 r 是否都有 B[(r+k)%m] == '1'，第一個全滿足的 k 即為答案。O(n + m^2)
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
	for (int k = 0; k < m; k++) {
		bool ok = true;
		for (int r : res) {
			if (b[(r + k) % m] != '1') {
				ok = false;
				break;
			}
		}
		if (ok) {
			cout << k << "\n";
			return 0;
		}
	}
	cout << -1 << "\n";
	return 0;
}
