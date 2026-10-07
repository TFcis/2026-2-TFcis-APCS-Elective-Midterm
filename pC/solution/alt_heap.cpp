// 替代解（不同演算法）：O(n log n)，反悔式貪心 + priority_queue
// 由左往右走，把經過的站的 t 丟進 max-heap。要走到下一個關鍵點（下一站或終點）油不夠時，
// 「回頭」在目前為止 t 最大的那個站補油（等價於當初就在那站多吃），補 ceil(缺口 / t_max) 次。
// 補油次數與預期解相同，用來交叉驗證。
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
	s.push_back({m, 0});
	priority_queue<ll> pq;
	ll fuel = x, cur = 0, eats = 0;
	for (int i = 0; i <= n; i++) {
		ll need = s[i].first - cur;
		if (fuel < need) {
			if (pq.empty()) {
				cout << -1 << '\n';
				return 0;
			}
			ll tb = pq.top();
			ll k = (need - fuel + tb - 1) / tb;
			eats += k;
			fuel += k * tb;
		}
		fuel -= need;
		cur = s[i].first;
		if (i < n) pq.push(s[i].second);
	}
	cout << m + eats << '\n';
	return 0;
}
