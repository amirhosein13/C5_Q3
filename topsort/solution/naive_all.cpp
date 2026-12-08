#include "topsort.h"
#include <bits/stdc++.h>
using namespace std;
// try every first element, then Kahn: O(N(N+M))
int longest_sequence(int N,int M,vector<int> U,vector<int> V){
	vector<vector<int>> g(N);vector<int> in(N,0);
	for(int i=0;i<M;i++)g[U[i]].push_back(V[i]),in[V[i]]++;
	int best=0;
	for(int s=0;s<N;s++){
		vector<int> c=in;vector<char> u(N,0);vector<int> q={s};u[s]=1;
		for(int v=0;v<N;v++)if(!c[v]&&!u[v])q.push_back(v),u[v]=1;
		for(size_t h=0;h<q.size();h++)for(int w:g[q[h]])if(!--c[w]&&!u[w])q.push_back(w),u[w]=1;
		best=max(best,(int)q.size());
	}
	return best;
}
