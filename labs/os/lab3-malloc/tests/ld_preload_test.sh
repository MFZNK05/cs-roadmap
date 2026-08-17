#!/usr/bin/env bash
# The acid test: real programs running on YOUR allocator.
set -u
cd "$(dirname "$0")/.."

make -s libmymalloc.so || { echo "FAIL: build"; exit 1; }

fail=0
for cmd in "ls -la /" "cat /etc/hostname"; do
    if LD_PRELOAD="$PWD/libmymalloc.so" timeout 10 $cmd > /dev/null 2>&1; then
        echo "PASS preload: $cmd"
    else
        echo "FAIL preload: $cmd (crash, hang, or nonzero exit under mymalloc)"
        fail=1
    fi
done

exit $fail
