#!/usr/bin/env python3
"""Independent check of witnesses.txt (lines: n L_n d v_1 ... v_n).

For every line: n values, 2 <= v_i, v_i + d <= L_n, max(v_i) + d == L_n,
the 2n numbers distinct and pairwise coprime (math.gcd).  Then compares the
L_n column with the report table (L_2..L_40) and with the earlier exploratory values
(L_41..L_57).

Usage: python3 -I check_witnesses.py witnesses.txt
"""
import sys
from math import gcd

REPORT = [11, 17, 23, 31, 41, 47, 67, 79, 83, 101, 107, 127, 131, 149, 167, 173,
          191, 197, 211, 241, 251, 257, 271, 281, 307, 313, 347, 361, 367, 379,
          383, 389, 431, 439, 449, 463, 487, 491, 509]           # n = 2..40
HYP = [529, 577, 587, 593, 599, 631, 643, 647, 683, 691, 739, 751, 769, 773,
       829, 839, 853]                                          # n = 41..57

ref = {n: L for n, L in zip(range(2, 41), REPORT)}
ref.update({n: L for n, L in zip(range(41, 58), HYP)})

bad = 0
rows = 0
for line in open(sys.argv[1]):
    if not line.strip() or line.startswith("#"):
        continue
    a = list(map(int, line.split()))
    n, L, d, v = a[0], a[1], a[2], a[3:]
    rows += 1
    e = [w for x in v for w in (x, x + d)]
    ok = (len(v) == n and d > 0 and min(v) >= 2 and max(v) + d == L
          and len(set(e)) == 2 * n
          and all(gcd(e[i], e[j]) == 1 for i in range(len(e)) for j in range(i + 1, len(e))))
    if not ok:
        bad += 1
        print("INVALID witness for n =", n)
    if n in ref and ref[n] != L:
        bad += 1
        print(f"MISMATCH n={n}: computed {L}, reference {ref[n]}")
print(f"{rows} witnesses checked; reference values compared for n=2..57; problems: {bad}")
sys.exit(1 if bad else 0)
