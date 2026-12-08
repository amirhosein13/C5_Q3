#include "topsort.h"
#include <bits/stdc++.h>
using namespace std;
// WRONG: only uses "v has a unique predecessor p => v follows p"; misses vertices with several predecessors (diamonds)
vector<int> p;int F(int x){while(p[x]!=x)x=p[x]=p[p[x]];return x;}
int longest_sequence(int N,int M,vector<int> U,vector<int> V){
	vector<vector<int>> g(N);vector<int> in(N,0);
	for(int i=0;i<M;i++)g[U[i]].push_back(V[i]),in[V[i]]++;
	vector<int> q;for(int v=0;v<N;v++)if(!in[v])q.push_back(v);
	for(size_t h=0;h<q.size();h++)for(int w:g[q[h]])if(!--in[w])q.push_back(w);
	vector<int> up(N,-1),nd(N,0);
	for(int i=0;i<M;i++){int u=U[i],v=V[i];if(!in[u]||!in[v])continue;
		if(u==v)nd[v]=2;else if(nd[v]==0)nd[v]=1,up[v]=u;else if(up[v]!=u)nd[v]=2;}
	p.resize(N);iota(p.begin(),p.end(),0);
	for(int v=0;v<N;v++)if(in[v]&&nd[v]==1)p[F(v)]=F(up[v]);
	vector<int> c(N,0);int best=0;
	for(int v=0;v<N;v++)if(in[v])best=max(best,++c[F(v)]);
	return q.size()+best;
}
