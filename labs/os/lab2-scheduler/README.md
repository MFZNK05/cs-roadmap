# Lab 2: schedulers, simulated and real

## Goal

Two parts:

1. **Simulator**: implement an MLFQ (multi-level feedback queue) scheduler simulator, tick by tick, and match hand-computable expected outputs exactly. You will see CPU-bound jobs sink, interactive jobs stay responsive, starvation appear, and the priority boost fix it.
2. **Real machine**: measure how Linux's fair scheduler (CFS lineage, EEVDF since kernel 6.6) divides one CPU among processes with different `nice` values, by sampling `/proc/PID/sched`.

Estimated time: 6 hours.

## Background reading

- OSTEP ch 7 (Scheduling: Introduction), ch 8 (MLFQ, this is the chapter the simulator implements), ch 9 (Lottery/Fair-share), ch 10 (Multiprocessor Scheduling)
- LKD3 ch 4 (Process Scheduling: vruntime, weights; the *idea* still holds under EEVDF)
- `man 7 sched`, `man 2 nice`, and look at `/proc/self/sched` once
- Your `cs-fundamentals-roadmap.md` section 2 for the Gantt/metric drill

## Part 1 spec: MLFQ simulator

Complete `simulate()` in `mlfq_sim.py`.

### Job file format

One job per line: `name arrival total_cpu io_every io_duration`
(`#` comments and blank lines skipped, names are single letters):

```
A 0 6 0 0
B 2 3 0 0
```

`io_every = 0` means the job never does I/O. Otherwise, after every `io_every` ticks of accumulated CPU, the job blocks for `io_duration` ticks.

### CLI

```
./mlfq_sim.py --jobs cases/case1.jobs --boost 0
```

`--quanta 2,4,8` (default) sets the per-level time slices, level 0 highest priority. `--boost B` promotes everything to level 0 every B ticks (0 disables).

### Scheduling rules (implement EXACTLY these, the tests are byte-exact)

Time is integer ticks starting at t=0. Simulation ends when all jobs are complete.

At the START of each tick, in this order:

1. **Unblocks**: jobs whose I/O finishes now rejoin the TAIL of the queue for their current level. Simultaneous unblocks enqueue in alphabetical order of name.
2. **Arrivals**: jobs arriving now enter the TAIL of queue 0, in job-file order.
3. **Boost** (if `boost > 0` and `t > 0` and `t % boost == 0`): every job's level becomes 0. Queued jobs are re-queued into queue 0 ordered by (previous level ascending, FIFO within level). A running job is preempted and appended LAST. Blocked jobs stay blocked but will rejoin at level 0.
4. **Schedule**:
   - The running job keeps the CPU only if it still has quantum left AND no job waits at a strictly higher priority (lower level number).
   - Quantum exhausted (and the job neither completed nor blocked): demote one level (floor at the lowest), place at the TAIL of the new level's queue.
   - Preempted by a strictly higher-priority waiter: KEEP level, place at the TAIL of its own level's queue.
   - Then dispatch the head of the highest non-empty queue with a FRESH quantum for its level. (A preempted job gets a fresh quantum on its next dispatch; there is no memory of leftover quantum.)

Then the dispatched job runs for one tick (records one Gantt character).

At the END of the tick, check the running job in this order:

1. **Completed** (`cpu_done == total_cpu`): completion time is `t + 1`.
2. **Blocks** (`io_every > 0` and `cpu_done % io_every == 0`): the job blocks and will rejoin at the start of tick `t + 1 + io_duration`. It KEEPS its level, even if its quantum ran out on this same tick (blocking wins over demotion).
3. Otherwise it stays running (or gets demoted at the next schedule step if its quantum is now 0).

If no job is runnable on a tick, record `.` (idle) in the Gantt string.

### Output format (exact)

```
GANTT AABBAAAAB
JOB A arrival=0 completion=8 turnaround=8 response=0
JOB B arrival=2 completion=9 turnaround=7 response=0
AVG turnaround=7.50 response=0.00
```

Jobs listed in job-file order. `response` = first tick the job ran minus arrival. Averages with two decimals. The parsing and report printing are already written for you; only `simulate()` is missing.

### Starvation exercise (not auto-tested, do it and look)

```
./mlfq_sim.py --jobs explore/starve.jobs --boost 0
./mlfq_sim.py --jobs explore/starve.jobs --boost 10
```

Two I/O-heavy jobs (run 1 tick, block 1 tick) alternate forever at level 0 and the CPU-bound job A starves after sinking. Compare A's completion and the Gantt tail in both runs. That is OSTEP rule 5 (the boost) earning its keep.

## Part 2 spec: nice weights on real Linux

`./nice_experiment.sh` (already complete, read it before running):

- pins three infinite-loop processes to one CPU core with `taskset`
- gives them nice 0, 5, 10
- samples `se.sum_exec_runtime` from `/proc/PID/sched` over 10 seconds
- prints each hog's runtime, share, and the ratio between adjacent nice levels

Expected: each 5-step of nice costs roughly a 3x runtime ratio (the per-step weight factor is about 1.25, and 1.25^5 is about 3.05). Confirm the printed ratios sit near 3.

## Milestones

1. Job file parsing and report printing produce output for a fake hardcoded schedule.
2. Case 1 passes (arrivals, quantum expiry, demotion, FIFO within a level).
3. Case 2 passes (I/O blocking keeps priority, unblock preempts a lower level).
4. Case 3 passes (boost). All three via `tests/run_tests.sh`.
5. Run the starvation exercise and the nice experiment; write 5 lines of observations at the bottom of this README.

## Done when

`tests/run_tests.sh` reports 3/3 PASS, and you can explain: why does the I/O-bound job in case 2 finish with better response than the CPU hog despite equal arrival, and what would break if blocking cost a job its level?

## Hints

- Keep one list per level (`collections.deque`), plus a `blocked` list of (ready_time, job), plus the current running job and its remaining quantum.
- Do the four start-of-tick steps as literally as written; nearly every mismatch against the expected files is an event-ordering bug. Debug by printing `t, running, queues` per tick and hand-checking the first divergent tick.
- The Gantt string is the ground truth the tests diff first. Build it as a list of chars, join at the end.
- `cpu_done % io_every == 0` fires only when the job actually ran this tick (it is checked at end of tick for the running job only).
