// 子任務 n = 1 專用：只有一家店，只讀第一家店（n > 1 時錯誤）。
// 到店前油量不足 -> -1；否則在該店補 ceil((m - p - 剩油) / t) 次，答案 = m + 補油次數。
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int n;
	ll m, x, p, t;
	cin >> n >> m >> x >> p;
	for (int i = 1; i < n; i++) {
		ll tmp;
		cin >> tmp;
	}
	cin >> t;
	if (x < p) {
		cout << -1 << '\n';
		return 0;
	}
	ll f = x - p, d = m - p, k = 0;
	if (f < d) k = (d - f + t - 1) / t;
	cout << m + k << '\n';
	return 0;
}
