// Exact mu(N) for Erdos #1200: least sum 1/p over prime sets P (p<=N) with residues covering [1,N].
#include <bits/stdc++.h>
using namespace std;
typedef unsigned __int128 u128;
const int W=2; // N<=127
struct BS{uint64_t w[W];};
static inline int pc(const BS&a){int s=0;for(int i=0;i<W;i++)s+=__builtin_popcountll(a.w[i]);return s;}
static inline BS andn(const BS&a,const BS&b){BS r;for(int i=0;i<W;i++)r.w[i]=a.w[i]&~b.w[i];return r;}
static inline int pcand(const BS&a,const BS&b){int s=0;for(int i=0;i<W;i++)s+=__builtin_popcountll(a.w[i]&b.w[i]);return s;}
static inline bool empty(const BS&a){for(int i=0;i<W;i++)if(a.w[i])return false;return true;}
static inline int lowbit(const BS&a){for(int i=0;i<W;i++)if(a.w[i])return i*64+__builtin_ctzll(a.w[i]);return -1;}
int N; vector<int> pr; vector<vector<BS>> M; // M[i][r]: positions x in [1,N] (bit x-1) with x%p==r
long long nodes;
int sel[64]; int ns; int res[64]; bool used[64];
uint64_t forb[64][2];
int MCV=1;
static inline bool isforb(int t,int r){return (forb[t][r>>6]>>(r&63))&1;}
bool rec(const BS&U,int left){
  nodes++;
  if(empty(U)) return true;
  if(left==0) return false;
  int u=pc(U);
  int cap=0; int bestc[64];
  for(int t=0;t<ns;t++) if(!used[t]){int i=sel[t],p=pr[i],m=0; for(int r=0;r<p;r++){ if(isforb(t,r)) continue; int c=pcand(U,M[i][r]); if(c>m)m=c;} bestc[t]=m; cap+=m;}
  if(cap<u) return false;
  int x;
  if(MCV){
    int bestn=1<<30; x=-1;
    for(int wd=0;wd<W;wd++){uint64_t m=U.w[wd]; while(m){int b=__builtin_ctzll(m); m&=m-1; int y=wd*64+b+1; int cnt=0;
      for(int t=0;t<ns;t++) if(!used[t]){int i=sel[t]; int r=y%pr[i]; if(isforb(t,r)) continue; int c=pcand(U,M[i][r]); if(cap-bestc[t]+c>=u) cnt++;}
      if(cnt<bestn){bestn=cnt;x=y; if(cnt==0) return false;} }}
  } else x=lowbit(U)+1;
  int ord[64],no=0; int cv[64];
  for(int t=0;t<ns;t++) if(!used[t]){int i=sel[t]; int r=x%pr[i]; if(isforb(t,r)) continue; cv[t]=pcand(U,M[i][r]); if(cap-bestc[t]+cv[t]>=u) ord[no++]=t;}
  sort(ord,ord+no,[&](int a,int b){return cv[a]>cv[b];});
  int done[64],nd=0;
  for(int k=0;k<no;k++){int t=ord[k],i=sel[t]; int r=x%pr[i];
    used[t]=1; res[t]=r;
    if(rec(andn(U,M[i][r]),left-1)) return true;
    used[t]=0;
    forb[t][r>>6]|=1ULL<<(r&63); done[nd++]=t;}
  for(int k=0;k<nd;k++){int t=done[k]; int r=x%pr[sel[t]]; forb[t][r>>6]&=~(1ULL<<(r&63));}
  return false;
}
BS full;
bool covers(const vector<int>&S, vector<int>*outres=nullptr){
  ns=S.size(); for(int t=0;t<ns;t++){sel[t]=S[t];used[t]=0;forb[t][0]=forb[t][1]=0;}
  long long s=0; for(int i:S) s+=(N+pr[i]-1)/pr[i]; if(s<N) return false;
  bool ok=rec(full,ns);
  if(ok&&outres){outres->assign(ns,-1); for(int t=0;t<ns;t++) (*outres)[t]=used[t]?res[t]:0;}
  return ok;
}
u128 D; vector<u128> wt;
string u128s(u128 v){if(!v)return "0";string s;while(v){s+=char('0'+v%10);v/=10;}reverse(s.begin(),s.end());return s;}
// enumerate maximal sets below c
u128 C; vector<u128> suf; vector<vector<int>> maxl; int K;
vector<int> cur;
void enumr(int idx,u128 cost,int lastex){
  if(cost>=C) return;
  u128 need = (lastex<0)?0: (C>wt[lastex]?C-wt[lastex]:0);
  if(cost+suf[idx]<need) return;
  if(idx==K){ maxl.push_back(cur); return; }
  cur.push_back(idx); enumr(idx+1,cost+wt[idx],lastex); cur.pop_back();
  enumr(idx+1,cost,idx);
}
int main(int argc,char**argv){
  int a=atoi(argv[1]),b=atoi(argv[2]); if(argc>3) MCV=atoi(argv[3]);
  vector<int> prev;
  int step=(argc>4)?atoi(argv[4]):1; for(N=a;N<=b;N+=step){
    auto T0=chrono::steady_clock::now();
    pr.clear(); for(int p=2;p<=N;p++){bool q=1;for(int d=2;d*d<=p;d++)if(p%d==0)q=0; if(q)pr.push_back(p);}
    K=pr.size(); D=1; for(int p:pr) D*=p; wt.assign(K,0); for(int i=0;i<K;i++) wt[i]=D/pr[i];
    suf.assign(K+1,0); for(int i=K-1;i>=0;i--) suf[i]=suf[i+1]+wt[i];
    M.assign(K,{}); for(int i=0;i<K;i++){int p=pr[i]; M[i].assign(p,BS{}); for(int x=1;x<=N;x++) M[i][x%p].w[(x-1)/64]|=1ULL<<((x-1)%64);}
    full=BS{}; for(int x=1;x<=N;x++) full.w[(x-1)/64]|=1ULL<<((x-1)%64);
    nodes=0;
    // heuristic upper bound: all primes minus subsets of up to 3 primes
    vector<int> all(K); iota(all.begin(),all.end(),0);
    u128 best=0; vector<int> bestS; bool have=false;
    auto tryS=[&](vector<int>S){u128 c=0; for(int i:S) c+=wt[i]; if(have&&c>=best) return; if(covers(S)){best=c;bestS=S;have=true;}};
    tryS(all);
    for(int i=0;i<K;i++){vector<int>S; for(int j:all) if(j!=i) S.push_back(j); tryS(S);}
    for(int i=0;i<K&&i<8;i++)for(int j=i+1;j<K;j++){vector<int>S; for(int k:all) if(k!=i&&k!=j) S.push_back(k); tryS(S);}
    if(!have){printf("N=%d mu=inf\n",N); fflush(stdout); continue;}
    long long nmax=0, ncount=0, nsearch=0;
    while(true){
      C=best; maxl.clear(); cur.clear(); enumr(0,0,-1); nmax=maxl.size();
      bool improved=false; ncount=0; nsearch=0;
      for(auto&S:maxl){ long long s=0; for(int i:S) s+=(N+pr[i]-1)/pr[i]; if(s<N){ncount++;continue;} nsearch++;
        if(covers(S)){ u128 c=0; for(int i:S) c+=wt[i]; best=c; bestS=S; improved=true; break; } }
      if(!improved) break;
    }
    vector<int> rs; covers(bestS,&rs);
    // verify cover directly
    vector<char> cov(N+1,0); for(size_t t=0;t<bestS.size();t++){int p=pr[bestS[t]]; for(int x=1;x<=N;x++) if(x%p==rs[t]) cov[x]=1;}
    bool ok=true; for(int x=1;x<=N;x++) if(!cov[x]) ok=false;
    double dt=chrono::duration<double>(chrono::steady_clock::now()-T0).count();
    long double dec=(long double)best/(long double)D;
    // reduce fraction
    u128 g=best, h=D; while(h){u128 t=g%h; g=h; h=t;}
    printf("N=%d mu=%.12Lf frac=%s/%s P=[",N,dec,u128s(best/g).c_str(),u128s(D/g).c_str());
    for(size_t t=0;t<bestS.size();t++) printf("%s%d",t?",":"",pr[bestS[t]]);
    printf("] a=["); for(size_t t=0;t<rs.size();t++) printf("%s%d",t?",":"",rs[t]);
    printf("] maximal=%lld bycount=%lld searched=%lld nodes=%lld ok=%d t=%.1fs\n",nmax,ncount,nsearch,nodes,ok,dt); fflush(stdout);
  }
}
