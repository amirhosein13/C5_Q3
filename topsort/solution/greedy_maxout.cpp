#include "topsort.h"
#include <bits/stdc++.h>
using namespace std;
// WRONG greedy: after R0, start only from the remaining vertex with the largest out-degree
int longest_sequence(int N,int M,vector<int> U,vector<int> V){
	vector<vector<int>> g(N);vector<int> in(N,0);
	for(int i=0;i<M;i++)g[U[i]].push_back(V[i]),in[V[i]]++;
	vector<int> q;for(int v=0;v<N;v++)if(!in[v])q.push_back(v);
	for(size_t h=0;h<q.size();h++)for(int w:g[q[h]])if(!--in[w])q.push_back(w);
	int r0=q.size();if(r0==N)return N;
	int s=-1;for(int v=0;v<N;v++)if(in[v]&&(s<0||g[v].size()>g[s].size()))s=v;
	vector<int> c=in;q.assign(1,s);c[s]=-1;
	for(size_t h=0;h<q.size();h++)for(int w:g[q[h]])if(--c[w]==0)q.push_back(w);
	return r0+q.size();
}
