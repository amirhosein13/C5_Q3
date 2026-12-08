#include "topsort.h"
#include <bits/stdc++.h>
using namespace std;
// WRONG: forced part R0 plus only the free first element (forgets propagation after it)
int longest_sequence(int N,int M,vector<int> U,vector<int> V){
	vector<vector<int>> g(N);vector<int> in(N,0);
	for(int i=0;i<M;i++)g[U[i]].push_back(V[i]),in[V[i]]++;
	vector<int> q;for(int v=0;v<N;v++)if(!in[v])q.push_back(v);
	for(size_t h=0;h<q.size();h++)for(int w:g[q[h]])if(!--in[w])q.push_back(w);
	return q.size()==(size_t)N?N:q.size()+1;
}
