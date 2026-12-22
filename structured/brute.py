#!/usr/bin/env python3
"""Pure brute force for T_2(x), fully independent of t2.cpp.

No parity reduction, no fixing of the maximum, no prime factorisation:
for every x and every d in [1, x-2], the candidates are all v in [2, x-d]
with gcd(v, v+d) = 1; two candidates are compatible iff v, v+d, w, w+d are
distinct and pairwise coprime (math.gcd).  T_2(x) is the maximum over d of
the maximum clique, found by plain exhaustive Bron-Kerbosch (no pivoting
bound tricks beyond the standard maximal-clique enumeration).
Prints T_2(x) for x = 3..XMAX and the derived thresholds L_n.

Usage: python3 -I brute.py XMAX
"""
import sys
from math import gcd


def compatible(v, w, d):
    e = (v, v + d, w, w + d)
    if len(set(e)) < 4:
        return False
    return all(gcd(e[i], e[j]) == 1 for i in range(4) for j in range(i + 1, 4))


def max_clique(nodes, adj):
    best = 0

    def bk(r, p, x):
        nonlocal best
        if not p and not x:
            best = max(best, r)
            return
        if r + len(p) <= best:
            return
        for v in list(p):
            bk(r + 1, p & adj[v], x & adj[v])
            p = p - {v}
            x = x | {v}

    bk(0, set(nodes), set())
    return best


def T2(x):
    best = 0
    for d in range(1, x - 1):
        cand = [v for v in range(2, x - d + 1) if gcd(v, v + d) == 1]
        if len(cand) <= best:
            continue
        adj = {v: {w for w in cand if w != v and compatible(v, w, d)} for v in cand}
        best = max(best, max_clique(cand, adj))
    return best


def main():
    xmax = int(sys.argv[1])
    L = {}
    for x in range(3, xmax + 1):
        t = T2(x)
        print(f"T2({x}) = {t}", flush=True)
        for n in range(1, t + 1):
            L.setdefault(n, x)
    print("L_n:", " ".join(f"{n}:{L[n]}" for n in sorted(L)))


if __name__ == "__main__":
    main()
