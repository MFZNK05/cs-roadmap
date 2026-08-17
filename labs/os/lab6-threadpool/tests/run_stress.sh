#!/usr/bin/env bash
# Lab 6 grader: bounded buffer check, 1M-task pool stress, then the same
# under ThreadSanitizer (fewer tasks, tsan is ~10x slower).
set -u
cd "$(dirname "$0")/.."

PASS=0
FAIL=0

step() {            # step <name> <cmd...>
    local name="$1"; shift
    local out
    if out=$("$@" 2>&1) && ! echo "$out" | grep -q "WARNING: ThreadSanitizer"; then
        echo "PASS  $name"
        PASS=$((PASS + 1))
    else
        echo "FAIL  $name"
        echo "$out" | tail -n 20 | sed 's/^/      /'
        FAIL=$((FAIL + 1))
    fi
}

make -s all tsan || { echo "BUILD FAILED"; exit 1; }

step "bounded buffer"          ./bounded_buffer
step "pool stress 1M"          ./stress_test 1000000
step "bounded buffer (tsan)"   ./bounded_buffer_tsan
step "pool stress 100k (tsan)" ./stress_test_tsan 100000

echo
echo "passed $PASS, failed $FAIL"
[[ $FAIL -eq 0 ]]
