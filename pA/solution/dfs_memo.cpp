// DFS + memoization：state (pos, v)，每個 state 枚舉下一步速度 O(s)
// 總複雜度 O(n*s*s)，s <= 10 時可過，s 大時 TLE
#include <bits/stdc++.h>
using namespace std;

const int MOD = 998244353;
int n, s, a, b;
vector<vector<int>> memo;

int dfs(int pos, int v) {
	if (pos == n) return v <= b ? 1 : 0;
	int &r = memo[pos][v];
	if (r != -1) return r;
	long long res = 0;
	int lo = max(1, v - b), hi = min(s, v + a);
	for (int j = lo; j <= hi && pos + j <= n; j++) res += dfs(pos + j, j);
	return r = res % MOD;
}

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	cin >> n >> s >> a >> b;
	memo.assign(n + 1, vector<int>(s + 1, -1));
	cout << dfs(0, 0) << "\n";
	return 0;
}
