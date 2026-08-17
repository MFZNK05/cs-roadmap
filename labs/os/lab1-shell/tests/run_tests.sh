#!/usr/bin/env bash
# Lab 1 functional tests. Each cases/N.in is fed to mysh on stdin;
# stdout must match cases/N.out exactly. stderr is ignored (errors are
# allowed to be chatty, they just must not land on stdout).
set -u
cd "$(dirname "$0")"
ROOT=$(cd .. && pwd)

make -s -C "$ROOT" all || { echo "FAIL: build"; exit 1; }

pass=0
fail=0
for infile in cases/*.in; do
    name=$(basename "$infile" .in)
    expect="cases/$name.out"
    scratch=$(mktemp -d)
    got=$( cd "$scratch" && timeout 10 "$ROOT/mysh" < "$OLDPWD/$infile" 2>/dev/null )
    rc=$?
    rm -rf "$scratch"
    if [ $rc -eq 124 ]; then
        echo "FAIL $name (timeout: likely a pipe fd left open, no EOF downstream)"
        fail=$((fail + 1))
        continue
    fi
    if diff <(printf '%s\n' "$got") "$expect" > /dev/null 2>&1; then
        echo "PASS $name"
        pass=$((pass + 1))
    else
        echo "FAIL $name"
        echo "--- expected"; cat "$expect"
        echo "--- got"; printf '%s\n' "$got"
        fail=$((fail + 1))
    fi
done

echo "$pass passed, $fail failed"
[ $fail -eq 0 ]
