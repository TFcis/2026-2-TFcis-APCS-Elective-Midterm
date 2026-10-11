// 標準解的做法，改用 vector<vector<int>> 當二維前綴和（pre[i][c] = A[0..i) 中 c 的個數），
// 不使用指標，複製前一列時不用 memcpy，而是用迴圈逐格複製。
// 區間長度 m 從 1 到 ceil(n/2) 全部窮舉，每個 m 共 ceil(n/m) 個區間，
// 每個區間用前綴和 O(k) 找出唯一最高票者（廢票 0 不參與；最後不足 m 人的區間補的 0 本來就不會被計入），
// 累計各候選人得分，1 號為唯一最高得分者就把 m 收進答案（由小到大自然有序）。
// 複雜度 O(nk + k * sum_m ceil(n/m)) = O(k n log n)。
#include <bits/stdc++.h>
using namespace std;

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int n, k;
	cin >> n >> k;
	int cap = (n + 1) / 2;

	vector<vector<int>> pre(n + 1, vector<int>(k + 1, 0));
	for (int i = 0; i < n; i++) {
		int a;
		cin >> a;
		for (int c = 0; c <= k; c++) pre[i + 1][c] = pre[i][c];
		pre[i + 1][a]++;
	}

	vector<int> res, score(k + 1);
	for (int m = 1; m <= cap; m++) {
		fill(score.begin(), score.end(), 0);
		for (int l = 0; l < n; l += m) {
			int r = min(n, l + m);
			int best = 0, who = 0;
			bool tie = false;
			for (int c = 1; c <= k; c++) {
				int x = pre[r][c] - pre[l][c];
				if (x > best) best = x, who = c, tie = false;
				else if (x == best && x > 0) tie = true;
			}
			if (who && !tie) score[who]++;
		}
		bool ok = true;
		for (int c = 2; c <= k; c++) {
			if (score[c] >= score[1]) {
				ok = false;
				break;
			}
		}
		if (ok) res.push_back(m);
	}

	cout << res.size() << '\n';
	for (size_t i = 0; i < res.size(); i++) cout << (i ? " " : "") << res[i];
	cout << '\n';
	return 0;
}
