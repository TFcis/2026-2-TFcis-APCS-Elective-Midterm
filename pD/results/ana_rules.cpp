// 分析工具（不是題目解法）：對一筆輸入，輸出「在多組可行 m 中，用不同挑選規則會選到哪個 m」。
// 輸出一行（空白分隔）：
//   R0 最大 m（現行規則）          R1 1 號得分最高，同分取較大 m
//   R2 與第二名分差最大，同分取較大 m   R3 分差佔區間數比例最大，同分取較大 m
//   R4 最小 m                      R5 可行 m 的個數
// 沒有任何可行 m 時前五項皆為 -1，R5 為 0。
#include <bits/stdc++.h>
using namespace std;

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int n, k;
	cin >> n >> k;
	int cap = max(1, n / 2);
	int w = k + 1;
	vector<int> pre((size_t)(n + 1) * w, 0);
	for (int i = 0; i < n; i++) {
		int a;
		cin >> a;
		memcpy(&pre[(size_t)(i + 1) * w], &pre[(size_t)i * w], sizeof(int) * w);
		pre[(size_t)(i + 1) * w + a]++;
	}
	vector<int> score(w);
	int r0 = -1, r1 = -1, r2 = -1, r3 = -1, r4 = -1, cntValid = 0;
	long long b1 = -1, b2 = -1;
	long long b3n = -1, b3d = 1;
	for (int m = cap; m >= 1; m--) {
		fill(score.begin(), score.end(), 0);
		int q = 0;
		for (int l = 0; l < n; l += m) {
			int r = min(n, l + m);
			q++;
			const int* lo = &pre[(size_t)l * w];
			const int* hi = &pre[(size_t)r * w];
			int best = 0, who = 0;
			bool tie = false;
			for (int c = 1; c <= k; c++) {
				int x = hi[c] - lo[c];
				if (x > best) best = x, who = c, tie = false;
				else if (x == best && x > 0) tie = true;
			}
			if (who && !tie) score[who]++;
		}
		int second = 0;
		for (int c = 2; c <= k; c++) second = max(second, score[c]);
		if (score[1] <= second) continue;
		cntValid++;
		long long margin = score[1] - second;
		if (r0 < 0) r0 = m;
		r4 = m;
		if (score[1] > b1) b1 = score[1], r1 = m;
		if (margin > b2) b2 = margin, r2 = m;
		if (margin * b3d > b3n * q) b3n = margin, b3d = q, r3 = m;
	}
	cout << r0 << ' ' << r1 << ' ' << r2 << ' ' << r3 << ' ' << r4 << ' ' << cntValid << '\n';
	return 0;
}
