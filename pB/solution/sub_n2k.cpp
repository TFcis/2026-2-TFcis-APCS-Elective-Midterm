// 針對 n <= 2000（預想假解：對每個元素都窮舉 0~m-1，用 bucket 取交集 O(nm)）
// cnt[k] = 有多少個 A_i 在平移 k 後落在 1 上，最後找最小的 cnt[k] == n。n=2e5 時 4e8 次含取餘運算會 TLE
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
	vector<int> cnt(m, 0);
	for (int i = 0; i < n; i++)
		for (int k = 0; k < m; k++)
			if (b[(a[i] + k) % m] == '1') cnt[k]++;
	for (int k = 0; k < m; k++) {
		if (cnt[k] == n) {
			cout << k << "\n";
			return 0;
		}
	}
	cout << -1 << "\n";
	return 0;
}
