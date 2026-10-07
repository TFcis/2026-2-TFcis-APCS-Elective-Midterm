// TLE：走路用距離一次跳過去，但補油時不用除法，而是用迴圈一次一次補到夠。
// 補油次數 ceil(缺口 / t) 可達 1e12（t 很小、m 很大）時超時。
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
	if (x < pos[0]) {
		cout << -1 << '\n';
		return 0;
	}
	vector<int> nxt(n, n), st;
	for (int i = n; i >= 0; i--) {
		while (!st.empty() && eff[st.back()] <= eff[i]) st.pop_back();
		if (i < n) nxt[i] = st.back();
		st.push_back(i);
	}
	ll f = x - pos[0], days = pos[0];
	for (int i = 0; i < n;) {
		int j = nxt[i];
		ll d = pos[j] - pos[i];
		while (f < d) f += eff[i], days++;
		days += d;
		f -= d;
		i = j;
	}
	cout << days << '\n';
	return 0;
}
