// 子任務 2 專用（k <= 8）：每位候選人記錄出現位置，區間內的票數用二分搜尋 (lower_bound 相減) 取得。
// 每個區間 O(k log n)，總共 O(k n log^2 n)；k <= 8 剛好跑得完，k 大時超時。答案本身正確。
#include <bits/stdc++.h>
using namespace std;

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int n, k;
	cin >> n >> k;
	vector<vector<int>> pos(k + 1);
	for (int i = 0; i < n; i++) {
		int a;
		cin >> a;
		pos[a].push_back(i);
	}
	vector<int> score(k + 1);
	for (int m = n; m >= 1; m--) {
		fill(score.begin(), score.end(), 0);
		for (int l = 0; l < n; l += m) {
			int r = min(n, l + m);
			int best = 0, who = 0;
			bool tie = false;
			for (int c = 1; c <= k; c++) {
				int x = lower_bound(pos[c].begin(), pos[c].end(), r) - lower_bound(pos[c].begin(), pos[c].end(), l);
				if (x > best) best = x, who = c, tie = false;
				else if (x == best && x > 0) tie = true;
			}
			if (who && !tie) score[who]++;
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
