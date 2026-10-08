// 子任務 3 專用（沒有廢票）：把 0 當成第 0 號候選人一起比票數；若該區唯一最高是 0，0 號得 1 分，
// 且 1 號必須同時贏過 0 號的得分才算當選。沒有廢票時 0 永遠不會出現，結果正確；有廢票時答錯。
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
	int cap = (n + 1) / 2;
	int w = k + 1;
	vector<int> pre((size_t)(n + 1) * w, 0);
	for (int i = 0; i < n; i++) {
		int a;
		cin >> a;
		memcpy(&pre[(size_t)(i + 1) * w], &pre[(size_t)i * w], sizeof(int) * w);
		pre[(size_t)(i + 1) * w + a]++;
	}
	auto cnt = [&](int l, int r, int c) { return pre[(size_t)r * w + c] - pre[(size_t)l * w + c]; };
	vector<int> res, score(w);
	for (int m = 1; m <= cap; m++) {
		fill(score.begin(), score.end(), 0);
		for (int l = 0; l < n; l += m) {
			int r = min(n, l + m);
			int best = -1, who = 0;
			bool tie = false;
			for (int c = 0; c <= k; c++) {
				int x = cnt(l, r, c);
				if (x > best) best = x, who = c, tie = false;
				else if (x == best) tie = true;
			}
			if (!tie) score[who]++;
		}
		bool ok = true;
		for (int c = 0; c <= k; c++)
			if (c != 1 && score[c] >= score[1]) ok = false;
		if (ok) res.push_back(m);
	}
	emit(res);
	return 0;
}
