#include "testlib.h"
#include <string>
using namespace std;

const int MAXN = 100000;
const int MAXV = 500;

// 子任務 mid（第 7 個）的 s 上限
const int MID_S = 200;
// 子任務 nobrake（第 4 個）的 b 上限
const int NOBRAKE_B = 200;

int main(int argc, char* argv[]) {
	registerValidation(argc, argv);

	// testlib 已吃掉自己的參數，剩下 argv[1] 為子任務名稱（沒有則視為 full）
	string sub = argc >= 2 ? argv[1] : "full";

	int n = inf.readInt(1, MAXN, "n");
	inf.readSpace();
	int s = inf.readInt(1, MAXV, "s");
	inf.readEoln();
	int a = inf.readInt(1, MAXV, "a");
	inf.readSpace();
	int b = inf.readInt(1, MAXV, "b");
	inf.readEoln();
	inf.readEof();

	if (sub == "s1") {
		ensuref(s == 1, "s1: s must be 1, got %d", s);
	} else if (sub == "s2") {
		ensuref(s == 2 && a == 2 && b == 2, "s2: s=a=b=2 required");
	} else if (sub == "s5") {
		ensuref(s == a && a == b && s <= 5, "s5: s=a=b<=5 required");
	} else if (sub == "nobrake") {
		ensuref(n <= 1000, "nobrake: n<=1000 required, got %d", n);
		ensuref(s <= b, "nobrake: s<=b required, got s=%d b=%d", s, b);
		ensuref(b <= NOBRAKE_B, "nobrake: b<=%d required, got %d", NOBRAKE_B, b);
	} else if (sub == "n8") {
		ensuref(n <= 8, "n8: n<=8 required, got %d", n);
	} else if (sub == "s10") {
		ensuref(s <= 10, "s10: s<=10 required, got %d", s);
	} else if (sub == "mid") {
		ensuref(s <= MID_S, "mid: s<=%d required, got %d", MID_S, s);
	}
	// samples / full: 無額外限制

	return 0;
}
