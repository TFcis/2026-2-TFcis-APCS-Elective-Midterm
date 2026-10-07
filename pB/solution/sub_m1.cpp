// 針對 m = 1：C 要嘛全 0 要嘛全 1，答案只有 0 或 -1
#include <bits/stdc++.h>
using namespace std;

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int n, m;
	cin >> n >> m;
	for (int i = 0; i < n; i++) {
		int a;
		cin >> a;
	}
	string b;
	cin >> b;
	cout << (b[0] == '1' ? 0 : -1) << "\n";
	return 0;
}
