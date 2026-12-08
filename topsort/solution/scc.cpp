#include "topsort.h"
#include <bits/stdc++.h>
using namespace std;
// R0 + largest strongly connected component of the rest (subtask 2)
int longest_sequence(int N,int M,vector<int> U,vector<int> V){
	vector<vector<int>> g(N),r(N);vector<int> in(N,0);
	for(int i=0;i<M;i++)g[U[i]].push_back(V[i]),r[V[i]].push_back(U[i]),in[V[i]]++;
	vector<int> q;for(int v=0;v<N;v++)if(!in[v])q.push_back(v);
	for(size_t h=0;h<q.size();h++)for(int w:g[q[h]])if(!--in[w])q.push_back(w);
	// Kosaraju, iterative
	vector<int> ord,it(N,0);vector<char> vis(N,0);
	for(int s=0;s<N;s++)if(in[s]&&!vis[s]){
		vector<int> st={s};vis[s]=1;
		while(!st.empty()){int u=st.back();
			if(it[u]<(int)g[u].size()){int w=g[u][it[u]++];if(in[w]&&!vis[w])vis[w]=1,st.push_back(w);}
			else ord.push_back(u),st.pop_back();}
	}
	vector<int> comp(N,-1);int best=0;
	for(int i=ord.size()-1;i>=0;i--)if(comp[ord[i]]<0){
		int c=0;vector<int> st={ord[i]};comp[ord[i]]=i;
		while(!st.empty()){int u=st.back();st.pop_back();c++;
			for(int w:r[u])if(in[w]&&comp[w]<0)comp[w]=i,st.push_back(w);}
		best=max(best,c);
	}
	return q.size()+best;
}
