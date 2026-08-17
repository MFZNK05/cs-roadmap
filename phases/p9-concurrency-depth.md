# Phase 9: Concurrency Depth (weeks 20-22)

**Goal:** locks from atoms up: CAS, spinlocks, futex, condvars, lock-free structures, memory ordering. Ends with kernel module lab.

## Books

| Have? | Book | Use |
|---|---|---|
| yes | Downey, Little Book of Semaphores | ch 1-5. Solve every problem on paper BEFORE reading solution |
| yes | Herlihy & Shavit, Art of Multiprocessor Programming | ch 2 (mutual exclusion), 7 (spin locks + backoff), 9-10 (concurrent lists, queues). Skip formal proofs first pass |
| yes | Love, LKD3 | ch 9-10 (kernel sync: atomics, spinlocks, RCU, barriers), ch 7-8 (interrupts, bottom halves), ch 18 (debugging) |
| yes | Drepper | sec 6 re-read (false sharing) alongside lab 5 benchmarks |

## Plan

Week 20: locks
- AMP ch 2, 7. LKD3 ch 9-10.
- Memory ordering: acquire/release/seq_cst, ABA (roadmap doc sec 3.9, 3.14 as base; Preshing blog posts "acquire and release semantics" for depth)
- Lab: `labs/os/lab5-locks` (spinlock, ticket, futex mutex + contention bench + false sharing)

Week 21: coordination patterns
- Little Book ch 3-5: producer-consumer, readers-writers, dining philosophers + the weird ones (H2O, baboon crossing)
- Lab: `labs/os/lab6-threadpool` (bounded buffer, pool, deliberate deadlock + gdb capture, tsan clean)

Week 22: lock-free + kernel
- AMP ch 9-10. Lock-free stack with CAS: hit ABA deliberately, fix with tagged pointer (extend lab 5 dir)
- LKD3 ch 7-8 + lab: `labs/os/lab7-kmod` (hello + /proc/taskwalk walking task list)

## Done when

- [ ] Futex mutex exact under 16-thread stress, can explain fast/slow path
- [ ] Can explain benchmark curve: why spinlock collapses under contention (cache line bouncing)
- [ ] 5 Little Book problems solved cold on paper
- [ ] Lock-free stack ABA demonstrated and fixed
- [ ] cat /proc/taskwalk lists tasks, clean rmmod
- [ ] Can explain RCU idea in 4 sentences (readers never block, grace period, why kernel loves it)
