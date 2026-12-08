#include "topsort.h"
#include <bits/stdc++.h>
using namespace std;
// 1) R0 = vertices that can always be appended (Kahn from the sources).
// 2) on the rest, D(s) = Kahn closure started at s; these sets are laminar (nested or disjoint).
//    start from candidates (SCC-topological order, random inside an SCC), skip covered ones
//    -> a dominating start always comes first unless it is in the same SCC; expected O((N+M) log N), usually linear.
//    a vertex whose only predecessor is p (p != v) is never a better start than p, so it is skipped;
//    leftovers (pure cycles of such vertices) are handled by walking up to the cycle.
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
	vector<int> up(N,-1),nd(N,0);
	for(int i=0;i<M;i++){int u=U[i],v=V[i];if(!in[u]||!in[v])continue;
		if(u==v)nd[v]=2;else if(!nd[v])nd[v]=1,up[v]=u;else if(up[v]!=u)nd[v]=2;}
	// order: SCCs of the rest in topological order (Kosaraju), random inside an SCC
	vector<int> rs(N+1,0),rt(M);
	for(int i=0;i<M;i++)rs[V[i]+1]++;
	for(int i=0;i<N;i++)rs[i+1]+=rs[i];
	{vector<int> p(rs.begin(),rs.end()-1);for(int i=0;i<M;i++)rt[p[V[i]]++]=U[i];}
	vector<int> fin,it(N),comp(N,-1);vector<char> vis(N,0);fin.reserve(N);
	for(int s=0;s<N;s++)if(in[s]&&!vis[s]){
		vector<int> stk={s};vis[s]=1;it[s]=st[s];
		while(!stk.empty()){int u=stk.back();
			if(it[u]<st[u+1]){int w=to[it[u]++];if(in[w]&&!vis[w])vis[w]=1,it[w]=st[w],stk.push_back(w);}
			else fin.push_back(u),stk.pop_back();}
	}
	int nc=0;
	for(int i=fin.size()-1;i>=0;i--)if(comp[fin[i]]<0){
		vector<int> stk={fin[i]};comp[fin[i]]=nc;
		while(!stk.empty()){int u=stk.back();stk.pop_back();
			for(int e=rs[u];e<rs[u+1];e++){int w=rt[e];if(in[w]&&comp[w]<0)comp[w]=nc,stk.push_back(w);}}
		nc++;
	}
	mt19937 rng(chrono::steady_clock::now().time_since_epoch().count());
	vector<pair<long long,int>> key;
	for(int v=0;v<N;v++)if(in[v]&&nd[v]==2)key.push_back({(long long)comp[v]<<32|(rng()>>1),v});
	sort(key.begin(),key.end());
	vector<int> ord;for(auto&k:key)ord.push_back(k.second);
	vector<int> stamp(N,-1),c(N);vector<char> cov(N,0);
	int best=0,run=0;
	auto go=[&](int s){
		run++;q.clear();q.push_back(s);stamp[s]=run;c[s]=-1;
		for(size_t h=0;h<q.size();h++){
			int u=q[h];cov[u]=1;
			for(int e=st[u];e<st[u+1];e++){int w=to[e];
				if(stamp[w]!=run)stamp[w]=run,c[w]=in[w];
				if(--c[w]==0)q.push_back(w);}
		}
		best=max(best,(int)q.size());
	};
	for(int s:ord)if(!cov[s])go(s);
	for(int v=0;v<N;v++)if(in[v]&&!cov[v]){int x=v;while(stamp[x]!=-2-v)stamp[x]=-2-v,x=up[x];go(x);}
	return r0+best;
}
