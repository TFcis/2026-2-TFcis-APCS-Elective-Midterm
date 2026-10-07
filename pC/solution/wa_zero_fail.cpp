// 錯誤解：誤以為油量歸 0 就會失敗，所以任何時候都要求出發時油量「嚴格大於」距離；
// 抵達第一家店或終點時剛好 0 油也被當成失敗/多補一次。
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
	if (x <= pos[0]) {  // 認為到第一站時油量 0 會死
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
		if (f <= d) {  // 要求抵達時油量 >= 1
			ll k = (d - f) / eff[i] + 1;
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
