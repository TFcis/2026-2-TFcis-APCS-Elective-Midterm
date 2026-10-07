// 子任務「所有 t 相同」專用：效率相同，補在哪裡都一樣，只要總補油量 >= 全程所需。
// 檢查能否抵達最左邊的店；答案 = m + ceil(max(0, m - x) / t)。（t 不同時錯誤）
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
	if (x < *min_element(p.begin(), p.end())) {
		cout << -1 << '\n';
		return 0;
	}
	ll k = x >= m ? 0 : (m - x + t[0] - 1) / t[0];
	cout << m + k << '\n';
	return 0;
}
