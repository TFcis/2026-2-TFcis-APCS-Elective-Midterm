// 針對 n = 1：只有一個 A_1，從 k = 0 開始往後找第一個 B[(A_1+k)%m] == '1'
#include <bits/stdc++.h>
using namespace std;

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int n, m;
	cin >> n >> m;
	int a;
	cin >> a;
	string b;
	cin >> b;
	for (int k = 0; k < m; k++) {
		if (b[(a + k) % m] == '1') {
			cout << k << "\n";
			return 0;
		}
	}
	cout << -1 << "\n";
	return 0;
}
