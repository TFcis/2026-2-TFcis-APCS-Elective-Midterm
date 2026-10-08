// 常數過大：前綴和以「候選人為主」存成 pre[c][i]，每個區間查 k 次、每次都落在不同的陣列，cache miss 嚴重。
// 演算法與預期解相同、答案正確，但 k 大且需要掃很多區間時較慢。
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
	vector<vector<int>> pre(k + 1, vector<int>(n + 1, 0));
	for (int i = 0; i < n; i++) {
		int a;
		cin >> a;
		for (int c = 0; c <= k; c++) pre[c][i + 1] = pre[c][i] + (c == a);
	}
	vector<int> res, score(k + 1);
	for (int m = 1; m <= (n + 1) / 2; m++) {
		fill(score.begin(), score.end(), 0);
		for (int l = 0; l < n; l += m) {
			int r = min(n, l + m);
			int best = 0, who = 0;
			bool tie = false;
			for (int c = 1; c <= k; c++) {
				int x = pre[c][r] - pre[c][l];
				if (x > best) best = x, who = c, tie = false;
				else if (x == best && x > 0) tie = true;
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
