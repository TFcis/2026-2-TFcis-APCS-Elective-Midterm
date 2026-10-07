#include <bits/stdc++.h>
#include "testlib.h"
using namespace std;

// 用法（最後多餘的參數僅用於改變亂數種子）：
//   fixed n s a b                         直接輸出
//   rnd nlo nhi slo shi alo ahi blo bhi t  各參數在區間內均勻隨機
//   eq  nlo nhi slo shi t                  s = a = b，s 在 [slo, shi] 隨機
//   sb  nlo nhi slo shi alo ahi bmax t     s <= b：b 在 [s, bmax] 隨機
//   sbtight nlo nhi slo shi alo ahi bmax t s <= b：b 為 s 加 0~2（不超過 bmax）、a 在 [alo, ahi] 隨機
static void output(int n, int s, int a, int b) {
	printf("%d %d\n%d %d\n", n, s, a, b);
}

int main(int argc, char* argv[]) {
	registerGen(argc, argv, 1);

	string mode = argv[1];
	if (mode == "fixed") {
		output(atoi(argv[2]), atoi(argv[3]), atoi(argv[4]), atoi(argv[5]));
	} else if (mode == "rnd") {
		int nlo = atoi(argv[2]), nhi = atoi(argv[3]);
		int slo = atoi(argv[4]), shi = atoi(argv[5]);
		int alo = atoi(argv[6]), ahi = atoi(argv[7]);
		int blo = atoi(argv[8]), bhi = atoi(argv[9]);
		output(rnd.next(nlo, nhi), rnd.next(slo, shi), rnd.next(alo, ahi), rnd.next(blo, bhi));
	} else if (mode == "eq") {
		int nlo = atoi(argv[2]), nhi = atoi(argv[3]);
		int slo = atoi(argv[4]), shi = atoi(argv[5]);
		int s = rnd.next(slo, shi);
		output(rnd.next(nlo, nhi), s, s, s);
	} else if (mode == "sb") {
		int nlo = atoi(argv[2]), nhi = atoi(argv[3]);
		int slo = atoi(argv[4]), shi = atoi(argv[5]);
		int alo = atoi(argv[6]), ahi = atoi(argv[7]);
		int s = rnd.next(slo, shi);
		int bmax = atoi(argv[8]);
		output(rnd.next(nlo, nhi), s, rnd.next(alo, ahi), rnd.next(s, bmax));
	} else if (mode == "sbtight") {
		int nlo = atoi(argv[2]), nhi = atoi(argv[3]);
		int slo = atoi(argv[4]), shi = atoi(argv[5]);
		int s = rnd.next(slo, shi);
		int alo = atoi(argv[6]), ahi = atoi(argv[7]);
		int bmax = atoi(argv[8]);
		int b = min(bmax, s + rnd.next(0, 2));
		output(rnd.next(nlo, nhi), s, rnd.next(alo, ahi), b);
	} else {
		fprintf(stderr, "unknown mode %s\n", mode.c_str());
		return 1;
	}
	return 0;
}
