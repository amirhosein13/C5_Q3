#!/bin/bash
# Stress test: compares solutions with an exact bitmask brute force (tools/brute_mask.cpp)
# on random small graphs.  usage: tools/stress.sh [count=2000] [maxN=12] [solutions...=model correct_merge correct_random]
set -e
T=$(cd "$(dirname "$0")/.." && pwd); W=$(mktemp -d)
cnt=${1:-2000}; mx=${2:-12}; shift 2 || true; sols=${@:-model correct_merge correct_random}
g++ -O2 -o $W/mask $T/tools/brute_mask.cpp
for s in $sols; do g++ -std=gnu++17 -O2 -I$T/grader/cpp -o $W/$s $T/grader/cpp/grader.cpp $T/solution/$s.cpp; done
for i in $(seq 1 $cnt); do
	python3 $T/tools/stress_gen.py $i $mx > $W/t.in; e=$($W/mask < $W/t.in)
	for s in $sols; do r=$($W/$s < $W/t.in); [ "$r" == "$e" ] || { echo "MISMATCH $s seed=$i expected=$e got=$r"; cp $W/t.in fail.in; exit 1; }; done
done
echo "stress OK: $cnt tests, N<=$mx, solutions: $sols"; rm -rf $W
