#include <bits/stdc++.h>
#include "testlib.h"
using namespace std;

typedef long long ll;

const ll XMAX = 1000000000LL;
const ll MMAX = 1000000000000LL;

/*
 * gen rnd n m xmode amode pmode tmode tmax shuf seed
 *   n, m   : 店數、終點位置（需 m - n >= 1；xmode = 1 時需 m - n >= 2）
 *   xmode  : 初始飽肚值 x 與最左邊那家店位置 a 的關係
 *            0: x = a（剛好抵達第一家店，剩 0）   1: x < a（無法抵達，a >= 2）
 *            2: x 在 [a, min(1e9, m)] 隨機         3: x = min(1e9, m)
 *            4: x = a + 0~5
 *   amode  : 最左邊那家店位置 a
 *            0: a = 1（xmode = 1 時為 2）  1: 隨機  2: 盡量大（受 x <= 1e9 與留給其他店的空間限制）
 *   pmode  : 其餘 n-1 家店的位置分佈（皆落在 (a, m-1]）
 *            0: 均勻隨機  1: 緊貼 a 右側連續  2: 緊貼 m-1 左側連續  3: 等間距  4: 兩端各一半連續
 *   tmode  : 依位置由左至右的 t 分佈
 *            0: 隨機 [1,tmax]  1: 全部 tmax  2: 遞增(非嚴格)  3: 遞減(非嚴格)
 *            4: 山谷(先降後升)  5: 第一家最小、其餘隨機  6: 山峰(先升後降)
 *   tmax   : t 的上限
 *   shuf   : 1 = 輸入順序打亂，0 = 依位置排序
 *
 * gen exact n a t1 q eq seed
 *   第一家店位於 a 且 t = t1，x = a，m = a + t1*q，使得第一站恰好吃 q 次（整除、抵達終點剩 0）
 *   其餘店 t <= t1（eq = 1 時全部等於 t1，否則隨機），輸入順序打亂
 */

// 在 [lo, hi] 中取 c 個相異整數（由小到大）
static vector<ll> distinct_uniform(ll lo, ll hi, int c) {
	vector<ll> res;
	ll range = hi - lo + 1;
	if (c == 0) return res;
	if (range <= 4LL * c + 16) {
		vector<ll> all;
		for (ll v = lo; v <= hi; v++) all.push_back(v);
		shuffle(all.begin(), all.end());
		all.resize(c);
		res = all;
	} else {
		set<ll> used;
		while ((int)used.size() < c) used.insert(rnd.next(lo, hi));
		res.assign(used.begin(), used.end());
	}
	sort(res.begin(), res.end());
	return res;
}

static void output(ll n, ll m, ll x, vector<pair<ll, ll>> st, bool shuf) {
	sort(st.begin(), st.end());
	if (shuf) shuffle(st.begin(), st.end());
	printf("%lld %lld %lld\n", n, m, x);
	for (int i = 0; i < (int)st.size(); i++) printf("%lld%c", st[i].first, i + 1 == (int)st.size() ? '\n' : ' ');
	for (int i = 0; i < (int)st.size(); i++) printf("%lld%c", st[i].second, i + 1 == (int)st.size() ? '\n' : ' ');
}

