// 把最後不足 m 人的零頭併進前一個區間（區間數取 floor(n/m)，最後一區可能有 m ~ 2m-1 人）。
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
		int regions = n / m;
		for (int i = 0; i < regions; i++) {
			int l = i * m, r = (i + 1 == regions) ? n : l + m;
			int best = 0, who = 0;
			bool tie = false;
			for (int c = 1; c <= k; c++) {
				int x = cnt(l, r, c);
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
