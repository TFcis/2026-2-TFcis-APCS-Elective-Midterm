// 子任務 m <= 1e6 專用：開長度 m+1 的陣列，以「位置」為索引，由右往左用單調堆疊算出每個位置的下一個更好的站，
// 再由左往右一格一格掃過去模擬。時間與空間 O(m + n)，m 大時記憶體爆掉。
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
	vector<ll> eff(m + 1, 0);
	for (int i = 0; i < n; i++) eff[p[i]] = t[i];
	eff[m] = LLONG_MAX;
	vector<int> nxt(m + 1, (int)m), st;
	for (int i = (int)m; i >= 0; i--) {
		if (eff[i] == 0) continue;  // 不是店
		while (!st.empty() && eff[st.back()] <= eff[i]) st.pop_back();
		if (i < m) nxt[i] = st.back();
		st.push_back(i);
	}
	ll f = x, days = 0;
	int stop = -1;
	for (int pos = 0; pos < m; pos++) {
		if (eff[pos] && (stop == -1 || stop == pos)) {
			int j = nxt[pos];
			ll d = j - pos;
			if (f < d) {
				ll k = (d - f + eff[pos] - 1) / eff[pos];
				f += k * eff[pos];
				days += k;
			}
			stop = j;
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
