# Lab 6: Condition Variables and a Thread Pool

## Goal

Two builds on top of mutex + condition variable: (1) a bounded buffer
(producer-consumer, the canonical condvar exercise) and (2) a real thread
pool with graceful shutdown that survives a 1,000,000-task stress test with
zero lost tasks and a clean ThreadSanitizer run. Along the way you will
write, capture, and fix a real deadlock on purpose.

## Background reading

- OSTEP ch 30 (condition variables), ch 31 (semaphores), ch 32 (concurrency bugs)
- Little Book of Semaphores ch 3-4 (do producer-consumer on paper first)
- man pages: `pthread_cond_wait(3)`, `pthread_cond_broadcast(3)`
- Your `cs-fundamentals-roadmap.md` sec 3.7 and 3.10 (condvar rules, the
  while-loop requirement, the classic lock-order deadlock)

## Spec

### Part A: bounded buffer (`bounded_buffer.c`)

Fixed-capacity ring buffer of ints with two blocking operations:

- `bb_put(bb, v)`: blocks while full
- `bb_get(bb)`: blocks while empty

Rules:
- One mutex, two condvars (`not_full`, `not_empty`).
- Condition checks in `while` loops, never `if` (spurious wakeups are legal).
- The provided `main` runs 4 producers and 4 consumers through a capacity-8
  buffer and checks that the received sum equals the sent sum.

### Part B: thread pool (`threadpool.c`, API in `threadpool.h`)

```c
tp_t *tp_create(int nthreads, int queue_cap);
int   tp_submit(tp_t *tp, void (*fn)(void *), void *arg); /* blocks if queue full */
int   tp_shutdown(tp_t *tp);  /* graceful: finish ALL queued tasks, join, free */
```

Requirements:
- `tp_submit` after `tp_shutdown` has begun returns -1 (and enqueues nothing).
- `tp_shutdown` must not drop tasks: everything submitted before shutdown
  runs exactly once.
- No busy-waiting anywhere. Workers sleep on a condvar when idle.
- `stress_test.c` (provided, COMPLETE) submits 1,000,000 tasks that each
  increment an atomic counter, then shuts down and checks the count.

### Part C: the deliberate deadlock

1. Copy your working bounded buffer to `deadlock_version.c` (not graded).
2. Break it the classic way: make the producer take the mutex BEFORE
   checking fullness with a second lock, or introduce two mutexes acquired
   in opposite orders from producer and consumer.
3. Run it until it hangs. Attach `gdb -p <pid>`, run `thread apply all bt`,
   and identify from the stacks exactly who holds what and who waits on what.
4. Write five lines in `NOTES.md`: the cycle you created, how the backtrace
   shows it, and which of the four deadlock conditions your fix removes.

## Milestones

1. Bounded buffer passes its built-in check.
2. Pool runs tasks at all (10 tasks, prints from workers).
3. Graceful shutdown proven: submit 100k, shutdown immediately, count still exact.
4. 1M-task stress passes.
5. `make tsan` build passes the stress run with no ThreadSanitizer reports.
6. Deadlock captured and documented in `NOTES.md`.

## Done when

- `tests/run_stress.sh` passes (normal + tsan builds).
- `valgrind --tool=helgrind ./bounded_buffer` reports no errors (slow, be
  patient, reduce iterations if needed).
- You can answer cold: why `while` not `if` around `pthread_cond_wait`,
  why signal-then-unlock vs unlock-then-signal both work but differ in
  wakeup efficiency, and when `broadcast` is required instead of `signal`
  (hint: shutdown wakes ALL workers).

## Hints

- `pthread_cond_wait(&cv, &m)` atomically releases `m` and sleeps, then
  reacquires `m` before returning. That atomicity is the entire point: it
  closes the lost-wakeup window between "I checked the condition" and
  "I went to sleep".
- Shutdown pattern: take the lock, set `shutting_down = 1`,
  `pthread_cond_broadcast` BOTH condvars, unlock, then join every worker.
  Workers exit only when `shutting_down && queue is empty`.
- Submit-side blocking: producers waiting on a full queue during shutdown
  must also wake up and bail out; that is why shutdown broadcasts `not_full`
  too.
- ThreadSanitizer and -O2 get along fine; keep `-g` so reports have lines.
  TSan slows execution ~5-15x: the tsan stress run uses fewer tasks.
- If the stress test hangs, that IS the lab: attach gdb and read the stacks.
