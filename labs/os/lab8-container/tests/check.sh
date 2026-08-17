#!/usr/bin/env bash
# Milestone checks for tinyctr. Run with sudo: make check
set -u

cd "$(dirname "$0")/.."
BIN=./tinyctr
FAIL=0

[ "$(id -u)" -eq 0 ] || { echo "needs root: sudo ./tests/check.sh"; exit 1; }
[ -x "$BIN" ] || { echo "build first: make"; exit 1; }
[ -x rootfs/bin/sh ] || { echo "no rootfs: make rootfs"; exit 1; }

check() { # name, expected, actual
    if [ "$2" = "$3" ]; then echo "PASS $1"; else echo "FAIL $1 (want '$2', got '$3')"; FAIL=1; fi
}

# m1: UTS namespace
inner=$("$BIN" run /bin/hostname 2>/dev/null | tail -1)
check "m1 hostname inside is 'container'" "container" "$inner"
check "m1 host hostname unchanged" "$(cat /proc/sys/kernel/hostname)" "$(hostname)"

# m2: PID namespace, shell sees itself as PID 1
pid1=$("$BIN" run /bin/sh -c 'echo $$' 2>/dev/null | tail -1)
check "m2 shell is PID 1 inside" "1" "$pid1"

# m2b: /proc mounted inside (process count small)
nproc_inside=$("$BIN" run /bin/sh -c 'ls /proc | grep -c "^[0-9]"' 2>/dev/null | tail -1)
if [ -n "$nproc_inside" ] && [ "$nproc_inside" -ge 1 ] && [ "$nproc_inside" -lt 10 ]; then
    echo "PASS m2 fresh /proc ($nproc_inside processes visible)"
else
    echo "FAIL m2 fresh /proc (saw '$nproc_inside' processes; host proc leaking or /proc not mounted)"
    FAIL=1
fi

# m3: rootfs, /etc/os-release should be Alpine's
osrel=$("$BIN" run /bin/sh -c '. /etc/os-release && echo $ID' 2>/dev/null | tail -1)
check "m3 rootfs is alpine" "alpine" "$osrel"

# m4: memory limit, hog should die before reaching 200MB with a 100MB cap
hog='dd if=/dev/zero of=/dev/shm/hog bs=1M count=200 2>/dev/null && echo SURVIVED || echo KILLED'
result=$("$BIN" run /bin/sh -c "$hog" 2>/dev/null | tail -1)
check "m4 memory hog killed by cgroup limit" "KILLED" "$result"

# cleanup checks
if mount | grep -q "$(pwd)/rootfs/proc"; then
    echo "FAIL stale proc mount left behind"; FAIL=1
else
    echo "PASS no stale mounts"
fi

exit $FAIL
