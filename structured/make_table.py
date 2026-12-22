#!/usr/bin/env python3
"""Build the summary table (markdown) from the logs.

Usage (from structured/): python3 -I make_table.py > logs/table.md
Columns: n, L_n, d of the stored witness, reference (report n<=40 / earlier
exploratory values 41..57), structured sweep seconds spent on (L_{n-1}, L_n],
seconds of the direct certificate (cert mode), generic clique sweep value
and its seconds on (L_{n-1}, L_n] (if reached), Python brute force value.
"""
import re

REPORT = [11, 17, 23, 31, 41, 47, 67, 79, 83, 101, 107, 127, 131, 149, 167, 173,
          191, 197, 211, 241, 251, 257, 271, 281, 307, 313, 347, 361, 367, 379,
          383, 389, 431, 439, 449, 463, 487, 491, 509]
HYP = [529, 577, 587, 593, 599, 631, 643, 647, 683, 691, 739, 751, 769, 773,
       829, 839, 853]
ref = {n: ("report", L) for n, L in zip(range(2, 41), REPORT)}
ref.update({n: ("hyp", L) for n, L in zip(range(41, 58), HYP)})


def thresholds(path):
    out = {}
    for line in open(path):
        a = line.split()
        if len(a) >= 3:
            out[int(a[0])] = (int(a[1]), int(a[2]))
    return out


def ysec(path):
    out = {}
    last = None
    for line in open(path):
        m = re.match(r"y=(\d+) .* sec=([\d.]+)", line)
        if m:
            out[int(m.group(1))] = float(m.group(2))
            last = int(m.group(1))
    return out, last


S = thresholds("logs/structured/thresholds.txt")
Ssec, _ = ysec("logs/structured/sweep.log")
G = thresholds("logs/generic/thresholds.txt")
Gsec, Glast = ysec("logs/generic/sweep.log")
cert = {}
for line in open("logs/cert_structured.txt"):
    m = re.match(r"n=(\d+) L=(\d+) .* sec=([\d.]+)", line)
    if m:
        cert[int(m.group(1))] = float(m.group(3))
brute = {}
for line in open("logs/brute_200.txt"):
    if line.startswith("L_n:"):
        for tok in line.split()[1:]:
            n, L = tok.split(":")
            brute[int(n)] = int(L)

print("| n | L_n | d (witness) | reference | sweep s | cert s | generic clique | generic s | brute |")
print("|---|---|---|---|---|---|---|---|---|")
prev = 3
for n in sorted(S):
    L, d = S[n]
    r = ref.get(n)
    rs = "" if r is None else (f"{r[0]} {r[1]} {'OK' if r[1] == L else 'DIFF'}")
    sw = sum(t for y, t in Ssec.items() if prev < y <= L)
    if n in G:
        gv = f"{G[n][0]} {'OK' if G[n][0] == L else 'DIFF'}"
        gs = f"{sum(t for y, t in Gsec.items() if prev < y <= L):.1f}"
    else:
        gv, gs = "-", "-"
    bv = "-" if n not in brute else f"{brute[n]} {'OK' if brute[n] == L else 'DIFF'}"
    print(f"| {n} | {L} | {d} | {rs} | {sw:.3f} | {cert.get(n, float('nan')):.2f} | {gv} | {gs} | {bv} |")
    prev = L
print()
print(f"generic sweep last completed y = {Glast}")
