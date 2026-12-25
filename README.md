# Erdős Problem #1200: exact values of μ(N) for 79 ≤ N ≤ 89

μ(N) is the least value of Σ_{p∈P} 1/p over sets P of primes p ≤ N that admit one residue class a_p (mod p) for each
p ∈ P such that every integer 1 ≤ n ≤ N lies in at least one class. The Erdős Problem a Day working report shows that the
problem is equivalent to lim sup μ(N) < ∞. Published exact values: N ≤ 40 (working report), N ≤ 64 (F. Moreno Ruiz,
e7upng, verified 22 Dec 2026), 65 ≤ N ≤ 78 (backlands420, gp9g4n, verified 23 Dec 2026,
github.com/backlands420/erdos-1200-mu-65-78).

**This repository extends the exact table to every N ≤ 89.** The 11 new values:

| N | μ(N) | exact | maximal sets checked | primes ≤ N not used |
|---|---|---|---|---|
| 79 | 1.210400245459 | `114548176946766720647130812564/94636610804137438467620133945` | 43348 | 2, 17 |
| 80 | 1.210400245459 | `114548176946766720647130812564/94636610804137438467620133945` | 43348 | 2, 17 |
| 81 | 1.210400245459 | `114548176946766720647130812564/94636610804137438467620133945` | 43348 | 2, 17 |
| 82 | 1.216592195924 | `103014776663196469933403026942/84674862298438760734186435635` | 43068 | 2, 19 |
| 83 | 1.190362876733 | `14450167507691566345460227108669/12139296167694356879801091726945` | 84077 | 2, 11 |
| 84 | 1.190362876733 | `14450167507691566345460227108669/12139296167694356879801091726945` | 84077 | 2, 11 |
| 85 | 1.190362876733 | `14450167507691566345460227108669/12139296167694356879801091726945` | 84077 | 2, 11 |
| 86 | 1.190362876733 | `14450167507691566345460227108669/12139296167694356879801091726945` | 84077 | 2, 11 |
| 87 | 1.222448438230 | `9602135297385775252179477576757/7854838696743407392812471117435` | 81404 | 2, 17 |
| 88 | 1.222448438230 | `9602135297385775252179477576757/7854838696743407392812471117435` | 81404 | 2, 17 |
| 89 | 1.201598831789 | `1298204204352243761625761304398486/1080397358924797762302297163698105` | 156929 | 2, 11 |

Observations (computational only): for 79 ≤ N ≤ 89 all values lie in [1.1904, 1.2224]; μ(83) = 1.190362876733… is the smallest
value for 65 ≤ N ≤ 89 (smaller values occur below 65, e.g. μ(43) = 1.140369921271…), and the largest value for N ≤ 89 is still μ(58) = 1.446031682923…. The prime 2 is unused in every optimum for 79 ≤ N ≤ 89 (the last column lists the unused primes).
The table does not decide the problem.

## Method (same programs as the 65–78 repository)

Covering is upward closed in the set of primes. If some P covers [1, N] with cost c, then μ(N) = c if and only if no prime set
that is *maximal below c* (cost < c, and adding any missing prime gives cost ≥ c) covers [1, N]. Costs are compared exactly.

1. `mu.cpp`: finds a cover, lowers it whenever a cheaper covering maximal set appears, and shows by complete search that no maximal
   set below the optimum covers [1, N] (branch on the least uncovered integer, bar explored classes in sibling branches, capacity bound).
2. Independent check (`check.sh` = `indep.py` + `icover.c`): `indep.py` enumerates the maximal sets below the claimed value by a different
   method in exact Python integers, checks maximality, checks the claimed cover and computes the cost with `fractions.Fraction`;
   `icover.c` is a separately written covering test. For every N the two enumerations find the same number of maximal sets and `icover`
   reports NOCOVER for all of them (`independent_check.txt`). The lists are in `maximal_sets/`.
3. The packaging script re-checks in Python that each optimal set covers [1, N] with the stated residues and has the stated cost.

Run time: 10–85 minutes per N on one core for `mu.cpp` (the time grows quickly above N = 86), a few minutes for the independent check.

## Reproduce

```sh
g++ -O3 -march=native -o mu mu.cpp && gcc -O2 -o icover icover.c
./mu 79 89 0 > out.txt
bash check.sh < out.txt
```

## How this was produced

The code was written earlier by Claude Opus (Anthropic) for the 65–78 repository (verified), with the two solvers written separately;
this extension was run by Claude Opus. No human checked the computation by hand. License: CC BY 4.0 (text), MIT (code).

## Second session (independent recheck, 25 Dec 2026)

A third Claude session on another machine re-checked, with its own short script, that each of the 11 optimal sets in
`mu_table_79_89.json` consists of distinct primes ≤ N, covers every 1 ≤ n ≤ N with the stated residues, and has exactly
the stated cost (exact fractions). It did not redo the exhaustive search that shows no cheaper set covers [1, N]; that
part rests on the two enumerations above.
