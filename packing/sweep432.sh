#!/bin/sh
# For n = N0..N1: L_n is the least odd x >= L_{n-1} with a size-n solution whose largest number is x.
N0=$1; N1=$2; x=$3
n=$N0
while [ $n -le $N1 ]; do
  [ $((x % 2)) -eq 0 ] && x=$((x+1))
  while :; do
    s=$(date +%s); out=$(./pack $x $n top); e=$(( $(date +%s) - s ))
    echo "$out t=${e}s"
    case "$out" in YES*) break;; esac
    x=$((x+2))
  done
  echo "RESULT n=$n L_n=$x"
  n=$((n+1))
done