int main(int argc, char* argv[]) {
	registerGen(argc, argv, 1);
	string mode = argv[1];

	if (mode == "rnd") {
		int n = atoi(argv[2]);
		ll m = atoll(argv[3]);
		int xmode = atoi(argv[4]), amode = atoi(argv[5]), pmode = atoi(argv[6]), tmode = atoi(argv[7]);
		ll tmax = atoll(argv[8]);
		int shuf = atoi(argv[9]);

		ll a, x;
		if (xmode == 1) {
			ll amax = m - n;
			if (amax < 2) quitf(_fail, "no room for unreachable test");
			if (amode == 0) a = 2;
			else if (amode == 1) a = rnd.next(2LL, amax);
			else a = amax;
			x = rnd.next(1LL, min(a - 1, XMAX));
		} else {
			ll amax = min(XMAX, m - n);
			if (amax < 1) quitf(_fail, "no room for stations");
			if (amode == 0) a = 1;
			else if (amode == 1) a = rnd.next(1LL, amax);
			else a = amax - rnd.next(0LL, min(3LL, amax - 1));
			ll xtop = min(XMAX, m);
			if (xmode == 0) x = a;
			else if (xmode == 2) x = rnd.next(a, xtop);
			else if (xmode == 3) x = xtop;
			else x = min(a + (ll)rnd.next(0, 5), xtop);
		}

		// 其餘 n-1 家店的位置，落在 [a+1, m-1]
		int c = n - 1;
		ll lo = a + 1, hi = m - 1;
		if (hi - lo + 1 < c) quitf(_fail, "not enough positions");
		vector<ll> pos;
		pos.push_back(a);
		vector<ll> rest;
		if (pmode == 0) {
			rest = distinct_uniform(lo, hi, c);
		} else if (pmode == 1) {
			for (int i = 0; i < c; i++) rest.push_back(lo + i);
		} else if (pmode == 2) {
			for (int i = 0; i < c; i++) rest.push_back(hi - c + 1 + i);
		} else if (pmode == 3) {
			if (c == 1) rest.push_back((lo + hi) / 2);
			else for (int i = 0; i < c; i++) rest.push_back(lo + (ll)((__int128)i * (hi - lo) / (c - 1)));
		} else {
			int h = c / 2;
			for (int i = 0; i < h; i++) rest.push_back(lo + i);
			for (int i = 0; i < c - h; i++) rest.push_back(hi - (c - h) + 1 + i);
		}
		for (size_t i = 0; i < rest.size(); i++) pos.push_back(rest[i]);
		sort(pos.begin(), pos.end());

		// t
		vector<ll> t(n);
		for (int i = 0; i < n; i++) t[i] = rnd.next(1LL, tmax);
		if (tmode == 1) {
			for (int i = 0; i < n; i++) t[i] = tmax;
		} else if (tmode == 2) {
			sort(t.begin(), t.end());
		} else if (tmode == 3) {
			sort(t.begin(), t.end());
			reverse(t.begin(), t.end());
		} else if (tmode == 4 || tmode == 6) {
			sort(t.begin(), t.end());
			vector<ll> u(n);
			int l = 0, r = n - 1;
			for (int i = 0; i < n; i++) {
				// 交錯地從小到大分配給左右兩端：山谷 = 兩端大、中間小
				if (i % 2 == 0) u[l++] = t[n - 1 - i];
				else u[r--] = t[n - 1 - i];
			}
			// u 目前是「兩端大、中間小」(山谷)
			if (tmode == 6) {
				for (int i = 0; i < n; i++) u[i] = t[0] + t[n - 1] - u[i];  // 反轉成山峰
			}
			t = u;
		} else if (tmode == 5) {
			ll hi_t = max(1LL, min(tmax, tmax / 2 + 1));
			for (int i = 1; i < n; i++) t[i] = rnd.next(1LL, hi_t);
			t[0] = 1;
		}

		vector<pair<ll, ll>> st;
		for (int i = 0; i < n; i++) st.push_back(make_pair(pos[i], t[i]));
		output(n, m, x, st, shuf);
	} else if (mode == "exact") {
		int n = atoi(argv[2]);
		ll a = atoll(argv[3]), t1 = atoll(argv[4]), q = atoll(argv[5]);
		int eq = atoi(argv[6]);
		ll m = a + t1 * q;
		if (m > MMAX || a > XMAX) quitf(_fail, "out of range");
		vector<ll> rest = distinct_uniform(a + 1, m - 1, n - 1);
		vector<pair<ll, ll>> st;
		st.push_back(make_pair(a, t1));
		for (size_t i = 0; i < rest.size(); i++) st.push_back(make_pair(rest[i], eq ? t1 : rnd.next(1LL, t1)));
		output(n, m, a, st, true);
	} else {
		quitf(_fail, "unknown mode");
	}
	return 0;
}
