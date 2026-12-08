#include "topsort.h"
#include <bits/stdc++.h>
using namespace std;
// exhaustive search over all valid sequences (subtask 1)
int n,best;vector<vector<int>> g;vector<int> need;vector<char> used;
void dfs(int len){
	best=max(best,len);
	for(int v=0;v<n;v++)if(!used[v]&&(len==0||need[v]==0)){
		used[v]=1;for(int w:g[v])need[w]--;
		dfs(len+1);
		used[v]=0;for(int w:g[v])need[w]++;
	}
}
int longest_sequence(int N,int M,vector<int> U,vector<int> V){
	n=N;g.assign(N,{});need.assign(N,0);used.assign(N,0);
	for(int i=0;i<M;i++)g[U[i]].push_back(V[i]),need[V[i]]++;
	best=0;dfs(0);return best;
}
