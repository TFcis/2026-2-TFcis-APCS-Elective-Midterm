// 預期解：O(n log n)
// 依位置排序，終點視為 t = INF 的虛擬站。對每個站 i 用單調堆疊找「右邊第一個 t 嚴格更大的站」nxt[i]。
// 抵達站 i 時：若油量不足以直達 nxt[i]，就在 i 補剛好夠的次數 ceil((d - f) / t_i)，然後一路開到 nxt[i]（中間較差的站直接略過）。
// 總天數 = 補油次數 + 位置移動 m。起點到第一站若油量不足則為 -1（之後每站 t >= 1，必能補到夠）。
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
	vector<int> nxt(n, n);
	vector<int> st;
	for (int i = n; i >= 0; i--) {
		while (!st.empty() && eff[st.back()] <= eff[i]) st.pop_back();
		if (i < n) nxt[i] = st.back();
		st.push_back(i);
	}
	ll f = x - pos[0], days = pos[0];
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
