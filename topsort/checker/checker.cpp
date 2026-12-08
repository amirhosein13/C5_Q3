#include "testlib.h"
using namespace std;
// The answer is a single integer and it is unique: compare it with the jury answer.
// (On CMS no checker is needed: the default whitespace-insensitive comparator is used.)
int main(int argc, char* argv[]) {
	registerChecker("topsort", argc, argv);
	int j = ans.readInt();
	int p = ouf.readInt();
	ouf.skipBlanks();
	if (!ouf.seekEof()) quitf(_wa, "extra output");
	if (j != p) quitf(_wa, "expected %d, found %d", j, p);
	quitf(_ok, "answer is %d", j);
}
