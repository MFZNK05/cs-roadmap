#!/usr/bin/env bash
# Background jobs must be reaped: after "sleep 0.1 &" finishes, the shell
# must have no zombie (Z state) children.
set -u
cd "$(dirname "$0")"
ROOT=$(cd .. && pwd)

make -s -C "$ROOT" all || { echo "FAIL: build"; exit 1; }

fifo=$(mktemp -u)
mkfifo "$fifo"

"$ROOT/mysh" < "$fifo" > /dev/null 2>&1 &
shpid=$!

exec 3> "$fifo"                 # opening the writer unblocks the shell
echo "sleep 0.1 &" >&3
sleep 0.8                       # sleep exits; SIGCHLD should have reaped it

zombies=$(ps --ppid "$shpid" -o stat= 2>/dev/null | grep -c Z || true)

echo "exit" >&3
exec 3>&-
rm -f "$fifo"
wait "$shpid" 2>/dev/null

if [ "$zombies" -eq 0 ]; then
    echo "PASS zombie reaping (no Z-state children)"
    exit 0
else
    echo "FAIL zombie reaping: $zombies zombie(s) still attached to the shell"
    exit 1
fi
