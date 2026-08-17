#!/usr/bin/env bash
# test_chat.sh: milestone 2 acceptance test.
# Spawns the server and 3 clients, has alice send a message, verifies
# bob and carol receive it and alice does NOT get her own message echoed.
set -u

cd "$(dirname "$0")/.."

PORT=5555
PASS=0
FAIL=0

check() { # check <desc> <cond-exit-code>
    if [ "$2" -eq 0 ]; then
        echo "PASS: $1"; PASS=$((PASS+1))
    else
        echo "FAIL: $1"; FAIL=$((FAIL+1))
    fi
}

make -s server client || { echo "FAIL: build"; exit 1; }

TMP=$(mktemp -d)
cleanup() {
    [ -n "${SRV_PID:-}" ] && kill "$SRV_PID" 2>/dev/null
    kill $(jobs -p) 2>/dev/null
    rm -rf "$TMP"
}
trap cleanup EXIT

./server >"$TMP/server.log" 2>&1 &
SRV_PID=$!
sleep 0.3

kill -0 "$SRV_PID" 2>/dev/null
check "server starts and stays up" $?

# Each client: a fifo feeds its stdin so we can drip lines in over time.
for name in alice bob carol; do
    mkfifo "$TMP/$name.in"
    # keep fifo write end open for the whole test
    exec {fd}<>"$TMP/$name.in"
    eval "${name}_fd=\$fd"
    ./client $PORT <"$TMP/$name.in" >"$TMP/$name.out" 2>&1 &
    eval "${name}_pid=\$!"
    sleep 0.2
done

# Register nicknames (first line = nick)
echo "alice" >&${alice_fd}; sleep 0.2
echo "bob"   >&${bob_fd};   sleep 0.2
echo "carol" >&${carol_fd}; sleep 0.3

# alice broadcasts
echo "hello world" >&${alice_fd}
sleep 0.5

grep -q "alice: hello world" "$TMP/bob.out"
check "bob received alice's message" $?

grep -q "alice: hello world" "$TMP/carol.out"
check "carol received alice's message" $?

! grep -q "alice: hello world" "$TMP/alice.out"
check "alice did not receive her own message" $?

# bob replies, alice receives
echo "hi alice" >&${bob_fd}
sleep 0.5
grep -q "bob: hi alice" "$TMP/alice.out"
check "alice received bob's reply" $?

# carol disconnects hard; server and others must survive
kill -9 "$carol_pid" 2>/dev/null
sleep 0.3
echo "still here?" >&${alice_fd}
sleep 0.5
grep -q "alice: still here?" "$TMP/bob.out"
check "chat still works after a client dies (kill -9)" $?

kill -0 "$SRV_PID" 2>/dev/null
check "server still alive at end" $?

echo
echo "passed $PASS, failed $FAIL"
[ "$FAIL" -eq 0 ]
