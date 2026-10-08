// 直接判最高票者當選：全體票數 1 號是唯一最高就認為每種切法都能當選（輸出所有 m），否則一個都沒有。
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
	vector<int> cnt(k + 1), res;
	for (int i = 0; i < n; i++) {
		int a;
		cin >> a;
		cnt[a]++;
	}
	bool ok = cnt[1] > 0;
	for (int c = 2; c <= k; c++)
		if (cnt[c] >= cnt[1]) ok = false;
	if (ok)
		for (int m = 1; m <= (n + 1) / 2; m++) res.push_back(m);
	emit(res);
	return 0;
}
