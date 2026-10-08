// 針對 A_i <= m：A_i 本身就能當 bucket 的索引，不必取餘數
// 把 B 接成兩倍長，k 從 0 枚舉到 m-1，檢查所有出現過的 A_i 值。O(m^2)
// 若 A_i > m 會越界存取固定大小陣列（未定義行為，屬於子任務外的輸入）
#include <bits/stdc++.h>
using namespace std;

static char seen[5005];

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int n, m;
	cin >> n >> m;
	for (int i = 0; i < n; i++) {
		int a;
		cin >> a;
		seen[a] = 1;
	}
	string b;
	cin >> b;
	b += b;
	for (int k = 0; k < m; k++) {
		bool ok = true;
		for (int v = 1; v <= m && ok; v++)
			if (seen[v] && b[v + k] != '1') ok = false;
		if (ok) {
			cout << k << "\n";
			return 0;
		}
	}
	cout << -1 << "\n";
	return 0;
}
