// 暴力但保證正確：不去重，直接枚舉 k = 0..m-1，對每個 k 依輸入順序檢查所有 A_i，遇到失敗就跳出。
// 最壞 O(n*m)：只有「大多數 k 要檢查很久才失敗」的資料（如 trap）會 TLE，隨機資料會很快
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
	for (int k = 0; k < m; k++) {
		bool ok = true;
		for (int i = 0; i < n; i++) {
			if (b[(a[i] + k) % m] != '1') {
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
