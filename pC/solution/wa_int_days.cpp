// 錯誤解：輸入與油量都用 long long，但總天數存在 int，答案超過 2^31-1 時溢位。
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
	ll f = x - pos[0];
	int days = (int)pos[0];  // 天數用 int
	for (int i = 0; i < n;) {
		int j = nxt[i];
		ll d = pos[j] - pos[i];
		if (f < d) {
			ll k = (d - f + eff[i] - 1) / eff[i];
			days += k;
			f += k * eff[i];
		}
		days += d;
		f -= d;
		i = j;
	}
	cout << days << '\n';
	return 0;
}
