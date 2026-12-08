#include "topsort.h"
#include <bits/stdc++.h>
using namespace std;
// subtask 5: graph minus loops is a DAG -> dominator tree by LCA in topological order
int longest_sequence(int N,int M,vector<int> U,vector<int> V){
	vector<vector<int>> g(N),pr(N);vector<int> in(N,0);vector<char> loop(N,0);
	for(int i=0;i<M;i++)g[U[i]].push_back(V[i]),in[V[i]]++;
	vector<int> q;for(int v=0;v<N;v++)if(!in[v])q.push_back(v);
	for(size_t h=0;h<q.size();h++)for(int w:g[q[h]])if(!--in[w])q.push_back(w);
	int r0=q.size();if(r0==N)return N;
	vector<int> d(N,0);
	for(int i=0;i<M;i++)if(in[U[i]]&&in[V[i]]){if(U[i]==V[i])loop[U[i]]=1;else pr[V[i]].push_back(U[i]),d[V[i]]++;}
	const int L=19;vector<vector<int>> up(L,vector<int>(N+1,N));vector<int> dep(N+1,0),tp;
	q.clear();for(int v=0;v<N;v++)if(in[v]&&!d[v])q.push_back(v);
	auto lca=[&](int a,int b){if(dep[a]<dep[b])swap(a,b);for(int k=L-1;k>=0;k--)if(dep[a]-(1<<k)>=dep[b])a=up[k][a];
		if(a==b)return a;for(int k=L-1;k>=0;k--)if(up[k][a]!=up[k][b])a=up[k][a],b=up[k][b];return up[0][a];};
	for(size_t h=0;h<q.size();h++){int v=q[h];tp.push_back(v);
		int p=N;if(!loop[v]){p=-1;for(int u:pr[v])p=p<0?u:lca(p,u);if(p<0)p=N;}
		up[0][v]=p;dep[v]=dep[p]+1;for(int k=1;k<L;k++)up[k][v]=up[k-1][up[k-1][v]];
		for(int w:g[v])if(in[w]&&w!=v&&!--d[w])q.push_back(w);}
	vector<int> sz(N+1,1);int best=0;
	for(int i=tp.size()-1;i>=0;i--){int v=tp[i];if(up[0][v]==N)best=max(best,sz[v]);else sz[up[0][v]]+=sz[v];}
	return r0+best;
}
