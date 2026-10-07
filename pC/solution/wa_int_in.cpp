// 錯誤解：預期解的邏輯正確，但所有數值（m、p、x、t、油量、天數）都用 int，
// m, p 超過 2^31-1 時讀入失敗；即使讀得進來，天數也會溢位。
#include <bits/stdc++.h>
using namespace std;

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int n, m, x;
	cin >> n >> m >> x;
	vector<int> p(n), t(n);
	for (auto &v : p) cin >> v;
	for (auto &v : t) cin >> v;
	vector<int> id(n);
	iota(id.begin(), id.end(), 0);
	sort(id.begin(), id.end(), [&](int a, int b) { return p[a] < p[b]; });
	vector<int> pos(n + 1), eff(n + 1);
	for (int i = 0; i < n; i++) pos[i] = p[id[i]], eff[i] = t[id[i]];
	pos[n] = m;
	eff[n] = INT_MAX;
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
	int f = x - pos[0], days = pos[0];
	for (int i = 0; i < n;) {
		int j = nxt[i];
		int d = pos[j] - pos[i];
		if (f < d) {
			int k = (d - f + eff[i] - 1) / eff[i];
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
