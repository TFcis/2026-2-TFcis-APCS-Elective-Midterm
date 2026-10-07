// 沒排除小區並列最高：區間內票數並列最高時，直接取編號最小的那位為該區民意（全是廢票的區仍無人得分）。
#include <bits/stdc++.h>
using namespace std;

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int n, k;
	cin >> n >> k;
	int w = k + 1;
	vector<int> pre((size_t)(n + 1) * w, 0);
	for (int i = 0; i < n; i++) {
		int a;
		cin >> a;
		memcpy(&pre[(size_t)(i + 1) * w], &pre[(size_t)i * w], sizeof(int) * w);
		pre[(size_t)(i + 1) * w + a]++;
	}
	auto cnt = [&](int l, int r, int c) { return pre[(size_t)r * w + c] - pre[(size_t)l * w + c]; };
	vector<int> score(w);
	for (int m = n; m >= 1; m--) {
		fill(score.begin(), score.end(), 0);
		for (int l = 0; l < n; l += m) {
			int r = min(n, l + m);
			int best = 0, who = 0;
			for (int c = 1; c <= k; c++) {
				int x = cnt(l, r, c);
				if (x > best) best = x, who = c;
			}
			if (who) score[who]++;
		}
		bool ok = true;
		for (int c = 2; c <= k; c++)
			if (score[c] >= score[1]) ok = false;
		if (ok) {
			cout << m << '\n';
			return 0;
		}
	}
	cout << -1 << '\n';
	return 0;
}
