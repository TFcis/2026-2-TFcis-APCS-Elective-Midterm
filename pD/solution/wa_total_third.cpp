// 直接判全體票數：1 號的總票數超過 n/k 就當選（此時一個區間 m = n 就夠，輸出 n），否則輸出 -1。
#include <bits/stdc++.h>
using namespace std;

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
	cout << (c1 * k > n ? n : -1) << '\n';
	return 0;
}
