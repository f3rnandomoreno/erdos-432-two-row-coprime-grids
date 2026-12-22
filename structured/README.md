# Erdős #432 — exact two-row thresholds L_n (structured decider)

`T_2(x)` = largest `n` such that there are `d > 0` and `2 <= v_1 < ... < v_n`
with `v_i + d <= x` and the `2n` numbers `v_i, v_i + d` distinct and pairwise
coprime; `L_n = min{x : T_2(x) >= n}`.

This directory contains an independent exact decider (`t2.cpp`, standard C++17,
no external libraries) and its controls. All proofs of the reductions and
prunings are in the header comment of `t2.cpp`.

## Method in one paragraph

Sweep the exact largest entry `y = v_max + d` upwards and decide `E(n,y)` =
"a valid configuration of size n with largest entry exactly y exists". Then
`L_n = min{y : E(n,y)}` and `E(n,y) => E(n-1,y)`, so a single sweep that
re-tests the same `y` after each success finds every threshold, including
equal consecutive ones (none occur for n <= 156). For n >= 2, `d` is even and
all `v` are odd. For fixed even `d`, pairs with `v` and `v+d` both prime are
the edges of a graph on primes that is a disjoint union of paths
`p, p+d, p+2d, ...` (maximum matching = sum of floor(run/2)); every other
pair contains a composite, hence a prime `<= sqrt(y)`, so at most one such
pair per small prime ("level") is chosen. A DFS over the ~10 levels with
the exact path-matching completion, a vertex-cover (LP-dual) bound and a
dominance rule decides `E(n,y)` exactly.

## Build

```sh
c++ -O2 -std=c++17 -Wall -o t2 t2.cpp
```

## Commands and expected output

All commands from this directory (`structured/`); use `nice -n 15`.

| command | what it does | expected (observed) output |
|---|---|---|
| `./t2 sweep logs/structured 2999` | structured sweep, y <= 2999 (resumable via `ckpt.txt`) | `logs/structured/thresholds.txt` = `witnesses.txt` (n = 2..156, L_156 = 2963); ~49 s |
| `./t2 gsweep logs/generic 1100` | generic max-clique sweep (no parity, no prime supports, no path structure) | stopped after y = 990 (~66 min): thresholds n = 2..65 identical to the structured ones |
| `./t2 cert witnesses.txt` | for each line `n L`: tests E(n,y) for **every** y in [3, L-1] (all false, i.e. T_2(L-1) < n) and E(n,L) (true, witness verified) | `cert: ALL OK` (~9.5 min for all 155 lines) |
| `./t2 planted 12345 2000 400` | random greedy configurations planted; the solver must find them; E(k+1) compared with generic clique solver | `planted: trials=2000 fails=0 ; E(k+1) agree-true=749 agree-false=1174` |
| `./t2 planted 777 300 1000` | same, y up to 1000 | `planted: trials=300 fails=0 ; E(k+1) agree-true=169 agree-false=126` |
| `./t2 dcompare 2024 3000 11 400` | random (y,d): per-d optimum by structured solver vs generic (optimum and optimum+1) | `dcompare: trials=3000 fails=0 ; ...` |
| `./t2 dcompare 99 400 600 1000` | same for 600 <= y <= 1000 | `dcompare: trials=400 fails=0 ; ...` |
| `python3 -I brute.py 200` | pure brute force T_2(x), x <= 200 (all d, all v >= 2, Bron–Kerbosch) | last line `L_n: 1:3 2:11 ... 18:191 19:197` (~3.6 min) |
| `python3 -I check_witnesses.py witnesses.txt` | re-checks every witness by gcd; compares with report (n<=40) and earlier exploratory values (41..57) | `155 witnesses checked; reference values compared for n=2..57; problems: 0` |
| `./t2 decide 41 529` / `./t2 decide 41 527` | single decisions | `E(41,529) = 1 d=42 ... verify=1` / `E(41,527) = 0` |
| `./t2 verify X D v1 ... vn` | check a witness | `verify ... : OK` |
| `python3 -I make_table.py > logs/table.md` | summary table from the logs | |
| `sh reproduce.sh /some/new/dir` | rebuilds and reruns the fast checks in a fresh directory | |

Ablations (`T2_NOVC=1`, `T2_NODOM=1`, both) switch off the two prunings; the
sweep to y = 1200 gives identical thresholds in all four settings.

## Files

- `t2.cpp` — decider (modes `sweep`, `gsweep`, `decide`, `gdecide`, `cert`, `planted`, `dcompare`, `verify`).
- `brute.py` — independent brute force (Python, no shared code).
- `check_witnesses.py`, `make_table.py`, `reproduce.sh`.
- `witnesses.txt` — one line per n: `n L_n d v_1 ... v_n` (the first d, in increasing order, for which the solver found a configuration with top L_n).
- `logs/structured/` — `sweep.log` (one line per y: every E(t,y) tested and its result, #d tried, nodes, seconds), `thresholds.txt`, `ckpt.txt`, `run.out`.
- `logs/generic/` — same for the generic clique sweep.
- `logs/cert_structured.txt`, `logs/planted_*.txt`, `logs/dcompare_*.txt`, `logs/brute_*.txt`, `logs/asan.txt`, `logs/table.md`.
- `logs/reproduce_run.txt` — output of `sh reproduce.sh` (66 s).
- `logs/table.md` — report (Spanish).
