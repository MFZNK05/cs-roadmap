#!/usr/bin/env bash
# Known-answer tests for lab 4 parts A and B.
# Run from the lab4-vm directory:  ./tests/run_tests.sh
set -u
cd "$(dirname "$0")/.."

PASS=0
FAIL=0

check() {           # check <name> <expected> <actual>
    local name="$1" expected="$2" actual="$3"
    if [[ "$actual" == "$expected" ]]; then
        echo "PASS  $name"
        PASS=$((PASS + 1))
    else
        echo "FAIL  $name"
        echo "      expected: $expected"
        echo "      got:      $actual"
        FAIL=$((FAIL + 1))
    fi
}

faults() {          # faults <algo> <frames> <refstring>
    python3 replace_sim.py --algo "$1" --frames "$2" --refs "$3" 2>/dev/null | tail -n 1
}

# ---------- Part A: page table walk ----------
expected_pt="0x0011 -> 0x6011
0x0123 -> fault(pte)
0x1284 -> 0x0a84
0x3f80 -> 0x1780
0xf000 -> fault(pde)"
actual_pt=$(python3 pagetable_sim.py tests/pt_memdump.txt 0x0011 0x0123 0x1284 0x3f80 0xf000 2>/dev/null)
check "pagetable walk" "$expected_pt" "$actual_pt"

# ---------- Part B: replacement, canonical string, 3 frames ----------
# Silberschatz reference string, the same one in cs-fundamentals-roadmap.md.
CANON="7 0 1 2 0 3 0 4 2 3 0 3 2 1 2 0 1 7 0 1"
check "fifo canonical (3 frames)"    "faults=15" "$(faults fifo    3 "$CANON")"
check "lru canonical (3 frames)"     "faults=12" "$(faults lru     3 "$CANON")"
check "optimal canonical (3 frames)" "faults=9"  "$(faults optimal 3 "$CANON")"
check "clock canonical (3 frames)"   "faults=14" "$(faults clock   3 "$CANON")"

# ---------- Part B: Belady's anomaly ----------
# FIFO gets WORSE with more frames on this string. LRU does not.
BELADY="1 2 3 4 1 2 5 1 2 3 4 5"
check "fifo belady 3 frames" "faults=9"  "$(faults fifo 3 "$BELADY")"
check "fifo belady 4 frames" "faults=10" "$(faults fifo 4 "$BELADY")"

echo
echo "passed $PASS, failed $FAIL"
[[ $FAIL -eq 0 ]]
