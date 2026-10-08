// 只看 1 號的票：區間內 1 號票數超過該區人數的 1/k 就算 1 號贏下該區（完全不看其他候選人）；
// 贏下的區數超過總區數的 1/k 就算當選。k = 2 且沒有廢票、沒有並列時剛好是對的。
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
	vector<int> res;
	for (int m = 1; m <= cap; m++) {
		int regions = 0, wins = 0;
		for (int l = 0; l < n; l += m) {
			int r = min(n, l + m);
			regions++;
			if ((long long)cnt(l, r, 1) * k > r - l) wins++;
		}
		if ((long long)wins * k > regions) res.push_back(m);
	}
	emit(res);
	return 0;
}
