// 暴搜：DFS 不記錄，列舉所有走法，抵達 n 且速度 <= b 時答案 +1
// 時間複雜度與答案大小同階，只有 n 很小時才跑得動
#include <bits/stdc++.h>
using namespace std;

int n, s, a, b;
long long cnt = 0;

void dfs(int pos, int v) {
	if (pos == n) {
		if (v <= b) cnt++;
		return;
	}
	int lo = max(1, v - b), hi = min(s, v + a);
	for (int j = lo; j <= hi && pos + j <= n; j++) dfs(pos + j, j);
}

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	cin >> n >> s >> a >> b;
	dfs(0, 0);
	cout << cnt % 998244353 << "\n";
	return 0;
}
