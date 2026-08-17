#!/usr/bin/env bash
# nice_experiment.sh: how does Linux's fair scheduler split ONE core
# between processes with different nice values?
#
# Pins 3 busy-loop processes to one CPU with nice 0, 5, 10, samples
# se.sum_exec_runtime from /proc/PID/sched over DUR seconds, prints
# each hog's runtime, share, and ratio vs the previous nice level.
#
# Expected: ~3x runtime ratio per 5 nice steps (per-step weight ~1.25,
# 1.25^5 ~= 3.05). Exact numbers wobble a little, the shape should not.
#
# Usage: ./nice_experiment.sh          (defaults: CPU=0 DUR=10)
#        CPU=2 DUR=20 ./nice_experiment.sh
set -u

CPU=${CPU:-0}
DUR=${DUR:-10}
NICES=(0 5 10)

declare -a PIDS
cleanup() {
    for p in "${PIDS[@]:-}"; do kill "$p" 2>/dev/null; done
}
trap cleanup EXIT

command -v taskset >/dev/null || { echo "need taskset (util-linux)"; exit 1; }

echo "spawning hogs on CPU $CPU: nice ${NICES[*]} (running ${DUR}s)..."
for n in "${NICES[@]}"; do
    taskset -c "$CPU" nice -n "$n" bash -c 'while :; do :; done' &
    PIDS+=($!)
done

sleep 1   # let the scheduler settle

runtime_ms() {
    awk '/se.sum_exec_runtime/ {print $3}' "/proc/$1/sched" 2>/dev/null
}

declare -a START
for i in "${!PIDS[@]}"; do
    START[$i]=$(runtime_ms "${PIDS[$i]}")
done

sleep "$DUR"

{
    for i in "${!PIDS[@]}"; do
        end=$(runtime_ms "${PIDS[$i]}")
        echo "${NICES[$i]} ${START[$i]} $end"
    done
} | awk '
    { d = $3 - $2; nice[NR] = $1; delta[NR] = d; tot += d }
    END {
        printf "\n%-6s %-14s %-8s %s\n", "nice", "runtime_ms", "share", "ratio_vs_prev"
        for (i = 1; i <= NR; i++) {
            ratio = (i > 1 && delta[i] > 0) ? delta[i-1] / delta[i] : 0
            printf "%-6d %-14.1f %-7.1f%% %s\n", nice[i], delta[i],
                   100 * delta[i] / tot,
                   (i > 1) ? sprintf("%.2fx", ratio) : "-"
        }
        printf "\nexpected ratio per 5 nice steps: ~3.0x (weight factor 1.25^5)\n"
    }
'
