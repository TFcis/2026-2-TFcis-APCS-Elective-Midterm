// 預期解：對每個候選人建前綴和（以位置為主、候選人連續存放，讓一個區間的 k 筆查詢落在連續記憶體）。
// 區間長度 m 從 1 到 ceil(n/2) 全部窮舉，每個 m 共 ceil(n/m) 個區間，
// 每個區間用前綴和 O(k) 找出唯一最高票者（廢票 0 不參與；最後不足 m 人的區間補的 0 本來就不會被計入），
// 累計各候選人得分，1 號為唯一最高得分者就把 m 收進答案（由小到大自然有序）。
// 複雜度 O(nk + k * sum_m ceil(n/m)) = O(k n log n)。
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
	vector<int> res, score(w);
	for (int m = 1; m <= cap; m++) {
		fill(score.begin(), score.end(), 0);
		for (int l = 0; l < n; l += m) {
			int r = min(n, l + m);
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
		bool ok = true;
		for (int c = 2; c <= k; c++)
			if (score[c] >= score[1]) {
				ok = false;
				break;
			}
		if (ok) res.push_back(m);
	}
	emit(res);
	return 0;
}
