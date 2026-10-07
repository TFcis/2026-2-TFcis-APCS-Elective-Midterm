// 暴力解（保證正確、但極慢）：直接對題目的狀態 (位置, 油量) 做 BFS，每一步為一天。
// 油量多於「剩餘路程」沒有意義，故截斷在 m - pos。只能處理很小的 m。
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
	map<ll, ll> eff;
	for (int i = 0; i < n; i++) eff[p[i]] = t[i];
	// dist[pos][fuel]
	vector<vector<int>> dist(m + 1, vector<int>(m + 1, -1));
	deque<pair<int, int>> q;
	dist[0][min(x, m)] = 0;
	q.push_back({0, (int)min(x, m)});
	while (!q.empty()) {
		auto [pos, f] = q.front();
		q.pop_front();
		int d = dist[pos][f];
		if (pos == m) {
			cout << d << '\n';
			return 0;
		}
		if (f > 0) {
			int nf = f - 1;
			if (dist[pos + 1][nf] < 0) dist[pos + 1][nf] = d + 1, q.push_back({pos + 1, nf});
		}
		auto it = eff.find(pos);
		if (it != eff.end()) {
			int nf = (int)min<ll>(f + it->second, m - pos);
			if (dist[pos][nf] < 0) dist[pos][nf] = d + 1, q.push_back({pos, nf});
		}
	}
	cout << -1 << '\n';
	return 0;
}
