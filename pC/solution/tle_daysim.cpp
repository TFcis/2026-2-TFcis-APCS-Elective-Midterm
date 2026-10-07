// TLE：逐日模擬。決策與預期解相同（每個停靠站補到剛好能直達下一個更好的站），
// 但一天一天地模擬，連走路與補油都是 O(1) 一天，總時間 O(答案)，m 大時超時。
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
	vector<int> id(n);
	iota(id.begin(), id.end(), 0);
	sort(id.begin(), id.end(), [&](int a, int b) { return p[a] < p[b]; });
	vector<ll> pos(n + 1), eff(n + 1);
	for (int i = 0; i < n; i++) pos[i] = p[id[i]], eff[i] = t[id[i]];
	pos[n] = m;
	eff[n] = LLONG_MAX;
	vector<int> nxt(n, n), st;
	for (int i = n; i >= 0; i--) {
		while (!st.empty() && eff[st.back()] <= eff[i]) st.pop_back();
		if (i < n) nxt[i] = st.back();
		st.push_back(i);
	}
	ll cur = 0, f = x, days = 0;
	int ptr = 0;   // 下一個要經過的站
	int stop = 0;  // 目前決定要補油的停靠站
	while (cur < m) {
		if (ptr < n && cur == pos[ptr]) {
			if (ptr == stop) {
				ll d = pos[nxt[ptr]] - cur;
				if (f < d) {
					f += eff[ptr];
					days++;
					continue;  // 補一次再重新判斷
				}
				stop = nxt[ptr];
			}
			ptr++;
		}
		if (f == 0) {
			cout << -1 << '\n';
			return 0;
		}
		f--, cur++, days++;
	}
	cout << days << '\n';
	return 0;
}
