#include "topsort.h"
#include <bits/stdc++.h>
using namespace std;
// R0 + largest weakly connected component of the rest (subtasks 2,3)
vector<int> p;int F(int x){while(p[x]!=x)x=p[x]=p[p[x]];return x;}
int longest_sequence(int N,int M,vector<int> U,vector<int> V){
	vector<vector<int>> g(N);vector<int> in(N,0);
	for(int i=0;i<M;i++)g[U[i]].push_back(V[i]),in[V[i]]++;
	vector<int> q;for(int v=0;v<N;v++)if(!in[v])q.push_back(v);
	for(size_t h=0;h<q.size();h++)for(int w:g[q[h]])if(!--in[w])q.push_back(w);
	p.resize(N);iota(p.begin(),p.end(),0);
	for(int i=0;i<M;i++)if(in[U[i]]&&in[V[i]])p[F(U[i])]=F(V[i]);
	vector<int> cnt(N,0);int best=0;
	for(int v=0;v<N;v++)if(in[v])best=max(best,++cnt[F(v)]);
	return q.size()+best;
}
