// 子任務 n = 2 專用：假設恰好兩家店，分情況討論。
// 設位置較左者為 A、較右者為 B。
//  - 若 t_B > t_A：在 A 補到剛好能到 B，再於 B 補到剛好能到終點。
//  - 否則：在 A 一次補到能直達終點（B 不會更好）。
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int n;
	ll m, x;
	cin >> n >> m >> x;
	ll p[2], t[2];
	cin >> p[0] >> p[1] >> t[0] >> t[1];
	if (p[0] > p[1]) swap(p[0], p[1]), swap(t[0], t[1]);
	if (x < p[0]) {
		cout << -1 << '\n';
		return 0;
	}
	auto need = [](ll f, ll d, ll tt) { return f >= d ? 0LL : (d - f + tt - 1) / tt; };
	ll f = x - p[0], eats = 0;
	if (t[1] > t[0]) {
		ll d = p[1] - p[0];
		ll k = need(f, d, t[0]);
		eats += k;
		f += k * t[0] - d;
		eats += need(f, m - p[1], t[1]);
	} else {
		eats += need(f, m - p[0], t[0]);
	}
	cout << m + eats << '\n';
	return 0;
}
