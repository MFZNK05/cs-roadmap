#!/usr/bin/env bash
# Lab 7 checklist: headers present, modules build, modinfo sane.
# Loading (insmod) is manual and root-only; this script never loads anything.
set -u
cd "$(dirname "$0")/.."

PASS=0
FAIL=0

check() {           # check <name> <condition-command...>
    local name="$1"; shift
    if "$@" >/dev/null 2>&1; then
        echo "PASS  $name"
        PASS=$((PASS + 1))
    else
        echo "FAIL  $name"
        FAIL=$((FAIL + 1))
    fi
}

KDIR="/lib/modules/$(uname -r)/build"
if [[ ! -d "$KDIR" ]]; then
    echo "FAIL  kernel headers missing at $KDIR"
    echo "      fix: sudo apt install linux-headers-$(uname -r)"
    exit 1
fi
echo "PASS  kernel headers present"

make -s clean >/dev/null 2>&1
if ! make >/dev/null 2>&1; then
    echo "FAIL  module build (run 'make' to see errors)"
    exit 1
fi
echo "PASS  module build"

check "hello.ko exists"        test -f hello.ko
check "taskwalk.ko exists"     test -f taskwalk.ko
check "modinfo hello"          modinfo hello.ko
check "modinfo taskwalk"       modinfo taskwalk.ko
check "hello license is GPL"   sh -c 'modinfo hello.ko | grep -q "license:.*GPL"'

echo
echo "passed $((PASS + 3)), failed $FAIL"
echo "next (manual, as root): insmod hello.ko; dmesg | tail; rmmod hello"
[[ $FAIL -eq 0 ]]
