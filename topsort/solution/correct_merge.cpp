#include "topsort.h"
#include <bits/stdc++.h>
using namespace std;
// deterministic: contract a super-node into its unique external predecessor (small-to-large sets)
int longest_sequence(int N,int M,vector<int> U,vector<int> V){
	vector<vector<int>> g(N);vector<int> in(N,0);
	for(int i=0;i<M;i++)g[U[i]].push_back(V[i]),in[V[i]]++;
	vector<int> q;for(int v=0;v<N;v++)if(!in[v])q.push_back(v);
	for(size_t h=0;h<q.size();h++)for(int w:g[q[h]])if(!--in[w])q.push_back(w);
	int r0=q.size();if(r0==N)return N;
	vector<set<int>> I(N),O(N);vector<char> self(N,0),alive(N,0);vector<int> sz(N,1);
	for(int i=0;i<M;i++){int u=U[i],v=V[i];if(!in[u]||!in[v])continue;
		if(u==v)self[v]=1;else I[v].insert(u),O[u].insert(v);}
	for(int v=0;v<N;v++)alive[v]=in[v]>0;
	vector<int> st;for(int v=0;v<N;v++)if(alive[v])st.push_back(v);
	while(!st.empty()){
		int x=st.back();st.pop_back();
		if(!alive[x]||self[x]||I[x].size()!=1)continue;
		int y=*I[x].begin();
		// merge x into y
		bool cyc=I[y].count(x);
		int S=y,T=x;
		if(I[x].size()+O[x].size()>I[y].size()+O[y].size())S=x,T=y;
		vector<int> touched;
		for(int w:O[T]){I[w].erase(T);I[w].insert(S);touched.push_back(w);}
		for(int w:I[T]){O[w].erase(T);O[w].insert(S);}
		for(int w:O[T])O[S].insert(w);
		if(T==y)for(int w:I[T])I[S].insert(w);
		else{} // I[x]={y}: in-set of merged node is I[y]
		if(S==x){I[S].clear();for(int w:I[y])I[S].insert(w);} 
		O[T].clear();I[T].clear();
		I[S].erase(S);I[S].erase(T);O[S].erase(S);O[S].erase(T);
		self[S]=self[y]||cyc;sz[S]=sz[x]+sz[y];alive[T]=0;
		for(int w:touched)if(alive[w])st.push_back(w);
		st.push_back(S);
	}
	int best=0;for(int v=0;v<N;v++)if(alive[v])best=max(best,sz[v]);
	return r0+best;
}
