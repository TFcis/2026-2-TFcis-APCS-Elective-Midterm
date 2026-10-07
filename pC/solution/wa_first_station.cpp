// 錯誤解：走到第一家店就直接補到足以走到終點，無視後面所有店。
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int n;
	ll m, x;
	cin >> n >> m >> x;
	vector<ll> p(n), t(n);
	for (auto &v : p) cin >> v;
	for (auto &v : t) cin >> v;
	int b = 0;
	for (int i = 1; i < n; i++)
		if (p[i] < p[b]) b = i;
	if (x < p[b]) {
		cout << -1 << '\n';
		return 0;
	}
	ll f = x - p[b], d = m - p[b], k = 0;
	if (f < d) k = (d - f + t[b] - 1) / t[b];
	cout << m + k << '\n';
	return 0;
}
