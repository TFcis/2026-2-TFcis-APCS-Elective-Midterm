// 子任務 n <= 8 專用：O(2^n * n) 枚舉「要在哪些店補油（停靠站）」。
// 對每個子集，沿位置由左到右：只在子集中的店補油，每次補剛好能直達下一個停靠站（或終點）的次數；
// 其餘店直接經過。所有可行子集取最小補油次數。n 大時 2^n 超時。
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
	ll best = -1;
	for (ll mask = 0; mask < (1LL << min(n, 62)); mask++) {
		// 停靠站序列
		ll cur = 0, f = x, eats = 0;
		bool ok = true;
		int last = -1;  // 上一個停靠站
		for (int i = 0; i <= n && ok; i++) {
			bool stop = (i == n) || (mask >> i & 1);
			if (!stop) continue;
			ll target = (i == n) ? m : s[i].first;
			if (last >= 0) {
				ll d = target - cur;
				if (f < d) {
					ll k = (d - f + s[last].second - 1) / s[last].second;
					eats += k;
					f += k * s[last].second;
				}
			} else if (f < target - cur) {
				ok = false;
				break;
			}
			f -= target - cur;
			cur = target;
			last = i;
		}
		if (ok && (best < 0 || m + eats < best)) best = m + eats;
	}
	cout << best << '\n';
	return 0;
}
