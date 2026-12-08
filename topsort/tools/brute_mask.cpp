#include <bits/stdc++.h>
using namespace std;
int main(){int n,m;cin>>n>>m;vector<int> pm(n,0);for(int i=0;i<m;i++){int u,v;cin>>u>>v;pm[v]|=1<<u;}
 vector<char> r(1<<n,0);int best=0;for(int s=0;s<n;s++)r[1<<s]=1;
 for(int S=1;S<(1<<n);S++)if(r[S]){best=max(best,__builtin_popcount(S));for(int v=0;v<n;v++)if(!(S>>v&1)&&(pm[v]&~S)==0)r[S|1<<v]=1;}
 cout<<best<<endl;}
