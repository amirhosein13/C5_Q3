#include "testlib.h"
#include <bits/stdc++.h>
using namespace std;
// usage: gen <kind> key=value ...   (every argument also feeds the seed)
map<string,string> P;
long long A(const string&k,long long d){return P.count(k)?atoll(P[k].c_str()):d;}
int n;vector<pair<int,int>> E;
void add(int u,int v){E.push_back({u,v});}

void gen_rand(){ // random edges
	int m=A("m",n),lp=A("loop",0),mp=A("multi",0);
	while((int)E.size()<m){
		if(!E.empty()&&rnd.next(100)<mp){auto e=E[rnd.next((int)E.size())];add(e.first,e.second);continue;}
		int u=rnd.next(n);int v=rnd.next(100)<lp?u:rnd.next(n);add(u,v);}
}
void gen_dom(){ // rich structure: R0 prefix + components grown with local predecessors (+ optional back edges)
	int src=A("src",n/10),roots=max(1LL,A("roots",3)),k=A("k",3),w=A("w",5),back=A("back",0),extra=A("extra",0),cyc=A("cyc",0),mp=A("multi",0);
	int far=A("far",10),lpp=A("loopp",0);
	for(int v=1;v<src;v++){int c=rnd.next(0,2);for(int j=0;j<c;j++)add(rnd.next(v),v);}
	vector<int> rootOf(n,-1);
	for(int v=src;v<n;v++){
		if(v<src+roots){ if(cyc&&v+1<n&&rnd.next(2)){add(v,v+1);add(v+1,v);rootOf[v]=rootOf[v+1]=v;v++;} else add(v,v),rootOf[v]=v; continue;}
		int c=rnd.next(1,k);int lo=src;
		for(int j=0;j<c;j++){int u;
			if(rnd.next(100)<far)u=rnd.next(lo,v-1);else u=max(lo,v-1-rnd.next(w));
			add(u,v);if(rnd.next(100)<mp)add(u,v);}
		if(src>0&&rnd.next(4)==0)add(rnd.next(src),v);
		if(rnd.next(100)<lpp)add(v,v);
	}
	for(int i=0;i<back;i++){int a=rnd.next(src,n-1),b=rnd.next(src,n-1);if(a<b)swap(a,b);add(a,b);}
	for(int i=0;i<extra;i++)add(rnd.next(n),rnd.next(n));
}
void gen_func(){ // out-degree <= 1
	int L=A("big",0),cycles=A("cycles",3),loops=A("loops",0),nonep=A("none",5);
	vector<int> to(n,-1);int cur=0;
	auto mkcyc=[&](int len){len=min(len,n-cur);if(len<=0)return;for(int i=0;i<len;i++)to[cur+i]=cur+(i+1)%len;cur+=len;};
	mkcyc(L);
	for(int i=0;i<cycles&&cur<n;i++)mkcyc(rnd.next(1,max(1,(int)A("clen",10))));
	for(int i=0;i<loops&&cur<n;i++)mkcyc(1);
	int base=cur;
	for(int v=cur;v<n;v++){if(rnd.next(100)<nonep||v==0)continue;int lo=A("deep",0)?max(0,v-3):0;to[v]=rnd.next(lo,v-1);}
	(void)base;
	for(int v=0;v<n;v++)if(to[v]>=0)add(v,to[v]);
}
void gen_inforest(){ // in-degree <= 1
	int L=A("big",0),cycles=A("cycles",3),loops=A("loops",0),srcs=A("srcs",3),deep=A("deep",0);
	int cur=0;
	auto mkcyc=[&](int len){len=min(len,n-cur);if(len<=0)return;for(int i=0;i<len;i++)add(cur+i,cur+(i+1)%len);cur+=len;};
	mkcyc(L);
	for(int i=0;i<cycles&&cur<n;i++)mkcyc(rnd.next(1,max(1,(int)A("clen",10))));
	for(int i=0;i<loops&&cur<n;i++)mkcyc(1);
	cur+=min(srcs,n-cur);
	for(int v=max(cur,1);v<n;v++){int p=deep?max(0,v-1-rnd.next(deep)):rnd.next(v);add(p,v);}
}
void gen_diamond(){ // c0 (loop or 2-cycle) ; c_i <- c_{i-1}, a_i ; a_i <- c_{i-1}
	int noise=A("noise",0),cyc=A("cyc",0);int len=n-noise;
	int c=0;if(cyc){add(0,1);add(1,0);c=1;}else add(0,0);
	int v=c+1;
	while(v+1<len){int a=v,nc=v+1;add(c,a);add(c,nc);add(a,nc);c=nc;v+=2;}
	for(;v<n;v++)add(v,v);
}
void gen_path(){ // loop root -> long path (+ loops)
	int noise=A("noise",0);int len=n-noise;add(0,0);
	for(int v=1;v<len;v++)add(v-1,v);
	for(int v=len;v<n;v++)add(v,v);
}
void gen_star(){ // loop root -> k leaves ; everything else self-loops
	int k=A("k",n/2);add(0,0);for(int v=1;v<=k&&v<n;v++)add(0,v);for(int v=k+1;v<n;v++)add(v,v);
}
void gen_cycloops(){ // one cycle of length L ; rest self-loops
	int L=A("big",100);for(int i=0;i<L;i++)add(i,(i+1)%L);for(int v=L;v<n;v++)add(v,v);
}
int main(int argc,char*argv[]){
	registerGen(argc,argv,1);
	string kind=argv[1];
	for(int i=2;i<argc;i++){string s=argv[i];size_t p=s.find('=');if(p!=string::npos)P[s.substr(0,p)]=s.substr(p+1);}
	n=A("n",10);
	if(kind=="rand")gen_rand();else if(kind=="dom")gen_dom();else if(kind=="func")gen_func();
	else if(kind=="inforest")gen_inforest();else if(kind=="diamond")gen_diamond();else if(kind=="path")gen_path();
	else if(kind=="star")gen_star();else if(kind=="cycloops")gen_cycloops();
	else quitf(_fail,"unknown kind");
	// relabel: perm=rand (default), perm=rev (creation order reversed: deepest vertex gets the smallest label), perm=id
	string pm=P.count("perm")?P["perm"]:"rand";
	vector<int> lab(n);iota(lab.begin(),lab.end(),0);
	if(pm=="rand")shuffle(lab.begin(),lab.end());else if(pm=="rev")reverse(lab.begin(),lab.end());
	for(auto&e:E)e.first=lab[e.first],e.second=lab[e.second];
	if(A("srclast",0)){ // move a source with maximum out-degree to label n-1
		vector<int> in(n,0),out(n,0);for(auto&e:E)in[e.second]++,out[e.first]++;
		int b=-1;for(int v=0;v<n;v++)if(!in[v]&&(b<0||out[v]>out[b]))b=v;
		if(b>=0)for(auto&e:E){for(int*x:{&e.first,&e.second}){if(*x==b)*x=n-1;else if(*x==n-1)*x=b;}}
	}
	if(A("shuf",1))shuffle(E.begin(),E.end());
	ensuref((int)E.size()<=300000,"too many edges: %d",(int)E.size());
	printf("%d %d\n",n,(int)E.size());
	for(auto&e:E)printf("%d %d\n",e.first,e.second);
}
