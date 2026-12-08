#include "topsort.h"
#include <bits/stdc++.h>
using namespace std;
// correct but slow: never start at a vertex with a unique predecessor p (D(v) is inside D(p));
// starts in index order -> quadratic on chains of diamonds
int longest_sequence(int N,int M,vector<int> U,vector<int> V){
	vector<vector<int>> g(N);vector<int> in(N,0);
	for(int i=0;i<M;i++)g[U[i]].push_back(V[i]),in[V[i]]++;
	vector<int> q;for(int v=0;v<N;v++)if(!in[v])q.push_back(v);
	for(size_t h=0;h<q.size();h++)for(int w:g[q[h]])if(!--in[w])q.push_back(w);
	int r0=q.size();if(r0==N)return N;
	vector<int> up(N,-1),nd(N,0);// up: unique pred, nd: #distinct preds (self-loop -> 2)
	for(int i=0;i<M;i++){int u=U[i],v=V[i];if(!in[u]||!in[v])continue;
		if(u==v)nd[v]=2;else if(nd[v]==0)nd[v]=1,up[v]=u;else if(up[v]!=u)nd[v]=2;}
	vector<int> stamp(N,-1),c(N);vector<char> cov(N,0);int best=0,run=0;
	auto go=[&](int s){run++;q.assign(1,s);stamp[s]=run;c[s]=-1;
		for(size_t h=0;h<q.size();h++){int u=q[h];cov[u]=1;for(int w:g[u]){if(stamp[w]!=run)stamp[w]=run,c[w]=in[w];if(--c[w]==0)q.push_back(w);}}
		best=max(best,(int)q.size());};
	for(int v=0;v<N;v++)if(in[v]&&nd[v]==2&&!cov[v])go(v);
	vector<int> seen(N,-1);
	for(int v=0;v<N;v++)if(in[v]&&!cov[v]){int x=v;while(seen[x]!=v)seen[x]=v,x=up[x];go(x);}
	return r0+best;
}
