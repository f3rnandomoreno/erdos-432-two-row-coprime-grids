#!/usr/bin/env python3
"""Check the witnesses of witnesses.txt with the Python standard library only.

Each line is:  n  L_n  d  v_1 ... v_n
It is accepted when the 2n numbers v_i and v_i + d are distinct, lie in [2, L_n], include L_n,
and are pairwise coprime. Then rows {1, 1+d} and columns {v_i - 1} form a two-row coprime grid
with n columns and every sum at most L_n, so T_2(L_n) >= n.
Exit status 0 if every line passes.
With --selftest it alters one entry of every witness and checks that each altered witness is rejected.
"""
import sys
from math import gcd

def check(n, L, d, V):
    if len(V) != n or d <= 0:
        return "wrong length or d"
    nums = list(V) + [v + d for v in V]
    if len(set(nums)) != 2 * n:
        return "numbers not distinct"
    if min(nums) < 2 or max(nums) != L:
        return "range: min %d max %d" % (min(nums), max(nums))
    for i in range(len(nums)):
        for j in range(i + 1, len(nums)):
            if gcd(nums[i], nums[j]) != 1:
                return "gcd(%d,%d) > 1" % (nums[i], nums[j])
    return None

def main(path):
    bad = 0; rows = 0
    for line in open(path):
        line = line.split('#')[0].split()
        if not line:
            continue
        n, L, d = int(line[0]), int(line[1]), int(line[2])
        V = [int(t) for t in line[3:]]
        err = check(n, L, d, V)
        rows += 1
        if err:
            bad += 1
            print("FAIL n=%d L=%d: %s" % (n, L, err))
        else:
            print("OK n=%d L_n=%d d=%d" % (n, L, d))
    print("%d rows, %d failures" % (rows, bad))
    return 1 if bad else 0

def selftest(path):
    """Alter one entry of each witness in turn (replace the smallest v by v+2) and check that it is rejected."""
    rejected = total = 0
    for line in open(path):
        t = line.split('#')[0].split()
        if not t:
            continue
        n, L, d = int(t[0]), int(t[1]), int(t[2])
        V = sorted(int(x) for x in t[3:])
        if check(n, L, d, V) is not None:
            continue
        W = V[:]
        W[0] += 2
        total += 1
        if check(n, L, d, W) is not None:
            rejected += 1
    print("selftest: %d altered witnesses, %d rejected" % (total, rejected))
    return 0 if rejected == total else 1

if __name__ == "__main__":
    if len(sys.argv) > 1 and sys.argv[1] == "--selftest":
        sys.exit(selftest(sys.argv[2] if len(sys.argv) > 2 else "witnesses.txt"))
    sys.exit(main(sys.argv[1] if len(sys.argv) > 1 else "witnesses.txt"))
