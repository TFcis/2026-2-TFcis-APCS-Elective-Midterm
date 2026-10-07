// 子任務 n <= 2000 專用：預期解的樸素版，對「每個」站往右線性掃描找「下一個 t 嚴格更大的站」，再依此走。
// 最差（t 遞減或全相同）O(n^2)，n = 2e5 時超時；t 隨機時每次掃描很短，大多跑得很快。
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int n;
	ll m, x;
	cin >> n >> m >> x;
	vector<pair<ll, ll>> s(n);
	for (auto &v : s) cin >> v.first;
	for (auto &v : s) cin >> v.second;
	sort(s.begin(), s.end());
	s.push_back({m, LLONG_MAX});
	if (x < s[0].first) {
		cout << -1 << '\n';
		return 0;
	}
	vector<int> nxt(n);
	for (int i = 0; i < n; i++) {
		int j = i + 1;
		while (s[j].second <= s[i].second) j++;  // 終點 t = INF，必停
		nxt[i] = j;
	}
	ll f = x - s[0].first, days = s[0].first;
	for (int i = 0; i < n;) {
		int j = nxt[i];
		ll d = s[j].first - s[i].first;
		if (f < d) {
			ll k = (d - f + s[i].second - 1) / s[i].second;
			days += k;
			f += k * s[i].second;
		}
		days += d;
		f -= d;
		i = j;
	}
	cout << days << '\n';
	return 0;
}
