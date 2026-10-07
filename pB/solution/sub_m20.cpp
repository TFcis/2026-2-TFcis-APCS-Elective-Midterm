// 針對 m <= 20（預想假解：對每個元素都窮舉 0~m-1 得到可行 k 的清單，再與目前清單兩兩比對取交集 O(nm^2)）
// m <= 20 時 n * m^2 <= 8e7 還能過；m 大時必 TLE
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
	vector<int> cur(m);
	iota(cur.begin(), cur.end(), 0);
	for (int i = 0; i < n; i++) {
		vector<int> good;
		for (int k = 0; k < m; k++)
			if (b[(a[i] + k) % m] == '1') good.push_back(k);
		vector<int> nxt;
		for (int x : cur)
			for (int y : good)
				if (x == y) {
					nxt.push_back(x);
					break;
				}
		cur.swap(nxt);
	}
	if (cur.empty()) cout << -1 << "\n";
	else cout << *min_element(cur.begin(), cur.end()) << "\n";
	return 0;
}
