// 替代解（驗證用，暴力）：照題意逐步模擬。對每個 m，真的把最後一區用 0 補滿，
// 對每個區間用 map 統計非 0 票數，取出唯一最高者；再用 map 統計得分，判斷 1 號是否為唯一最高分。
// 複雜度 O(n^2 log k)，只能通過小 n；用來驗證預期解。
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
	vector<int> a(n);
	for (auto& x : a) cin >> x;
	vector<int> res;
	for (int m = 1; m <= (n + 1) / 2; m++) {
		vector<int> b = a;
		while (b.size() % m) b.push_back(0);
		map<int, int> score;
		for (size_t l = 0; l < b.size(); l += m) {
			map<int, int> cnt;
			for (size_t j = l; j < l + m; j++)
				if (b[j] != 0) cnt[b[j]]++;
			int top = 0;
			for (auto& p : cnt) top = max(top, p.second);
			vector<int> who;
			for (auto& p : cnt)
				if (p.second == top) who.push_back(p.first);
			if (who.size() == 1) score[who[0]]++;
		}
		int s1 = score.count(1) ? score[1] : 0;
		bool ok = s1 > 0;
		for (auto& p : score)
			if (p.first != 1 && p.second >= s1) ok = false;
		if (ok) res.push_back(m);
	}
	emit(res);
	return 0;
}
