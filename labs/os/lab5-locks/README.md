# Lab 5: Build Your Own Locks

## Goal

Implement three mutual exclusion primitives from raw atomics: a spinlock, a
ticket lock, and a futex-based blocking mutex (the same design glibc's
`pthread_mutex` uses on its fast path). Benchmark all three against
`pthread_mutex` under contention and explain the results in terms of cache
line traffic. Then watch false sharing wreck a "perfectly parallel" program.

## Background reading

- OSTEP ch 28 (locks), ch 29 (lock-based data structures)
- LKD3 ch 9 (kernel synchronization intro), ch 10 (sync methods)
- Drepper `cpumemory.pdf` sec 3 (caches, MESI) and sec 6 (what programmers can do)
- man pages: `futex(2)`, `pthread_mutex_lock(3)`
- Ulrich Drepper, "Futexes Are Tricky" (short paper, search the title) once
  your basic futex lock works
- CMU 15-213 cache lectures if the bench numbers make no sense

## Spec

Implement the three locks declared in `locks.h`:

1. `spinlock_t`: single atomic int. `spin_lock` loops on
   compare-exchange until it flips 0 to 1. Add a CPU relax hint in the loop.
2. `ticketlock_t`: two atomic counters, `next` and `serving`.
   Lock = `fetch_add` on `next`, then spin until `serving` equals your
   ticket. Unlock = increment `serving`. FIFO fair by construction.
3. `futexlock_t`: one atomic int with three states:
   0 = free, 1 = locked no waiters, 2 = locked with waiters.
   - lock: CAS 0 to 1; on success return (fast path, zero syscalls).
     Otherwise set state to 2 and `futex(FUTEX_WAIT)` until you can
     exchange 0 to 2.
   - unlock: exchange to 0; if the old value was 2, `futex(FUTEX_WAKE, 1)`.

`bench.c` is COMPLETE and provided. It runs N threads each doing
`iters` increments of one shared counter under the chosen lock:

```
./bench <none|spin|ticket|futex|pthread> <threads> <iters_per_thread>
./bench spin 8 100000
```

It reports elapsed time, ns/op, and RESULT: OK/WRONG (counter exactness).
The `none` mode shows you the race with your own eyes: run
`./bench none 8 100000` and watch updates get lost.

`fs_demo.c` is also COMPLETE: per-thread counters packed in one cache line
vs padded to separate lines. Run it, then explain the gap with Drepper sec 3.

## Milestones

1. `./bench none 8 100000` shows a wrong counter (understand why before coding).
2. Spinlock passes correctness at all thread counts.
3. Ticket lock passes; compare its scaling curve with the spinlock's.
4. Futex lock passes; `strace -cf ./bench futex 1 100000` shows (near) zero
   futex syscalls uncontended, `strace -cf ./bench futex 8 100000` shows many.
5. Bench table filled in for threads = 1, 2, 4, 8, 16 across all four locks;
   `perf stat -e cache-misses` runs captured for spin vs futex at 16 threads.
6. `fs_demo` gap explained in one written paragraph.

## Done when

- `tests/check_correctness.sh` passes (all locks, threads 1 2 4 8 16).
- You can explain: why the plain spinlock collapses at high thread counts
  (cache line ping-pong on the lock word, every spinner writes), why ticket
  lock is fair but can be slower (all spinners poll `serving`), and why the
  futex mutex wins big when the critical section is long (waiters sleep
  instead of burning cycles).

## Hints

- Compile with `-pthread`. Use C11 `<stdatomic.h>`.
- Spin loop hint: `__builtin_ia32_pause()` on x86 emits the PAUSE
  instruction. It tells the CPU "this is a spin-wait": saves power, reduces
  memory-order speculation flushes, and is polite to the SMT sibling
  hyperthread. Portable fallback: do nothing, correctness is unaffected.
- The futex syscall has NO glibc wrapper. Call it raw:

  ```c
  #include <linux/futex.h>
  #include <sys/syscall.h>
  #include <unistd.h>

  static long futex(atomic_int *uaddr, int op, int val) {
      return syscall(SYS_futex, uaddr, op, val, NULL, NULL, 0);
  }
  // wait: futex(&l->state, FUTEX_WAIT_PRIVATE, 2);
  // wake: futex(&l->state, FUTEX_WAKE_PRIVATE, 1);
  ```

  FUTEX_WAIT returns immediately with EAGAIN if `*uaddr != val` at check
  time; that is not an error, just retry your loop. Use the `_PRIVATE`
  variants: this lock is process-local.
- Memory ordering: acquiring needs `memory_order_acquire`, releasing needs
  `memory_order_release`. `atomic_compare_exchange_strong` with default
  seq_cst ordering is correct too, just marginally slower. Get it correct
  first, then experiment.
- Correctness stress beyond the script: run the bench under
  `taskset -c 0,1` to force cross-core migration patterns, and try
  iters = 1000000.
