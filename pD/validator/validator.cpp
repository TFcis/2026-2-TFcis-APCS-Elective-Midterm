#include "testlib.h"
#include <string>
using namespace std;

const int MAXN = 100000;
const int MAXK = 100;

int main(int argc, char* argv[]) {
	registerValidation(argc, argv);

	// 子任務名稱由 command-line 傳入；未知名稱（例如 samples）視為無額外限制
	string sub = "full";
	for (int i = 1; i < argc; i++) {
		string s = argv[i];
		if (s == "k2n100" || s == "k8" || s == "novoid" || s == "n1000" || s == "full")
			sub = s;
	}

	int n = inf.readInt(1, MAXN, "n");
	inf.readSpace();
	int k = inf.readInt(2, MAXK, "k");
	inf.readEoln();

	int zeros = 0;
	for (int i = 0; i < n; i++) {
		int a = inf.readInt(0, k, "A_i");
		if (a == 0) zeros++;
		if (i + 1 < n)
			inf.readSpace();
		else
			inf.readEoln();
	}
	inf.readEof();

	if (sub == "k2n100") {
		ensuref(k == 2, "subtask k2n100: k must be 2, but k = %d", k);
		ensuref(n <= 100, "subtask k2n100: n must be <= 100, but n = %d", n);
	} else if (sub == "k8") {
		ensuref(k <= 8, "subtask k8: k must be <= 8, but k = %d", k);
	} else if (sub == "novoid") {
		ensuref(zeros == 0, "subtask novoid: no A_i may be 0, but %d of them are", zeros);
	} else if (sub == "n1000") {
		ensuref(n <= 1000, "subtask n1000: n must be <= 1000, but n = %d", n);
	}

	return 0;
}
