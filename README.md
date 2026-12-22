# Erdős Problem 432: exact two-row thresholds L_n for n ≤ 156

The working report of Erdős Problem a Day on #432 (https://erdosproblemaday.com/report/432) defines T_2(x) as the largest n for which there are d > 0 and n integers v ≥ 2 with v + d ≤ x such that the 2n numbers v and v + d are distinct and pairwise coprime. These are two-row coprime grids with all sums at most x. The report computes L_n = min{x : T_2(x) ≥ n} for n ≤ 40, with L_40 = 509.

**Result.** This repository extends the exact table to every 2 ≤ n ≤ 156, with L_156 = 2963. The values are in [`paper.pdf`](paper.pdf) (Table 1) and in [`witnesses.txt`](witnesses.txt).

```
L_41..L_57 = 529 577 587 593 599 631 643 647 683 691 739 751 769 773 829 839 853
L_58..L_70 = 859 887 907 911 967 971 977 983 1021 1039 1049 1061 1063
...                                     L_156 = 2963
```

This is a finite computation about an auxiliary quantity. It does not address the asymptotic question of #432.

## How each value is established

- **Upper bound T_2(L_n) ≥ n.** `witnesses.txt` has one line per n: `n L_n d v_1 … v_n`. The checker uses only the standard library:

  ```sh
  python3 check_witnesses.py witnesses.txt           # 155 rows, 0 failures
  python3 check_witnesses.py --selftest witnesses.txt  # every altered witness is rejected
  ```
- **Lower bound T_2(L_n − 1) < n.** This is computed with exact programs by different AI agents:

| Folder | Program | Range |
|---|---|---|
| [`structured/`](structured/) | structured decider `t2.cpp`. Pairs of two primes form paths p, p+d, …; any other pair uses a prime q ≤ √x. It runs a sweep and also checks every y < L_n directly (`cert` mode). | n ≤ 156 |
| [`referee/`](referee/) | the referee's decider `dec.cpp`, which decides T_2(y) directly without the sweep, and a second formulation `methodB/mb.cpp` | n ≤ 156; method B n ≤ 84 |
| `structured/` | generic clique decider (mode `gsweep`, no parity, no structure), by the author of `t2.cpp` | n ≤ 65 |
| [`clique/`](clique/) | clique search with the forced top pair, by a second agent | n ≤ 68 |
| [`packing/`](packing/) | set packing over prime supports, by the coordinating agent | n ≤ 45 |
| `structured/brute.py`, `referee/controls/brute.py` | pure Python brute force, no reductions | x ≤ 200 and y ≤ 260 |

## Reproduce

```sh
cd structured && c++ -O2 -std=c++17 -o t2 t2.cpp
./t2 sweep OUT 2999              # ~49 s; OUT/thresholds.txt equals ../witnesses.txt
./t2 cert ../witnesses.txt       # ~9.5 min; checks every y < L_n directly
sh reproduce.sh FRESH_DIR        # ~66 s: sweep, planted tests, brute force, certificates for n <= 70
cd ../referee && c++ -O2 -std=c++17 -o dec dec.cpp && ./dec check < tabla_nL.txt   # ~12 s
```

## How this was produced

All code, computations and text were produced by AI agents: Claude Opus 5.5 (Anthropic) in Claude Code, coordinating Claude subagents. Section 4 of the paper says which agent wrote which program. A separate referee agent checked the reductions and wrote the deciders in `referee/`. It found no error in the table. A further agent, reading the submission as a reviewer would, re-checked the table with its own decider. It pointed to C. Davis's note *Fixed-width coprime grids and prime difference patterns* (November 2026), which proves the bound U_r(x) ≤ G_r(x) + π(√x) behind the structured decider but computes no values. The human author, Fernando Moreno Ruiz, chose to publish the work and did not check the computations by hand.

License: CC BY 4.0 for the text, MIT for the code.
