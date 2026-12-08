#include "topsort.h"
#include <bits/stdc++.h>
using namespace std;
// plain version of the model (random order only, no unique-predecessor pruning)
// remove the forced part R0 (Kahn), then D(s) sets are laminar:
// start Kahn from vertices in random order, skipping covered ones. expected O((N+M) log N)
int longest_sequence(int N,int M,vector<int> U,vector<int> V){
	vector<int> st(N+1,0),to(M),in(N,0);
	for(int i=0;i<M;i++)st[U[i]+1]++,in[V[i]]++;
	for(int i=0;i<N;i++)st[i+1]+=st[i];
	{vector<int> p(st.begin(),st.end()-1);for(int i=0;i<M;i++)to[p[U[i]]++]=V[i];}
	vector<int> q;q.reserve(N);
	for(int v=0;v<N;v++)if(!in[v])q.push_back(v);
	for(size_t h=0;h<q.size();h++){int u=q[h];for(int e=st[u];e<st[u+1];e++)if(!--in[to[e]])q.push_back(to[e]);}
	int r0=q.size();
	if(r0==N)return N;
	vector<int> ord;for(int v=0;v<N;v++)if(in[v])ord.push_back(v);
	shuffle(ord.begin(),ord.end(),mt19937(chrono::steady_clock::now().time_since_epoch().count()));
	vector<int> stamp(N,-1),c(N);vector<char> cov(N,0);
	int best=0,run=0;
	for(int s:ord){
		if(cov[s])continue;
		run++;q.clear();q.push_back(s);stamp[s]=run;c[s]=-1;
		for(size_t h=0;h<q.size();h++){
			int u=q[h];cov[u]=1;
			for(int e=st[u];e<st[u+1];e++){int w=to[e];
				if(stamp[w]!=run)stamp[w]=run,c[w]=in[w];
				if(--c[w]==0)q.push_back(w);}
		}
		best=max(best,(int)q.size());
	}
	return r0+best;
}
