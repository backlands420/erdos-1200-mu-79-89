#!/usr/bin/env python3
"""Independent check of a claimed mu(N) for Erdos #1200.
Input lines 'N=.. ... P=[..] a=[..] ...' from mu.cpp. For each N:
 1. checks the claimed residues cover [1,N] (plain Python), exact cost with Fraction;
 2. enumerates, by its own method, every prime set S (p<=N) with cost(S) < c that is maximal
    (adding any missing prime gives cost >= c);
 3. shows with a SAT solver (CaDiCaL via PySAT) that none of them can cover [1,N].
Covering is upward closed, so 1-3 prove mu(N) = c."""
import sys, re
from fractions import Fraction
from pysat.solvers import Cadical153
def primes(n): return [p for p in range(2,n+1) if all(p%d for d in range(2,int(p**.5)+1))]
def sat_cover(N,S):
    # var id for (p,r)
    vid={}; k=0
    for p in S:
        for r in range(p): k+=1; vid[(p,r)]=k
    s=Cadical153()
    for p in S:
        s.add_clause([vid[(p,r)] for r in range(p)])
        for r in range(p):
            for r2 in range(r+1,p): s.add_clause([-vid[(p,r)],-vid[(p,r2)]])
    for n in range(1,N+1): s.add_clause([vid[(p,n%p)] for p in S])
    ok=s.solve(); s.delete(); return ok
def maximal_sets(pr,w,c):
    # pr ascending; w[i] = D/p_i integer weights; returns list of index-sets
    K=len(pr); out=[]
    tot=sum(w)
    if tot<c: out.append(list(range(K)))   # nothing missing
    # m = largest excluded prime index; primes > m all included
    for m in range(K-1,-1,-1):
        big=sum(w[m+1:]); lo=c-w[m]-big; hi=c-big   # need lo <= cost(T) < hi, T subset of [0,m)
        if hi<=0: continue
        pre=[0]*(m+1)
        for i in range(m-1,-1,-1): pre[i]=pre[i+1]+w[i]   # suffix sums within [0,m)
        T=[]
        def rec(i,cost):
            if cost>=hi: return
            if cost+pre[i]<lo: return
            if i==m:
                out.append(T+list(range(m+1,K))); return
            T.append(i); rec(i+1,cost+w[i]); T.pop()
            rec(i+1,cost)
        rec(0,0)
    return out
for line in sys.stdin:
    mN=re.search(r'N=(\d+) ',line); mP=re.search(r'P=\[([\d,]*)\]',line); ma=re.search(r' a=\[([\d,]*)\]',line)
    if not (mN and mP and ma): continue
    N=int(mN.group(1)); P=[int(x) for x in mP.group(1).split(',')]; A=[int(x) for x in ma.group(1).split(',')]
    pr=primes(N); assert set(P)<=set(pr)
    cov=all(any(n%p==a%p for p,a in zip(P,A)) for n in range(1,N+1))
    cost=sum(Fraction(1,p) for p in P)
    D=1
    for p in pr: D*=p
    w=[D//p for p in pr]; c=sum(D//p for p in P)
    ms=maximal_sets(pr,w,c)
    mode=sys.argv[1] if len(sys.argv)>1 else 'sat'
    if mode=='list':
        with open(f'max_{N}.txt','w') as f:
            for S in ms: f.write(str(N)+' '+' '.join(str(pr[i]) for i in S)+'\n')
        bad=[]
    else:
        bad=[S for S in ms if sat_cover(N,[pr[i] for i in S])]
    for S in ms:   # maximality sanity
        cs=sum(w[i] for i in S); assert cs<c and all(cs+w[j]>=c for j in range(len(pr)) if j not in S)
    print(f"N={N} cover_ok={cov} mu={float(cost):.12f} frac={cost.numerator}/{cost.denominator} maximal={len(ms)} covering_maximal={len(bad)} -> {('LISTED' if mode=='list' else 'PROVED') if cov and not bad else 'FAIL'}",flush=True)
