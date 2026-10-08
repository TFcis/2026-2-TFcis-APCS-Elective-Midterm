// 子任務 1 專用（k = 2, n <= 100）：只記 1 號與 2 號的票數，對每個 m 逐元素暴力掃描。
// k > 2 時 3 號以上的候選人被忽略，會答錯；n 大時 O(n^2) 超時。
#include <bits/stdc++.h>
using namespace std;

static void emit(const vector<int>& res) {
	cout << res.size() << '\n';
	for (size_t i = 0; i < res.size(); i++) cout << (i ? " " : "") << res[i];
	cout << '\n';
}

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int n, k;
	cin >> n >> k;
	vector<int> a(n), res;
	for (auto& x : a) cin >> x;
	for (int m = 1; m <= (n + 1) / 2; m++) {
		int s1 = 0, s2 = 0;
		for (int l = 0; l < n; l += m) {
			int c1 = 0, c2 = 0;
			for (int j = l; j < min(n, l + m); j++) c1 += a[j] == 1, c2 += a[j] == 2;
			if (c1 > c2) s1++;
			else if (c2 > c1) s2++;
		}
		if (s1 > s2) res.push_back(m);
	}
	emit(res);
	return 0;
}
