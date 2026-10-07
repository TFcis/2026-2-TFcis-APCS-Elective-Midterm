// TLE：把每個位置 0..m 都掃過一遍（一格一格走），補油則用除法一次算好。
// 決策與預期解相同，但時間 O(m + n log n)，m = 1e12 時超時。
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
	ll f = x, days = 0;
	int ptr = 0, stop = 0;
	for (ll cur = 0; cur < m; cur++) {
		if (ptr < n && cur == pos[ptr]) {
			if (ptr == stop) {
				ll d = pos[nxt[ptr]] - cur;
				if (f < d) {
					ll k = (d - f + eff[ptr] - 1) / eff[ptr];
					f += k * eff[ptr];
					days += k;
				}
				stop = nxt[ptr];
			}
			ptr++;
		}
		if (f == 0) {
			cout << -1 << '\n';
			return 0;
		}
		f--, days++;
	}
	cout << days << '\n';
	return 0;
}
