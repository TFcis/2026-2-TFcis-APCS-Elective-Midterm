// 直接判全體票數：1 號的總票數超過 n/k 就當選，此時認為每種切法都能當選（輸出所有 m），否則一個都沒有。
#include <bits/stdc++.h>
using namespace std;

static void emit(const vector<int>& res) {
	cout << res.size() << '\n';
	for (size_t i = 0; i < res.size(); i++) cout << (i ? " " : "") << res[i];
	cout << '\n';
}

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int n, k;
	cin >> n >> k;
	long long c1 = 0;
	for (int i = 0; i < n; i++) {
		int a;
		cin >> a;
		c1 += a == 1;
	}
	vector<int> res;
	if (c1 * k > n)
		for (int m = 1; m <= (n + 1) / 2; m++) res.push_back(m);
	emit(res);
	return 0;
}
