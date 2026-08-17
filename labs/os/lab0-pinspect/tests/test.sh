#!/usr/bin/env bash
# Lab 0 smoke test. Run from anywhere: tests/test.sh
set -u
cd "$(dirname "$0")/.."

fail=0

make -s all || { echo "FAIL: build"; exit 1; }

# --- pinspect ---
out=$(./pinspect $$ 2>&1)
if echo "$out" | grep -q "VmRSS"; then
    echo "PASS pinspect: prints VmRSS for a live pid"
else
    echo "FAIL pinspect: no VmRSS line in output"
    fail=1
fi
if echo "$out" | grep -q "total mapped:"; then
    echo "PASS pinspect: prints total mapped summary"
else
    echo "FAIL pinspect: no 'total mapped:' summary line"
    fail=1
fi

# --- cowdemo ---
out=$(./cowdemo 2>&1)
pre=$(echo "$out"  | awk '/CHILD_PRIVATE_DIRTY_PRE_WRITE/  {print $2}')
post=$(echo "$out" | awk '/CHILD_PRIVATE_DIRTY_POST_WRITE/ {print $2}')

if [ -z "${pre:-}" ] || [ -z "${post:-}" ]; then
    echo "FAIL cowdemo: missing CHILD_PRIVATE_DIRTY tag lines"
    fail=1
elif [ "$pre" -lt 0 ] || [ "$post" -lt 0 ]; then
    echo "FAIL cowdemo: read_private_dirty() not implemented (got -1)"
    fail=1
elif [ $((post - pre)) -ge 50000 ]; then
    echo "PASS cowdemo: COW copy observed (+$((post - pre)) kB private dirty after writes)"
else
    echo "FAIL cowdemo: expected >= 50000 kB jump, got $((post - pre)) kB (pre=$pre post=$post)"
    fail=1
fi

exit $fail
