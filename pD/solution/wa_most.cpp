// 直接判最高票者當選：全體票數 1 號是唯一最高就輸出 n（一整區），否則輸出 -1（沒想到切開後仍可能當選）。
#include <bits/stdc++.h>
using namespace std;

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int n, k;
	cin >> n >> k;
	vector<int> cnt(k + 1);
	for (int i = 0; i < n; i++) {
		int a;
		cin >> a;
		cnt[a]++;
	}
	bool ok = cnt[1] > 0;
	for (int c = 2; c <= k; c++)
		if (cnt[c] >= cnt[1]) ok = false;
	cout << (ok ? n : -1) << '\n';
	return 0;
}
