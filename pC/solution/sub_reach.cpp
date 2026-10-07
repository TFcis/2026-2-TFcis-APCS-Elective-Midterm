// 子任務「保證一定能走回家」專用：既然保證 x >= 最左邊店的位置，就不做任何 -1 的檢查，
// 其餘同預期解（單調堆疊找下一個更好的站，補剛好夠的次數）。若實際走不到，會輸出錯誤的數字而非 -1。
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
