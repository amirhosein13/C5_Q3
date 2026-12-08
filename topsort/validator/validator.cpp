#include "testlib.h"
#include <bits/stdc++.h>
using namespace std;
// usage: validator [--group <subtask-name>]  (input on stdin)
int main(int argc, char* argv[]) {
	registerValidation(argc, argv);
	string g;
	for (int i = 1; i + 1 < argc; i++) if (string(argv[i]) == "--group") g = argv[i + 1];
	int N = inf.readInt(2, 300000, "N"); inf.readSpace();
	int M = inf.readInt(0, 300000, "M"); inf.readEoln();
	vector<int> U(M), V(M), in(N, 0), out(N, 0);
	for (int i = 0; i < M; i++) {
		U[i] = inf.readInt(0, N - 1, "U_i"); inf.readSpace();
		V[i] = inf.readInt(0, N - 1, "V_i"); inf.readEoln();
		out[U[i]]++; in[V[i]]++;
	}
	inf.readEof();
	if (g == "samples" || g == "full" || g == "") return 0;
	if (g == "subtask1") ensuref(N <= 8, "N <= 8");
	else if (g == "subtask2") { for (int v = 0; v < N; v++) ensuref(out[v] <= 1, "vertex %d has out-degree %d", v, out[v]); }
	else if (g == "subtask3") { for (int v = 0; v < N; v++) ensuref(in[v] <= 1, "vertex %d has in-degree %d", v, in[v]); }
	else if (g == "subtask4") ensuref(N <= 3000 && M <= 3000, "N, M <= 3000");
	else if (g == "subtask5") {
		vector<vector<int>> adj(N); vector<int> d(N, 0);
		for (int i = 0; i < M; i++) if (U[i] != V[i]) adj[U[i]].push_back(V[i]), d[V[i]]++;
		vector<int> q; for (int v = 0; v < N; v++) if (!d[v]) q.push_back(v);
		for (size_t h = 0; h < q.size(); h++) for (int w : adj[q[h]]) if (!--d[w]) q.push_back(w);
		ensuref((int)q.size() == N, "graph without self-loops must be acyclic");
	}
	else if (g == "subtask6") {}
	else quitf(_fail, "unknown group '%s'", g.c_str());
	return 0;
}
