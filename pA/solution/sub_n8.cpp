// 針對 n <= 8 的子任務：直接遞迴列舉每一步走多遠，走到 n 且最後速度 <= b 就計數
// 作法與 brute_dfs 相同，但寫成「枚舉步幅序列」的風格（先不管速度限制，到終點才檢查整條序列）
#include <bits/stdc++.h>
using namespace std;

int n, s, a, b;
vector<int> seq;
long long cnt = 0;

bool ok() {
	int v = 0;
	for (int x : seq) {
		if (x < max(1, v - b) || x > min(s, v + a)) return false;
		v = x;
	}
	return v <= b;
}

void go(int rest) {
	if (rest == 0) {
		if (ok()) cnt++;
		return;
	}
	for (int x = 1; x <= rest && x <= s; x++) {
		seq.push_back(x);
		go(rest - x);
		seq.pop_back();
	}
}

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	cin >> n >> s >> a >> b;
	go(n);
	cout << cnt % 998244353 << "\n";
	return 0;
}
