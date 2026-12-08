#include "topsort.h"
#include <bits/stdc++.h>
using namespace std;
// WRONG: after R0, start only from one vertex of every source SCC of the remaining graph
int longest_sequence(int N,int M,vector<int> U,vector<int> V){
	vector<vector<int>> g(N),r(N);vector<int> in(N,0);
	for(int i=0;i<M;i++)g[U[i]].push_back(V[i]),r[V[i]].push_back(U[i]),in[V[i]]++;
	vector<int> q;for(int v=0;v<N;v++)if(!in[v])q.push_back(v);
	for(size_t h=0;h<q.size();h++)for(int w:g[q[h]])if(!--in[w])q.push_back(w);
	int r0=q.size();if(r0==N)return N;
	vector<int> ord,it(N,0);vector<char> vis(N,0);
	for(int s=0;s<N;s++)if(in[s]&&!vis[s]){vector<int> st={s};vis[s]=1;
		while(!st.empty()){int u=st.back();
			if(it[u]<(int)g[u].size()){int w=g[u][it[u]++];if(in[w]&&!vis[w])vis[w]=1,st.push_back(w);}
			else ord.push_back(u),st.pop_back();}}
	vector<int> comp(N,-1),rep;
	for(int i=ord.size()-1;i>=0;i--)if(comp[ord[i]]<0){int id=rep.size();rep.push_back(ord[i]);
		vector<int> st={ord[i]};comp[ord[i]]=id;
		while(!st.empty()){int u=st.back();st.pop_back();for(int w:r[u])if(in[w]&&comp[w]<0)comp[w]=id,st.push_back(w);}}
	vector<char> src(rep.size(),1);
	for(int i=0;i<M;i++)if(in[U[i]]&&in[V[i]]&&comp[U[i]]!=comp[V[i]])src[comp[V[i]]]=0;
	vector<int> stamp(N,-1),c(N);int best=0,run=0;
	for(size_t k=0;k<rep.size();k++)if(src[k]){int s=rep[k];run++;q.assign(1,s);stamp[s]=run;c[s]=-1;
		for(size_t h=0;h<q.size();h++)for(int w:g[q[h]]){if(stamp[w]!=run)stamp[w]=run,c[w]=in[w];if(--c[w]==0)q.push_back(w);}
		best=max(best,(int)q.size());}
	return r0+best;
}
