// 隨機化／啟發式：認為「可行的長度不會剛好落在奇怪的位置」，只檢查 m = 1..300、m = ceil(n/2)，
// 以及固定種子隨機抽出的 3000 個長度，其餘長度不檢查。小 n 時幾乎全部都有檢查到。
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
	vector<int> cand;
	for (int m = 1; m <= min(cap, 300); m++) cand.push_back(m);
	cand.push_back(cap);
	mt19937 rng(20240229);
	for (int i = 0; i < 3000; i++) cand.push_back(rng() % cap + 1);
	sort(cand.begin(), cand.end());
	cand.erase(unique(cand.begin(), cand.end()), cand.end());
	for (int m : cand) {
		fill(score.begin(), score.end(), 0);
		for (int l = 0; l < n; l += m) {
			int r = min(n, l + m);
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
