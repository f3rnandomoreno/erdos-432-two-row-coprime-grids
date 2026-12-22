# arb-432: comprobación propia de testigos y de la tabla del artículo.
# Uso: python3 -I mis_testigos.py witnesses.txt paper.tex
import sys, re
from math import gcd

wfile, tex = sys.argv[1], sys.argv[2]
W = {}
for line in open(wfile):
    t = line.split()
    if not t:
        continue
    n, L, d = int(t[0]), int(t[1]), int(t[2])
    V = [int(s) for s in t[3:]]
    assert n not in W, ("n repetido", n)
    W[n] = (L, d, V)

bad = 0
for n in sorted(W):
    L, d, V = W[n]
    nums = []
    for v in V:
        nums += [v, v + d]
    ok = (len(V) == n and d > 0 and all(2 <= v <= L - d for v in V) and max(V) + d == L
          and len(set(nums)) == 2 * n
          and all(gcd(a, b) == 1 for i, a in enumerate(nums) for b in nums[i + 1:]))
    if not ok:
        bad += 1
        print("TESTIGO MAL", n)
print("testigos:", len(W), "n de", min(W), "a", max(W), "malos:", bad)
assert sorted(W) == list(range(2, 157))

# tabla del artículo (n, L_n, d)
src = open(tex).read()
tab = src[src.index(r"\begin{tabular}"):src.index(r"\end{tabular}")]
trip = []
for row in tab.split(r"\\")[1:]:
    nums = re.findall(r"\b\d+\b", row)
    for k in range(0, len(nums) - len(nums) % 3, 3):
        trip.append(tuple(int(z) for z in nums[k:k + 3]))
trip = sorted(set(trip))
print("filas de la tabla:", len(trip))
mis = [(n, L, d) for (n, L, d) in trip if W.get(n, (None, None))[:2] != (L, d)]
print("discrepancias tabla vs testigos:", mis)

# informe: L_2..L_40
inf = [11,17,23,31,41,47,67,79,83,101,107,127,131,149,167,173,191,197,211,241,251,257,271,281,307,313,347,361,367,379,383,389,431,439,449,463,487,491,509]
print("L_2..L_40 de witnesses == informe:", [W[n][0] for n in range(2, 41)] == inf)
Ls = [W[n][0] for n in range(2, 157)]
print("estrictamente creciente:", all(a < b for a, b in zip(Ls, Ls[1:])))
from collections import Counter
print("frecuencia de d para n>=41:", sorted(Counter(W[n][1] for n in range(41, 157)).items()))
# pi(x) y cota 2n <= pi(x)-1
N = 3000
s = [True] * (N + 1); s[0] = s[1] = False
for i in range(2, int(N ** .5) + 1):
    if s[i]:
        for j in range(i * i, N + 1, i):
            s[j] = False
pi = [0] * (N + 1)
for i in range(1, N + 1):
    pi[i] = pi[i - 1] + s[i]
print("min x con pi(x)-1>=312:", min(x for x in range(N + 1) if pi[x] - 1 >= 312))
# testigo alterado debe fallar
L, d, V = W[100]
V2 = V[:]; V2[3] += 2
nums = [z for v in V2 for z in (v, v + d)]
print("alterado rechazado:", not all(gcd(a, b) == 1 for i, a in enumerate(nums) for b in nums[i + 1:]))
