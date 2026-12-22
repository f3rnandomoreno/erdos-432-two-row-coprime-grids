# Referee's programs

Written by a separate AI agent acting as referee, before it opened the authors' code. Comments and logs are in Spanish.

- `dec.cpp` (method A): decides T_2(y) ≥ n directly, for every y and every even d, **without** the forced top pair or the sweep induction. It uses the same mathematical reductions as the paper (parity; pairs of two primes form paths p, p+d, …; at most one other pair per prime q ≤ √y), re-proved by the referee, with its own vertex-cover bound and dominance rule.
  - `./dec check < tabla_nL.txt` checks, for every row (n, L_n), that T_2(L_n − 1) < n and T_2(L_n) ≥ n, the latter with its own witness verified by gcd.
  - `check_full.log`: 2 ≤ n ≤ 156, no discrepancy (11.5 s).
  - `check_novc.log`, `check_nodom.log`: the same with one pruning off, n ≤ 156, no discrepancy.
  - `check_none.log`: with both prunings off, n ≤ 125 before it was stopped for time, no discrepancy.
- `methodB/mb.cpp` (method B): a different formulation. For fixed d, it chooses a set X of pairwise coprime composites and takes a maximum matching of the path forest on X and the admissible primes. `checkB.log`: the same verdicts for 2 ≤ n ≤ 84, stopped there for time.
- `controls/brute.py`: pure Python brute force, all d (odd included), all v ≥ 2, no reduction; T_2(y) for y ≤ 260 (`brute260.log`), which gives L_2..L_23.
- `controls/generic.cpp`: a generic clique decider without parity or prime supports, compared with method A on 1 500 random (y, d) and on every even d at y = L_n − 1 for 25 ≤ n ≤ 45, with no discrepancy.
- `controls/mis_testigos.py`: the referee's own witness checker.
