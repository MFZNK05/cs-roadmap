#!/usr/bin/env bash
# Lab 2 simulator tests: byte-exact diff of mlfq_sim.py output
# against tests/expected/<case>.out.
set -u
cd "$(dirname "$0")"

pass=0
fail=0
for jobs in cases/*.jobs; do
    name=$(basename "$jobs" .jobs)
    read -ra args <<< "$(cat "cases/$name.args")"
    got=$(python3 ../mlfq_sim.py --jobs "$jobs" "${args[@]}" 2>&1)
    if diff <(printf '%s\n' "$got") "expected/$name.out" > /dev/null 2>&1; then
        echo "PASS $name"
        pass=$((pass + 1))
    else
        echo "FAIL $name"
        diff <(printf '%s\n' "$got") "expected/$name.out" | head -20
        fail=$((fail + 1))
    fi
done

echo "$pass passed, $fail failed"
[ $fail -eq 0 ]
