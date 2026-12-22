# Fuerza bruta sin reducciones: todo d>=1, todo v>=2, cliques por búsqueda exhaustiva.
import sys
from math import gcd
def maxclique(vs, adj):
    best = 0
    def rec(R, P):
        nonlocal best
        if R + len(P) <= best: return
        if not P:
            best = max(best, R); return
        while P:
            if R + len(P) <= best: return
            v = P.pop()
            rec(R + 1, [w for w in P if w in adj[v]])
        best = max(best, R)
    rec(0, list(vs))
    return best
def T2(y):
    best = 0
    for d in range(1, y - 1):
        vs = [v for v in range(2, y - d + 1) if gcd(v, v + d) == 1]
        adj = {v: set() for v in vs}
        for i, v in enumerate(vs):
            for w in vs[i+1:]:
                if gcd(v, w) == 1 and gcd(v, w + d) == 1 and gcd(v + d, w) == 1 and gcd(v + d, w + d) == 1 and len({v, w, v+d, w+d}) == 4:
                    adj[v].add(w); adj[w].add(v)
        best = max(best, maxclique(vs, adj))
    return best
Y = int(sys.argv[1])
prev = None
for y in range(3, Y + 1):
    t = T2(y)
    if t != prev:
        print(f"T2({y})={t}", flush=True)
        prev = t
