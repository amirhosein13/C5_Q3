#include "topsort.h"
#include <bits/stdc++.h>
using namespace std;
// WRONG heuristic: after R0, try all starts if few, otherwise only 10 random starts
int longest_sequence(int N,int M,vector<int> U,vector<int> V){
	vector<vector<int>> g(N);vector<int> in(N,0);
	for(int i=0;i<M;i++)g[U[i]].push_back(V[i]),in[V[i]]++;
	vector<int> q;for(int v=0;v<N;v++)if(!in[v])q.push_back(v);
	for(size_t h=0;h<q.size();h++)for(int w:g[q[h]])if(!--in[w])q.push_back(w);
	int r0=q.size();if(r0==N)return N;
	vector<int> cand;for(int v=0;v<N;v++)if(in[v])cand.push_back(v);
	mt19937 rng(12345);
	if(cand.size()>10){shuffle(cand.begin(),cand.end(),rng);cand.resize(10);}
	vector<int> stamp(N,-1),c(N);int best=0,run=0;
	for(int s:cand){run++;q.assign(1,s);stamp[s]=run;c[s]=-1;
		for(size_t h=0;h<q.size();h++)for(int w:g[q[h]]){if(stamp[w]!=run)stamp[w]=run,c[w]=in[w];if(--c[w]==0)q.push_back(w);}
		best=max(best,(int)q.size());}
	return r0+best;
}
