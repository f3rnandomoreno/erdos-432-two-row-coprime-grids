#!/bin/sh
# Reproduce the main results of structured/ into a fresh scratch directory.
# Usage: sh reproduce.sh OUTDIR      (OUTDIR must not exist yet)
# Runs everything sequentially (one computing process at a time, nice 15).
# The long generic clique sweep is NOT run here (see README).
set -e
HERE=$(cd "$(dirname "$0")" && pwd)
OUT="$1"
[ -n "$OUT" ] || { echo "usage: sh reproduce.sh OUTDIR"; exit 1; }
mkdir -p "$OUT/structured"
c++ -O2 -std=c++17 -Wall -o "$OUT/t2" "$HERE/t2.cpp"
echo "== structured sweep y<=2999"
nice -n 15 "$OUT/t2" sweep "$OUT/structured" 2999
cmp "$OUT/structured/thresholds.txt" "$HERE/witnesses.txt" && echo "thresholds identical to witnesses.txt"
echo "== witness check + comparison with report / hypothesis"
python3 -I "$HERE/check_witnesses.py" "$OUT/structured/thresholds.txt"
echo "== planted tests"
nice -n 15 "$OUT/t2" planted 12345 2000 400
nice -n 15 "$OUT/t2" planted 777 300 1000
echo "== per-(y,d) structured vs generic"
nice -n 15 "$OUT/t2" dcompare 2024 3000 11 400
nice -n 15 "$OUT/t2" dcompare 99 400 600 1000
echo "== python brute force x<=110"
nice -n 15 python3 -I "$HERE/brute.py" 110 | tail -1
echo "== direct certificates for n<=70 (cert mode)"
head -69 "$HERE/witnesses.txt" > "$OUT/w70.txt"
nice -n 15 "$OUT/t2" cert "$OUT/w70.txt" | tail -2
