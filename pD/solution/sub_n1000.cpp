// 子任務 4 專用（n <= 1000）：不用前綴和。對每個 m、每個區間，用計數陣列逐元素統計再找最高票。
// 每個 m 需 O(n + (n/m) k)，總共 O(n^2)；答案正確，但 n 大時超時。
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
	vector<int> a(n), res;
	for (auto& x : a) cin >> x;
	vector<int> cnt(k + 1), score(k + 1);
	for (int m = 1; m <= (n + 1) / 2; m++) {
		fill(score.begin(), score.end(), 0);
		for (int l = 0; l < n; l += m) {
			int r = min(n, l + m);
			fill(cnt.begin(), cnt.end(), 0);
			for (int j = l; j < r; j++) cnt[a[j]]++;
			int best = 0, who = 0;
			bool tie = false;
			for (int c = 1; c <= k; c++) {
				if (cnt[c] > best) best = cnt[c], who = c, tie = false;
				else if (cnt[c] == best && best > 0) tie = true;
			}
			if (who && !tie) score[who]++;
		}
		bool ok = true;
		for (int c = 2; c <= k; c++)
			if (score[c] >= score[1]) ok = false;
		if (ok) res.push_back(m);
	}
	emit(res);
	return 0;
}
