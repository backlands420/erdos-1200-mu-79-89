/* Independent covering test (Erdos #1200). Reads lines "N p1 p2 ... pk".
   Prints "N k COVER" or "N k NOCOVER". Method: residues of the two smallest primes are
   fixed by explicit loops; the rest by a search on the least uncovered integer (some
   unassigned prime must contain it); a class that has been fully explored at a node is
   barred in the later sibling branches. Prune: sum over unassigned primes of the best
   class count on the uncovered integers must reach the number of uncovered integers.
   Plain char arrays, no bit tricks. */
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
static int N,k,P[40],asg[40],bar[40][130];
static char cov[130]; static long long nodes;
static int classcount(int p,int r){int c=0; for(int x=(r==0?p:r);x<=N;x+=p) if(!cov[x]) c++; return c;}
static int dfs(int left){
  nodes++;
  int unc=0,x=0; for(int i=1;i<=N;i++) if(!cov[i]){unc++; if(!x)x=i;}
  if(!unc) return 1; if(!left) return 0;
  int cap=0; for(int j=0;j<k;j++) if(asg[j]<0){int m=0; for(int r=0;r<P[j];r++) if(!bar[j][r]){int c=classcount(P[j],r); if(c>m)m=c;} cap+=m;}
  if(cap<unc) return 0;
  int tried[40],nt=0,ok=0;
  for(int j=0;j<k&&!ok;j++) if(asg[j]<0){int r=x%P[j]; if(bar[j][r]) continue;
    char save[130]; memcpy(save,cov,sizeof cov);
    for(int y=(r==0?P[j]:r);y<=N;y+=P[j]) cov[y]=1;
    asg[j]=r; if(dfs(left-1)) ok=1; else {asg[j]=-1; memcpy(cov,save,sizeof cov); bar[j][r]=1; tried[nt++]=j;}}
  for(int t=0;t<nt;t++) bar[tried[t]][x%P[tried[t]]]=0;
  return ok;
}
int main(){char line[4096];
  while(fgets(line,sizeof line,stdin)){char*s=line; N=strtol(s,&s,10); k=0; int v; char*e;
    while((v=strtol(s,&e,10)),e!=s){P[k++]=v; s=e;}
    /* sort ascending */
    for(int i=0;i<k;i++)for(int j=i+1;j<k;j++) if(P[j]<P[i]){int t=P[i];P[i]=P[j];P[j]=t;}
    long long cnt=0; for(int i=0;i<k;i++) cnt+=(N+P[i]-1)/P[i];
    int found=0; nodes=0;
    if(cnt>=N && k>=2){
      for(int r0=0;r0<P[0]&&!found;r0++) for(int r1=0;r1<P[1]&&!found;r1++){
        memset(cov,0,sizeof cov); memset(bar,0,sizeof bar); for(int j=0;j<k;j++) asg[j]=-1;
        asg[0]=r0; asg[1]=r1;
        for(int y=1;y<=N;y++) if(y%P[0]==r0||y%P[1]==r1) cov[y]=1;
        if(dfs(k-2)) found=1; }
    }
    printf("%d %d %s %lld\n",N,k,found?"COVER":"NOCOVER",nodes); fflush(stdout);}
}
