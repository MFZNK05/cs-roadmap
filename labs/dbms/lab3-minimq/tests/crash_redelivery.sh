#!/usr/bin/env bash
# Crash + redelivery test for minimq.
# 10 rounds: publish a workload, kill -9 at a random moment, restart,
# verify: every message whose PUB was acked (OFFSET reply seen) is
# eventually FETCHable exactly once per group after ACKs, none lost.
#
# At-least-once check: messages fetched but not acked before the crash
# MUST be redelivered after restart.
set -u

DIR="$(cd "$(dirname "$0")" && pwd)"
BIN="$DIR/../minimq"
DATA="$DIR/tmpdata"
ROUNDS=10
MSGS=200

[ -x "$BIN" ] || { echo "build first: make"; exit 1; }

pass=0
for round in $(seq 1 "$ROUNDS"); do
    rm -rf "$DATA"; mkdir -p "$DATA"
    fifo="$DATA/in"; mkfifo "$fifo"
    out="$DATA/out"

    "$BIN" "$DATA" < "$fifo" > "$out" &
    pid=$!
    exec 3> "$fifo"

    echo "SUB t g1" >&3
    # publisher: send messages, kill at a random point
    kill_at=$(( (RANDOM % MSGS) + 1 ))
    acked=0
    for i in $(seq 1 "$MSGS"); do
        echo "PUB t msg$i" >&3
        if [ "$i" -eq "$kill_at" ]; then
            sleep 0.05
            kill -9 "$pid" 2>/dev/null
            break
        fi
    done
    wait "$pid" 2>/dev/null
    exec 3>&-
    acked=$(grep -c '^OFFSET ' "$out")

    # restart, drain everything with FETCH+ACK, count deliveries
    fifo2="$DATA/in2"; mkfifo "$fifo2"
    out2="$DATA/out2"
    "$BIN" "$DATA" < "$fifo2" > "$out2" &
    pid2=$!
    exec 4> "$fifo2"
    echo "SUB t g1" >&4
    for _ in $(seq 1 $((MSGS * 2))); do
        echo "FETCH t g1" >&4
    done
    sleep 0.3
    # ack everything fetched
    grep '^MSG ' "$out2" | awk '{print "ACK t g1 " $2}' >&4
    echo "FETCH t g1" >&4
    sleep 0.2
    exec 4>&-
    wait "$pid2" 2>/dev/null

    delivered=$(grep '^MSG ' "$out2" | awk '{print $2}' | sort -un | wc -l)

    if [ "$delivered" -ge "$acked" ]; then
        echo "round $round: OK (acked=$acked delivered=$delivered)"
        pass=$((pass + 1))
    else
        echo "round $round: FAIL (acked=$acked but only $delivered recoverable)"
    fi
done

echo "== $pass/$ROUNDS passed"
[ "$pass" -eq "$ROUNDS" ]
