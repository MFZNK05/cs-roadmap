#!/usr/bin/env bash
# crash_test.sh: durability contract test (COMPLETE, do not edit).
#
# 10 rounds of: feed SETs, kill -9 at a random moment, restart, verify
# every ACKED key survives with the right value. Unacked writes may or
# may not be present; both outcomes are legal.
set -u

cd "$(dirname "$0")/.."

ROUNDS=10
NKEYS=200
FAILED=0

make -s kv || { echo "FAIL: build"; exit 1; }

WORK=$(mktemp -d)
trap 'rm -rf "$WORK"' EXIT

for round in $(seq 1 $ROUNDS); do
    rm -f kv.wal
    acked="$WORK/acked.$round"
    : > "$acked"

    # workload writer: SET k<i> v<round>_<i>, record each key after its
    # OK comes back. A fifo pair lets us correlate acks with commands.
    mkfifo "$WORK/in.$round" "$WORK/out.$round"
    ./kv < "$WORK/in.$round" > "$WORK/out.$round" 2>/dev/null &
    KV_PID=$!
    exec 3> "$WORK/in.$round"
    exec 4< "$WORK/out.$round"

    # random kill point somewhere inside the workload
    KILL_AT=$(( (RANDOM % (NKEYS - 20)) + 10 ))

    i=0
    while [ $i -lt $NKEYS ]; do
        if [ $i -eq $KILL_AT ]; then
            kill -9 "$KV_PID" 2>/dev/null
            break
        fi
        echo "SET k$i v${round}_$i" >&3
        if ! read -r -t 2 reply <&4; then
            break   # process died mid-ack: this write is unacked, fine
        fi
        if [ "$reply" = "OK" ]; then
            echo "k$i v${round}_$i" >> "$acked"
        fi
        i=$((i+1))
    done

    kill -9 "$KV_PID" 2>/dev/null
    wait "$KV_PID" 2>/dev/null
    exec 3>&- 4<&-
    rm -f "$WORK/in.$round" "$WORK/out.$round"

    n_acked=$(wc -l < "$acked")

    # restart + verify: every acked key must come back with its value
    mkfifo "$WORK/vin.$round" "$WORK/vout.$round"
    ./kv < "$WORK/vin.$round" > "$WORK/vout.$round" 2>/dev/null &
    KV_PID=$!
    exec 3> "$WORK/vin.$round"
    exec 4< "$WORK/vout.$round"

    bad=0
    while read -r key val; do
        echo "GET $key" >&3
        if ! read -r -t 2 reply <&4; then
            bad=$((bad+1)); continue
        fi
        [ "$reply" = "VALUE $val" ] || bad=$((bad+1))
    done < "$acked"

    echo "QUIT" >&3
    wait "$KV_PID" 2>/dev/null
    exec 3>&- 4<&-
    rm -f "$WORK/vin.$round" "$WORK/vout.$round"

    if [ "$bad" -eq 0 ]; then
        echo "round $round: PASS (killed at $KILL_AT, $n_acked acked, all recovered)"
    else
        echo "round $round: FAIL ($bad of $n_acked acked keys lost or wrong)"
        FAILED=$((FAILED+1))
    fi
done

echo
if [ "$FAILED" -eq 0 ]; then
    echo "crash test: 10/10 PASS"
    exit 0
else
    echo "crash test: $((ROUNDS-FAILED))/10 pass, $FAILED fail"
    exit 1
fi
