#!/usr/bin/env bash
# Lab 5 correctness grader: counter must be EXACT for every lock type at
# every thread count. pthread passes out of the box (sanity baseline);
# spin/ticket/futex pass once you implement them.
set -u
cd "$(dirname "$0")/.."

ITERS=200000
PASS=0
FAIL=0

for lock in spin ticket futex pthread; do
    for t in 1 2 4 8 16; do
        out=$(./bench "$lock" "$t" "$ITERS" 2>/dev/null)
        if echo "$out" | grep -q "RESULT: OK"; then
            echo "PASS  $lock threads=$t"
            PASS=$((PASS + 1))
        else
            echo "FAIL  $lock threads=$t"
            echo "$out" | sed 's/^/      /'
            FAIL=$((FAIL + 1))
        fi
    done
done

echo
echo "passed $PASS, failed $FAIL"
[[ $FAIL -eq 0 ]]
