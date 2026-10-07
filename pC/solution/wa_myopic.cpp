// 錯誤解：短視貪心。每到一個站，只補到剛好能走到「下一個站（或終點）」，不看後面有沒有更好的站。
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
	s.push_back({m, 1});
	if (x < s[0].first) {
		cout << -1 << '\n';
		return 0;
	}
	ll f = x - s[0].first, eats = 0;
	for (int i = 0; i < n; i++) {
		ll d = s[i + 1].first - s[i].first;
		if (f < d) {
			ll k = (d - f + s[i].second - 1) / s[i].second;
			eats += k;
			f += k * s[i].second;
		}
		f -= d;
	}
	cout << m + eats << '\n';
	return 0;
}
